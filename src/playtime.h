/* Time played before the payload was installed, from the console's own
 * counter.
 *
 * /system_data/priv/mms/app.db keeps one table per profile,
 * tbl_iconinfo_<user id, ten decimal digits>, with a row per installed
 * title: playedTimeOnConsole, the seconds in the foreground, and
 * lastPlayedDateOnConsole, the start of the last session on the system
 * clock. The counter moves when a session closes, by exactly that session's
 * totalFgTime in the journal (journal.h).
 *
 * The journal keeps a few months of sessions; the counter keeps the total
 * for as long as the title stays installed. It is a lower bound, not a
 * history: reinstalling a title starts it again from zero, deleting a title
 * deletes its row, and a console reset deletes them all. So the counters go
 * to the server as they are, and the server takes one only where it is more
 * than the sessions it already holds for that game.
 *
 * Sent once per run, at a moment when the server already has every session
 * this console knows of and no game is loaded: a counter read while a
 * session is open lacks that session, and the server counts sessions from
 * the moment it received the counter. Nothing is queued: the counters are
 * read again at the next start.
 *
 * Reading the rows and building the request are pure, covered by a host
 * test.
 */

#ifndef GOWITHME_PLAYTIME_H
#define GOWITHME_PLAYTIME_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sqlite3.h"

#include "isotime.h"
#include "json.h"
#include "record.h"

#define GOWITHME_PATH_PLAYTIMES "/ingest/v1/playtimes"

/* Titles with a counter, over every profile. A console holds a few hundred
 * installed titles at most; what does not fit is left out. */
#define GOWITHME_PLAYTIME_MAX 512

/* Profiles read: the console holds sixteen users at most. */
#define GOWITHME_PLAYTIME_PROFILES 16

typedef struct
{
	char    account[GOWITHME_ACCOUNT_LEN];
	char    title_id[GOWITHME_TITLE_ID_LEN];
	char    title[GOWITHME_TITLE_LEN];
	int64_t seconds;
	int64_t last_played;   /* system clock, 0 if the row has none */
} gowithme_playtime_t;

/* The user id in "tbl_iconinfo_0317125739", or 0 if the name is not one. */
static int gowithme_playtime_table_uid(const char *table, int *uid)
{
	static const char prefix[] = "tbl_iconinfo_";
	const char *p = table + sizeof(prefix) - 1;
	int64_t v = 0;

	if(strncmp(table, prefix, sizeof(prefix) - 1) || !*p) return 0;
	for(; *p; p++)
	{
		if(*p < '0' || *p > '9') return 0;
		v = v * 10 + (*p - '0');
		if(v > 0xffffffffLL) return 0;
	}
	*uid = (int)(uint32_t)v;
	return 1;
}

/* A game's product code: four letters and five digits. System applications
 * (NPXS) are left out here, as they are from sessions. */
static int gowithme_playtime_is_game(const char *id)
{
	if(strlen(id) != 9 || !strncmp(id, "NPXS", 4)) return 0;
	for(int i = 0; i < 4; i++) if(id[i] < 'A' || id[i] > 'Z') return 0;
	for(int i = 4; i < 9; i++) if(id[i] < '0' || id[i] > '9') return 0;
	return 1;
}

/* Whether a profile's table holds a counter at all. */
static int gowithme_playtime_any(sqlite3 *db, const char *table)
{
	char sql[128];
	sqlite3_stmt *q = NULL;
	int any = 0;

	snprintf(sql, sizeof(sql), "SELECT 1 FROM \"%s\" WHERE playedTimeOnConsole > 0 LIMIT 1", table);
	if(sqlite3_prepare_v2(db, sql, -1, &q, NULL) == SQLITE_OK) any = sqlite3_step(q) == SQLITE_ROW;
	sqlite3_finalize(q);
	return any;
}

/* Adds one profile's counters to rows. Rows of the same account and title
 * are summed: with an account set in the config every profile is that one
 * account. Returns the new count. */
static int gowithme_playtime_read(sqlite3 *db, const char *table, const char *account, gowithme_playtime_t *rows, int n, int max)
{
	char sql[256];
	sqlite3_stmt *q = NULL;

	snprintf(sql, sizeof(sql),
	         "SELECT i.titleId, c.titleName, i.playedTimeOnConsole, "
	         "CAST(strftime('%%s', i.lastPlayedDateOnConsole) AS INTEGER) "
	         "FROM \"%s\" i LEFT JOIN tbl_contentinfo c ON c.titleId = i.titleId "
	         "WHERE i.playedTimeOnConsole > 0 ORDER BY i.titleId", table);
	if(sqlite3_prepare_v2(db, sql, -1, &q, NULL) != SQLITE_OK) return n;

	while(sqlite3_step(q) == SQLITE_ROW)
	{
		const char *id = (const char *)sqlite3_column_text(q, 0);
		const char *name = (const char *)sqlite3_column_text(q, 1);
		int64_t seconds = sqlite3_column_int64(q, 2);
		int64_t last = sqlite3_column_int64(q, 3);
		int at = 0;

		if(!id || !gowithme_playtime_is_game(id)) continue;

		for(at = 0; at < n; at++)
			if(!strcmp(rows[at].title_id, id) && !strcmp(rows[at].account, account)) break;

		if(at == n)
		{
			if(n >= max) continue;
			memset(&rows[n], 0, sizeof(rows[n]));
			snprintf(rows[n].account, sizeof(rows[n].account), "%s", account);
			snprintf(rows[n].title_id, sizeof(rows[n].title_id), "%s", id);
			snprintf(rows[n].title, sizeof(rows[n].title), "%s", name && name[0] ? name : id);
			n++;
		}

		rows[at].seconds += seconds;
		if(last > rows[at].last_played) rows[at].last_played = last;
	}

	sqlite3_finalize(q);
	return n;
}

/* The profile tables of app.db, at most max. */
static int gowithme_playtime_tables(sqlite3 *db, char tables[][32], int max)
{
	sqlite3_stmt *q = NULL;
	int n = 0;

	if(sqlite3_prepare_v2(db, "SELECT name FROM sqlite_master WHERE type = 'table' "
	                          "AND name LIKE 'tbl_iconinfo_%' ORDER BY name", -1, &q, NULL) != SQLITE_OK) return 0;
	while(n < max && sqlite3_step(q) == SQLITE_ROW)
	{
		const char *name = (const char *)sqlite3_column_text(q, 0);
		int uid;
		if(name && strlen(name) < 32 && gowithme_playtime_table_uid(name, &uid)) snprintf(tables[n++], 32, "%s", name);
	}
	sqlite3_finalize(q);
	return n;
}

/* {"playtimes":[...]} from rows[*from...], as many as fit in size; *from
 * moves past them. offset is the clock correction (clock.h). Returns the
 * length, 0 when no row is left. */
static size_t gowithme_playtime_body(char *out, size_t size, const gowithme_playtime_t *rows, int n, int *from, int64_t offset)
{
	/* The longest row: every character of a name can take six when escaped. */
	const size_t row_max = 6 * (GOWITHME_ACCOUNT_LEN + GOWITHME_TITLE_LEN) + 160;
	char *p = out, *end = out + size;
	int count = 0;

	if(*from >= n) return 0;

	p = gowithme_lit(p, end, "{\"playtimes\":[");
	for(; *from < n && (size_t)(end - p) > row_max; (*from)++)
	{
		const gowithme_playtime_t *r = &rows[*from];

		if(count++) p = gowithme_lit(p, end, ",");
		p = gowithme_lit(p, end, "{");
		p = gowithme_json_kv(p, end, "account", r->account);
		p = gowithme_lit(p, end, ",");
		p = gowithme_json_kv(p, end, "titleId", r->title_id);
		p = gowithme_lit(p, end, ",");
		p = gowithme_json_kv(p, end, "title", r->title);
		p = gowithme_lit(p, end, ",\"platform\":\"ps5-cfw\",\"seconds\":");
		p = gowithme_i64(p, end, r->seconds);
		if(r->last_played > 0)
		{
			char iso[GOWITHME_ISO_LEN];
			gowithme_iso_from_unix(iso, r->last_played + offset);
			p = gowithme_lit(p, end, ",");
			p = gowithme_json_kv(p, end, "lastPlayedAt", iso);
		}
		p = gowithme_lit(p, end, "}");
	}
	p = gowithme_lit(p, end, "]}");

	return count ? (size_t)(p - out) : 0;
}

#ifndef GOWITHME_HOST_TEST

#include "clock.h"
#include "config.h"
#include "db.h"
#include "game.h"
#include "http.h"
#include "log.h"
#include "user.h"

static gowithme_playtime_t gowithme_playtime_rows[GOWITHME_PLAYTIME_MAX];
static char gowithme_playtime_buf[32 * 1024];

/* Reads the counters and sends them. Returns 1 when there is nothing more to
 * do in this run: sent, nothing to send, or a server that does not take
 * them; 0 to try again later. */
static int gowithme_playtime_send(const gowithme_config_t *cfg)
{
	char tables[GOWITHME_PLAYTIME_PROFILES][32];
	sqlite3 *db = gowithme_db_open_copy(GOWITHME_APP_DB);
	int n = 0, from = 0;

	/* Busy with a write of the system's: the next pass will do. */
	if(!db) return 0;

	int n_tables = gowithme_playtime_tables(db, tables, GOWITHME_PLAYTIME_PROFILES);
	for(int i = 0; i < n_tables; i++)
	{
		char account[GOWITHME_ACCOUNT_LEN];
		int uid = 0;

		/* A profile that never played is not asked for its name. */
		if(!gowithme_playtime_any(db, tables[i])) continue;

		gowithme_playtime_table_uid(tables[i], &uid);
		gowithme_user_account(cfg->account, uid, account, sizeof(account));
		n = gowithme_playtime_read(db, tables[i], account, gowithme_playtime_rows, n, GOWITHME_PLAYTIME_MAX);
	}
	sqlite3_close(db);

	if(!n) { gowithme_log("playtimes: no counters in app.db"); return 1; }

	for(;;)
	{
		int before = from;
		size_t len = gowithme_playtime_body(gowithme_playtime_buf, sizeof(gowithme_playtime_buf), gowithme_playtime_rows, n, &from,
		                               gowithme_clock_offset);
		if(!len) break;

		int code = gowithme_http_post(cfg, GOWITHME_PATH_PLAYTIMES, gowithme_playtime_buf, len);
		gowithme_log("playtimes: %d -> %d", from - before, code);

		/* A server from before this route answers 404. */
		if(code == 404) return 1;
		if(code != 200 && code != 400 && code != 413) return 0;
	}

	return 1;
}

#endif /* GOWITHME_HOST_TEST */

#endif /* GOWITHME_PLAYTIME_H */
