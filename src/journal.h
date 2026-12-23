/* Sessions from the telemetry journal, including games played while the
 * payload was not running.
 *
 * /system_data/priv/system_logger2/nobackup/database/sl2_log.db, table
 * tbl_log. For every game the system writes rows with event_id
 * ApplicationSessionStart and ApplicationSessionEnd sharing an appSessionId;
 * End carries appTitleId, appCategoryType (ps4_game, ...) and totalFgTime,
 * the seconds in the foreground without rest mode and the PS menu. Whose
 * game it was is in column user_id0.
 *
 * The journal is an upload queue for Sony. A console kept off PSN fails its
 * uploads and rows pile up, so the journal remembers games played while the
 * payload was not running. Closed sessions therefore come from here, and the
 * payload's own poll (session.h) is a fallback: its session waits in
 * pending.jsonl. One poll session can be several of the journal's, so what
 * becomes of it is a subtraction: what the journal has queued (journaled.txt
 * keeps that across runs) and the time it says the game was not being played
 * are taken out, and what is left after GOWITHME_PENDING_WAIT_SEC is queued from
 * the poll. That the journal merely shows a session is not enough, as a row
 * seen is not yet a row read and sent. While the journal has the game still
 * running, the poll session waits for the End: a payload started again
 * mid-game must not cut a session in two.
 *
 * A console that freezes or loses power writes no End. The Start left alone
 * says a session was cut off, and the poll's copy (open.h) is all there is
 * of it.
 *
 * The system deletes most other rows within a minute, the newest included,
 * and SQLite gives a new row max(rowid) + 1: rows written after that take
 * rowids that were read before. The table still lies in the order rows were
 * written, so the read mark is a row (rowid, record_id, created_date), not a
 * number: if that row is gone or replaced, reading goes back to the last row
 * created before it (gowithme_journal_scan_ends). That is most passes, so a
 * session read again is not queued again (gowithme_journal_done); after a
 * restart one may go out twice, and the server keeps one, matched by its
 * sourceSessionId.
 *
 * Clocks. The journal runs on its own clock, minutes away from the system
 * one. The offset is the difference between the newest timestamp inside the
 * journal and the file's mtime: the last write is the last change to the
 * file. Not always: the file also changes without a new timestamp (the
 * system deletes rows), and the reading then comes out low, e.g. 203 s
 * instead of 254. The error is always in that direction, so the offset is
 * the largest of the last GOWITHME_JOURNAL_OFFSETS readings with a new
 * timestamp; a repeat of the same timestamp does not move the window. The
 * first reading of a run has no others beside it and can be minutes low, so
 * nothing is dated by it alone: sessions and the read mark wait until the
 * journal writes a newer row, as a rule by the next poll. A session is
 * queued in system time like everything else, and the Date offset shifts it
 * later (upload.h).
 *
 * The session start comes from appSessionId: microseconds since 0001-01-01
 * on the journal clock, exactly the created_date of the Start row, so Start
 * is never looked up.
 *
 * Played, not just loaded. The system keeps a game in memory after the
 * player leaves it for the home screen, another game or another user, and the
 * poll still sees it; the journal ends its session then (sessionEndReason
 * "suspend") and starts a new one when it is resumed. So the journal also
 * says whether a game is being played (gowithme_jfg_t): its last Start without an
 * End. A game the journal says nothing about within GOWITHME_JFG_LOOKBACK_SEC is
 * taken as played, as before. What the poll saw beyond the last End, because
 * the journal could not be read then, was the game loaded, not played.
 *
 * Players. A session's Start names the profile that started it; in local
 * co-op the second player signs in on their own controller, and the session
 * ends with an End row for every profile signed in (measured 2026-11-26).
 * Their userControllerActiveTime cannot tell who played: Remote Play counts
 * 0. While the game runs, the poll counts everyone signed in (main.c).
 * Matching a poll session to the journal therefore compares profiles too: one
 * player's journal session must not swallow another's poll session.
 *
 * Row parsing and overlaps are pure, covered by a host test.
 */

#ifndef GOWITHME_JOURNAL_H
#define GOWITHME_JOURNAL_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "isotime.h"
#include "json.h"
#include "record.h"

/* Seconds from 0001-01-01 to 1970-01-01. */
#define GOWITHME_JOURNAL_EPOCH 62135596800LL

/* How far apart the two sides may see one moment: the poll notices the exit
 * up to 10 seconds late, longer when a pass is slow, and the journal clock
 * offset is not exact to the second either. */
#define GOWITHME_JOURNAL_SLACK_SEC 120

typedef struct
{
	char    title_id[GOWITHME_TITLE_ID_LEN];
	char    app_session_id[24];
	int64_t start;   /* journal clock */
	int64_t end;
	int64_t seconds;
} gowithme_jsess_t;

/* A journal timestamp: "2026-10-07T17:06:56.00Z", with hundredths. */
static int gowithme_journal_time(const char *s, int64_t *out)
{
	char iso[GOWITHME_ISO_LEN];

	if(!s || strlen(s) < 19) return 0;
	memcpy(iso, s, 19);
	iso[19] = 'Z';
	iso[20] = 0;
	return gowithme_iso_to_unix(iso, out);
}

/* appSessionId "63926989616000000" -> start time on the journal clock. */
static int gowithme_journal_session_start(const char *id, int64_t *out)
{
	size_t n = strlen(id);
	int64_t v = 0;

	if(n < 12 || n > 18) return 0;
	for(size_t i = 0; i < n; i++)
	{
		if(id[i] < '0' || id[i] > '9') return 0;
		v = v * 10 + (id[i] - '0');
	}

	*out = v / 1000000 - GOWITHME_JOURNAL_EPOCH;
	return *out > 0;
}

/* A game, not a system app or dialog. */
static int gowithme_journal_is_game(const char *log, char *title_id, size_t size)
{
	char cat[32];

	if(!gowithme_json_get_str(log, "appCategoryType", cat, sizeof(cat)) || !strstr(cat, "game")) return 0;
	if(!gowithme_json_get_str(log, "appTitleId", title_id, size)) return 0;
	return strlen(title_id) == 9 && gowithme_title_id_valid(title_id) && strncmp(title_id, "NPXS", 4) != 0;
}

/* An ApplicationSessionEnd row: log is its JSON, created its created_date.
 * Returns 1 for a game with a parsable time. */
static int gowithme_journal_parse_end(const char *log, const char *created, gowithme_jsess_t *s)
{
	int64_t fg = -1;

	memset(s, 0, sizeof(*s));
	if(!log || !gowithme_journal_time(created, &s->end)) return 0;
	if(!gowithme_journal_is_game(log, s->title_id, sizeof(s->title_id))) return 0;

	gowithme_json_get_str(log, "appSessionId", s->app_session_id, sizeof(s->app_session_id));
	gowithme_json_get_i64(log, "totalFgTime", &fg);

	int has_start = gowithme_journal_session_start(s->app_session_id, &s->start) &&
	                s->start <= s->end && s->end - s->start <= 31 * 86400;

	if(fg < 0)
	{
		if(!has_start) return 0;
		fg = s->end - s->start;
	}
	if(!has_start) s->start = s->end - fg;

	s->seconds = fg;
	return 1;
}

/* Recent offset readings and the one chosen. The pure part is for the test. */
#define GOWITHME_JOURNAL_OFFSETS 8

typedef struct
{
	int64_t v[GOWITHME_JOURNAL_OFFSETS];
	int n, next;
	int64_t latest; /* last new timestamp, not just another file mtime */
} gowithme_offsets_t;

/* A reading with a newer timestamp than the first: that row was written since
 * the last poll, so the file's mtime is seconds from it at most. */
static int gowithme_offsets_sure(const gowithme_offsets_t *o)
{
	return o->n >= 2;
}

static int64_t gowithme_offsets_add(gowithme_offsets_t *o, int64_t measured)
{
	o->v[o->next] = measured;
	o->next = (o->next + 1) % GOWITHME_JOURNAL_OFFSETS;
	if(o->n < GOWITHME_JOURNAL_OFFSETS) o->n++;

	int64_t best = o->v[0];
	for(int i = 1; i < o->n; i++) if(o->v[i] > best) best = o->v[i];
	return best;
}

/* The same timestamp with a changing mtime is not a new reading: otherwise
 * eight deletes or retries would push the right offset out of the window. */
static int64_t gowithme_offsets_sample(gowithme_offsets_t *o, int64_t latest, int64_t mtime)
{
	if(!o->n || latest > o->latest)
	{
		o->latest = latest;
		return gowithme_offsets_add(o, latest - mtime);
	}
	int64_t best = o->v[0];
	for(int i = 1; i < o->n; i++) if(o->v[i] > best) best = o->v[i];
	return best;
}

/* A recreated database starts over from its first row. Rows deleted and
 * rowids taken again are handled by the mark's identity instead
 * (gowithme_journal_scan_ends). */
static int64_t gowithme_journal_cursor(int64_t last, const char *old_epoch, const char *epoch)
{
	return old_epoch[0] && epoch[0] && strcmp(old_epoch, epoch) ? 0 : last;
}

/* A time on the journal clock as the journal writes it, so that strings
 * compare as times: "2026-10-07T17:06:56.00Z". */
static void gowithme_journal_time_str(char out[32], int64_t t)
{
	char iso[GOWITHME_ISO_LEN];

	gowithme_iso_from_unix(iso, t);
	snprintf(out, 32, "%.19s.00Z", iso);
}

/* Whether the row now at the mark is the row the mark was left on. A mark
 * saved by an older version has no time: rows below it may have been
 * written since and never read, so it is never taken as standing. */
static int gowithme_journal_same_row(const char *id, const char *created, const char *mark_id, const char *mark_time)
{
	if(!mark_time[0] || strcmp(created, mark_time)) return 0;
	return !mark_id[0] || !id[0] || !strcmp(id, mark_id);
}

/* The session's sourceSessionId, a stable identity independent of both
 * clock offsets; "" when its appSessionId is not one. */
#define GOWITHME_JOURNAL_ID_LEN 96
static void gowithme_journal_session_id(char id[GOWITHME_JOURNAL_ID_LEN], const gowithme_jsess_t *js, int uid)
{
	int64_t raw_start;
	id[0] = 0;
	if(gowithme_journal_session_start(js->app_session_id, &raw_start))
		snprintf(id, GOWITHME_JOURNAL_ID_LEN, "ps5-journal:%08x:%s:%s", (unsigned)uid, js->title_id, js->app_session_id);
}

static size_t gowithme_journal_record(char *out, size_t size, const char *account,
                                 const gowithme_jsess_t *js, int uid, const char *title,
                                 const char *started, const char *ended)
{
	size_t len = gowithme_build_session(out, size, account, js->title_id, title, started, ended, js->seconds);
	char id[GOWITHME_JOURNAL_ID_LEN];
	gowithme_journal_session_id(id, js, uid);
	if(!len || !id[0]) return len;
	char *p = out + len - 1;
	p = gowithme_lit(p, out + size, ",");
	p = gowithme_json_kv(p, out + size, "sourceSessionId", id);
	p = gowithme_lit(p, out + size, "}");
	return (size_t)(p - out);
}

/* Recently queued sessions, so one game is not sent twice, from the
 * journal and from the poll: the server keeps the two copies as two
 * sessions. System time. Both lists are kept on disk (polled.txt,
 * journaled.txt): the journal can be unreadable for days and then return the
 * same games, and a poll session waits across a restart. 256 is weeks of
 * play. */
#define GOWITHME_SPANS 256

/* An empty account is any profile: spans saved before profiles were kept. */
typedef struct
{
	struct { char title_id[GOWITHME_TITLE_ID_LEN]; char account[GOWITHME_ACCOUNT_LEN]; int64_t start, end; } s[GOWITHME_SPANS];
	int n, next;
} gowithme_spans_t;

static void gowithme_spans_add(gowithme_spans_t *l, const char *title_id, const char *account, int64_t start, int64_t end)
{
	snprintf(l->s[l->next].title_id, GOWITHME_TITLE_ID_LEN, "%s", title_id);
	snprintf(l->s[l->next].account, GOWITHME_ACCOUNT_LEN, "%s", account ? account : "");
	l->s[l->next].start = start;
	l->s[l->next].end = end;
	l->next = (l->next + 1) % GOWITHME_SPANS;
	if(l->n < GOWITHME_SPANS) l->n++;
}

/* Whether a listed session is of this account; "" on either side is any. */
static int gowithme_spans_whose(const gowithme_spans_t *l, int i, const char *title_id, const char *account)
{
	return !strcmp(l->s[i].title_id, title_id) &&
	       (!l->s[i].account[0] || !account || !account[0] || !strcmp(l->s[i].account, account));
}

/* The first piece of [*start, end) that neither list covers, into *start and
 * *until; 0 if there is none. also may be NULL. */
static int gowithme_spans_gap(const gowithme_spans_t *l, const gowithme_spans_t *also, const char *title_id,
                         const char *account, int64_t *start, int64_t *until, int64_t end)
{
	const gowithme_spans_t *lists[2] = { l, also };
	int64_t at = *start;

	/* Past every session `at` lies in; then none does. */
	for(int moved = 1; moved;)
	{
		moved = 0;
		*until = end;
		for(int k = 0; k < 2; k++)
			for(int i = 0; lists[k] && i < lists[k]->n; i++)
			{
				int64_t s = lists[k]->s[i].start, e = lists[k]->s[i].end;

				if(e <= at || !gowithme_spans_whose(lists[k], i, title_id, account)) continue;
				if(s <= at) { at = e; moved = 1; }
				else if(s < *until) *until = s;
			}
	}

	*start = at;
	return at < end;
}

/* What the listed sessions leave of [*start, *end], in seconds; *start and
 * *end become the longest piece left, or an empty one. */
static int64_t gowithme_spans_left(const gowithme_spans_t *l, const char *title_id, const char *account,
                              int64_t *start, int64_t *end)
{
	int64_t left = 0, best_s = *start, best_e = *start, until;

	for(int64_t at = *start; gowithme_spans_gap(l, NULL, title_id, account, &at, &until, *end); at = until)
	{
		left += until - at;
		if(until - at > best_e - best_s) { best_s = at; best_e = until; }
	}

	*start = best_s;
	*end = best_e;
	return left;
}

/* Whether so little of a session is left that it is only the two sides
 * seeing its ends at different moments. */
static int gowithme_spans_trifle(int64_t left, int64_t whole)
{
	return left < GOWITHME_JOURNAL_SLACK_SEC && left * 2 < whole;
}

/* Game, profile and bounds from a session queue line (record.h). */
static int gowithme_session_line_span(const char *line, char *title_id, size_t size, char *account, size_t asize,
                                 int64_t *start, int64_t *end)
{
	char a[32], b[32];

	if(!gowithme_json_get_str(line, "account", account, asize)) account[0] = 0;
	return gowithme_json_get_str(line, "titleId", title_id, size) &&
	       gowithme_json_get_str(line, "startedAt", a, sizeof(a)) && strlen(a) == GOWITHME_ISO_LEN - 1 &&
	       gowithme_json_get_str(line, "endedAt", b, sizeof(b)) && strlen(b) == GOWITHME_ISO_LEN - 1 &&
	       gowithme_iso_to_unix(a, start) && gowithme_iso_to_unix(b, end);
}

/* The profiles a journal row names: user_id0..3, then the hex ids in its
 * header's localUserIds, each once. Small numbers are the system's own. */
static int gowithme_journal_users(const int64_t cols[4], const char *header, int *out)
{
	int n = 0;
	int64_t ids[4 + GOWITHME_PLAYERS_MAX];
	int k = 0;

	for(int i = 0; i < 4; i++) ids[k++] = cols[i];
	const char *p = header ? strstr(header, "\"localUserIds\":[") : NULL;
	if(p)
	{
		p += 16;
		while(*p == '"' && k < 4 + GOWITHME_PLAYERS_MAX)
		{
			char *end;
			unsigned long v = strtoul(p + 1, &end, 16);
			if(*end != '"') break;
			ids[k++] = (int64_t)v;
			p = end + 1;
			if(*p == ',') p++;
		}
	}
	for(int i = 0; i < k && n < GOWITHME_PLAYERS_MAX; i++)
	{
		int dup = 0;
		if(ids[i] <= 0xffff || ids[i] > 0x7fffffff) continue;
		for(int j = 0; j < n; j++) if(out[j] == (int)ids[i]) dup = 1;
		if(!dup) out[n++] = (int)ids[i];
	}
	return n;
}

/* What the journal says of each game seen this run: its last session open
 * (played) or closed (left, though it may stay loaded). */
#define GOWITHME_JFG_TITLES 8
#define GOWITHME_JFG_OPEN   1
#define GOWITHME_JFG_CLOSED 2
#define GOWITHME_JFG_UNSEEN 3   /* looked for, nothing within the lookback */

typedef struct
{
	struct
	{
		char title_id[GOWITHME_TITLE_ID_LEN];
		char app_session_id[24];
		int  state;
		int  users[GOWITHME_PLAYERS_MAX];
		int  n_users;
	} e[GOWITHME_JFG_TITLES];
	int n, next;
} gowithme_jfg_t;

static int gowithme_jfg_index(const gowithme_jfg_t *t, const char *title_id)
{
	for(int i = 0; i < t->n; i++) if(!strcmp(t->e[i].title_id, title_id)) return i;
	return -1;
}

static int gowithme_jfg_slot(gowithme_jfg_t *t, const char *title_id)
{
	int i = gowithme_jfg_index(t, title_id);
	if(i >= 0) return i;
	i = t->n < GOWITHME_JFG_TITLES ? t->n++ : t->next;
	t->next = (i + 1) % GOWITHME_JFG_TITLES;
	memset(&t->e[i], 0, sizeof(t->e[i]));
	snprintf(t->e[i].title_id, GOWITHME_TITLE_ID_LEN, "%s", title_id);
	return i;
}

/* Whether session id a is of an earlier session than b: both are times
 * (gowithme_journal_session_start). */
static int gowithme_jfg_older(const char *a, const char *b)
{
	return strlen(a) == strlen(b) && strcmp(a, b) < 0;
}

/* `again`: the row was there when the last pass stopped, and this one went
 * back over it. It opens nothing then: the session known is at least as new,
 * and this one's End may be gone. */
static void gowithme_jfg_start(gowithme_jfg_t *t, const char *title_id, const char *sid, const int *users, int n, int again)
{
	int i = gowithme_jfg_slot(t, title_id);
	const char *known = t->e[i].app_session_id;

	if(sid && sid[0] && known[0])
	{
		if(!strcmp(sid, known) && t->e[i].state == GOWITHME_JFG_CLOSED) return;
		if(again && gowithme_jfg_older(sid, known)) return;
	}
	t->e[i].state = GOWITHME_JFG_OPEN;
	snprintf(t->e[i].app_session_id, sizeof(t->e[i].app_session_id), "%s", sid ? sid : "");
	t->e[i].n_users = n < 0 ? 0 : n > GOWITHME_PLAYERS_MAX ? GOWITHME_PLAYERS_MAX : n;
	for(int k = 0; k < t->e[i].n_users; k++) t->e[i].users[k] = users[k];
}

/* The End of an earlier session than the one known says nothing new. */
static void gowithme_jfg_end(gowithme_jfg_t *t, const char *title_id, const char *sid)
{
	int i = gowithme_jfg_slot(t, title_id);

	if(sid && gowithme_jfg_older(sid, t->e[i].app_session_id)) return;
	t->e[i].state = GOWITHME_JFG_CLOSED;
	snprintf(t->e[i].app_session_id, sizeof(t->e[i].app_session_id), "%s", sid ? sid : "");
	t->e[i].n_users = 0;
}

/* 1 played (users, if any, who started it), 0 left, -1 unknown. */
static int gowithme_jfg_playing(const gowithme_jfg_t *t, const char *title_id, int *users, int *n_users)
{
	int i = gowithme_jfg_index(t, title_id);
	*n_users = 0;
	if(i < 0 || t->e[i].state == GOWITHME_JFG_UNSEEN) return -1;
	if(t->e[i].state == GOWITHME_JFG_CLOSED) return 0;
	*n_users = t->e[i].n_users;
	for(int k = 0; k < *n_users; k++) users[k] = t->e[i].users[k];
	return 1;
}

#ifndef GOWITHME_HOST_TEST

#include <sys/stat.h>

#include "clock.h"
#include "db.h"
#include "game.h"
#include "log.h"
#include "queue.h"
#include "session.h"
#include "state.h"
#include "upload.h"
#include "user.h"

#ifndef GOWITHME_JOURNAL_DB   /* a host test has its own */
#define GOWITHME_JOURNAL_DB "/system_data/priv/system_logger2/nobackup/database/sl2_log.db"
#endif
#define GOWITHME_PENDING_FILE GOWITHME_DATA_DIR "/pending.jsonl"
#define GOWITHME_POLLED_FILE GOWITHME_DATA_DIR "/polled.txt"
#define GOWITHME_JOURNALED_FILE GOWITHME_DATA_DIR "/journaled.txt"

/* The journal is read in place while the system writes to it several times
 * a second. A pass that overlaps a write is thrown away whole, so it must be
 * short: at most GOWITHME_JOURNAL_BATCH End rows out of the next
 * GOWITHME_JOURNAL_WINDOW rows at a time, the rest on later passes. The window
 * counts rows, not rowids: the system deletes old telemetry, and a journal
 * of months holds a few tens of thousands of rows under rowids in the
 * millions. */
#define GOWITHME_JOURNAL_BATCH  50
#define GOWITHME_JOURNAL_WINDOW 1000
/* A journal read for the first time holds months of rows, nearly all of them
 * telemetry: while a pass finds more to read, the poll goes on to the next
 * one, for at most this long and this many passes. Each pass is still short
 * and checked on its own. */
#define GOWITHME_JOURNAL_CATCHUP_SEC    5
#define GOWITHME_JOURNAL_CATCHUP_PASSES 100
/* Attempts per poll if the journal changes mid-read. */
#define GOWITHME_JOURNAL_TRIES 3
/* The clock offset comes from the latest rows, not the whole table: a full
 * scan reads 20 MB. The system writes a fresh row every few seconds. */
#define GOWITHME_JOURNAL_CALIBRATE_ROWS 256
/* With no waiting sessions the journal is read at most this often: it only
 * brings games played without the payload, which are not urgent. */
#define GOWITHME_JOURNAL_IDLE_SEC 60
/* After this many failed polls in a row, write to the log. */
#define GOWITHME_JOURNAL_FAILS_LOG 6
/* The longest wait for a second reading of the journal's clock. With no game
 * running the system can leave the journal alone for ten minutes. */
#define GOWITHME_JOURNAL_CLOCK_WAIT_SEC 900

/* How long a poll session waits for the journal to show it. */
#define GOWITHME_PENDING_WAIT_SEC 300
/* The journal exists but a session this old still waits, and this many polls
 * in a row could not read it: give up and trust the poll. The session alone
 * says little: after a night switched off its first poll finds it old. */
#define GOWITHME_PENDING_GIVE_UP_SEC 1800
#define GOWITHME_PENDING_GIVE_UP_POLLS 30

/* Journal clock minus system clock. */
static int64_t gowithme_journal_offset = 0;
static int gowithme_journal_offset_known = 0;
static gowithme_offsets_t gowithme_journal_offsets;
/* Whether sessions are dated by it, or it has been waited for long enough. */
static int gowithme_journal_dated = 0;
static int64_t gowithme_journal_max_row;  /* the journal's last rowid at the last pass, for status.txt */
static int gowithme_journal_rewinds;      /* passes of this run that went back over rows */

/* Journal sessions this run has queued, or found sent from the poll, by
 * sourceSessionId: a pass that goes back over rows reads their End again. A
 * pass goes back GOWITHME_JOURNAL_SLACK_SEC, a few sessions at most, and the
 * poll sessions that wait are as recent. */
#define GOWITHME_JOURNAL_DONE 64
static char gowithme_journal_done[GOWITHME_JOURNAL_DONE][GOWITHME_JOURNAL_ID_LEN];
static int gowithme_journal_done_n, gowithme_journal_done_next;

static int gowithme_journal_done_has(const char *id)
{
	for(int i = 0; i < gowithme_journal_done_n; i++)
		if(!strcmp(gowithme_journal_done[i], id)) return 1;
	return 0;
}

static void gowithme_journal_done_add(const char *id)
{
	if(!id[0]) return;
	snprintf(gowithme_journal_done[gowithme_journal_done_next], GOWITHME_JOURNAL_ID_LEN, "%s", id);
	gowithme_journal_done_next = (gowithme_journal_done_next + 1) % GOWITHME_JOURNAL_DONE;
	if(gowithme_journal_done_n < GOWITHME_JOURNAL_DONE) gowithme_journal_done_n++;
}

static gowithme_spans_t gowithme_journal_spans;  /* queued from the journal, copied to journaled.txt */
static gowithme_spans_t gowithme_live_spans;     /* queued from the poll, copied to polled.txt */

static struct { int64_t next_check; int forced; int fails; int missing_logged; } gowithme_journal_seen = { 0, 1, 0, 0 };
/* After the last pass that worked: whether more is left to read, and the
 * journal's last row then. */
static struct { int more; int64_t max_row; } gowithme_journal_behind = { 0, 0 };

/* What one pass read. It reaches the queue and state only if the journal
 * did not change during the pass. */
typedef struct
{
	gowithme_offsets_t offsets;
	int64_t offset;
	int offset_known;

	struct { gowithme_jsess_t s; int64_t row; int uid; } found[GOWITHME_JOURNAL_BATCH * GOWITHME_PLAYERS_MAX];
	int n_found;
	gowithme_jfg_t jfg;                       /* gowithme_jfg with this pass's rows */
	char running[GOWITHME_TITLE_ID_LEN];      /* the game loaded now, "" for none */
	int64_t from;      /* journal_last_row the pass started from */
	char from_id[48], from_time[32];   /* what that row was */
	int64_t rewound;   /* the mark the pass went back from, 0 if it did not */
	int recreated;     /* the database is new: read from its first row */
	int64_t last_row;  /* last row read */
	char last_id[48], last_time[32];   /* what that row is */
	int64_t max_row;
	char epoch[32];
	int more;

	/* When the games of pending.jsonl were not being played, system time
	 * (gowithme_journal_pending). */
	gowithme_spans_t idle;
} gowithme_jread_t;

static gowithme_jread_t gowithme_jread;
/* Played or left, per game, as of the last pass that went through. */
static gowithme_jfg_t gowithme_jfg;
/* How far back a game's last Start or End still says what it is doing. */
#define GOWITHME_JFG_LOOKBACK_SEC (12 * 3600)

/* Titles by title id: on the first run the journal may return hundreds of
 * sessions, and each must not copy app.db again. */
static void gowithme_journal_title(const char *title_id, char *out, size_t size)
{
	static struct { char id[GOWITHME_TITLE_ID_LEN]; char name[GOWITHME_TITLE_LEN]; } cache[16];
	static int cached = 0;

	for(int i = 0; i < cached; i++)
		if(!strcmp(cache[i].id, title_id)) { snprintf(out, size, "%s", cache[i].name); return; }

	if(!gowithme_game_title(title_id, out, size)) snprintf(out, size, "%s", title_id);

	if(cached < 16)
	{
		snprintf(cache[cached].id, GOWITHME_TITLE_ID_LEN, "%s", title_id);
		snprintf(cache[cached].name, GOWITHME_TITLE_LEN, "%s", out);
		cached++;
	}
}

/* polled.txt and journaled.txt: "PPSA35901 1760000000 1760000600 Fire" per
 * line, oldest first; lines from before profiles were kept have no name. */
static void gowithme_spans_save(const gowithme_spans_t *l, const char *path)
{
	char tmp[160];
	snprintf(tmp, sizeof(tmp), "%s.tmp", path);
	FILE *f = fopen(tmp, "w");

	if(!f) return;
	for(int i = 0; i < l->n; i++)
	{
		int k = (l->next - l->n + i + GOWITHME_SPANS) % GOWITHME_SPANS;
		fprintf(f, "%s %lld %lld %s\n", l->s[k].title_id, (long long)l->s[k].start, (long long)l->s[k].end,
		        l->s[k].account);
	}
	int failed = fflush(f) != 0 || ferror(f);
	fsync(fileno(f));
	fclose(f);

	if(failed) unlink(tmp);
	else rename(tmp, path);
}

static void gowithme_spans_load(gowithme_spans_t *l, const char *path)
{
	char id[GOWITHME_TITLE_ID_LEN];
	long long a, b;
	FILE *f = fopen(path, "r");
	char line[160], account[GOWITHME_ACCOUNT_LEN];

	if(!f) return;
	while(fgets(line, sizeof(line), f))
	{
		account[0] = 0;
		line[strcspn(line, "\n")] = 0;
		if(sscanf(line, "%15s %lld %lld %63[^\n]", id, &a, &b, account) >= 3)
			gowithme_spans_add(l, id, account, a, b);
	}
	fclose(f);
}

/* Once per run. */
static void gowithme_spans_load_once(void)
{
	static int loaded = 0;

	if(loaded) return;
	loaded = 1;
	gowithme_spans_load(&gowithme_live_spans, GOWITHME_POLLED_FILE);
	gowithme_spans_load(&gowithme_journal_spans, GOWITHME_JOURNALED_FILE);
}

/* Clock offset from the latest rows. 0 on an SQLite error. */
static int gowithme_journal_calibrate(sqlite3 *db, time_t mtime, gowithme_jread_t *r)
{
	sqlite3_stmt *q = NULL;
	char latest[32] = "";
	int rc;

	if(sqlite3_prepare_v2(db,
	       "SELECT created_date, updated_date FROM tbl_log ORDER BY rowid DESC LIMIT ?",
	       -1, &q, NULL) != SQLITE_OK)
		return 0;

	sqlite3_bind_int(q, 1, GOWITHME_JOURNAL_CALIBRATE_ROWS);
	while((rc = sqlite3_step(q)) == SQLITE_ROW)
		for(int i = 0; i < 2; i++)
		{
			const char *t = (const char *)sqlite3_column_text(q, i);
			if(t && strcmp(t, latest) > 0) snprintf(latest, sizeof(latest), "%s", t);
		}
	sqlite3_finalize(q);
	if(rc != SQLITE_DONE) return 0;

	int64_t t;
	if(gowithme_journal_time(latest, &t))
	{
		r->offset = gowithme_offsets_sample(&r->offsets, t, (int64_t)mtime);
		r->offset_known = 1;
	}
	return 1;
}

/* The users of a row from its columns: user_id0..3 at col, header after. */
static int gowithme_journal_row_users(sqlite3_stmt *q, int col, int header_col, int *users)
{
	int64_t cols[4];
	for(int i = 0; i < 4; i++) cols[i] = sqlite3_column_int64(q, col + i);
	return gowithme_journal_users(cols, (const char *)sqlite3_column_text(q, header_col), users);
}

/* A Start or End row into r->jfg; an End of a game also into r->found, once
 * per player it names. */
static void gowithme_journal_take_row(gowithme_jread_t *r, int64_t row, const char *ev, const char *created,
                                 const char *log, const int *users, int n_users)
{
	char title_id[GOWITHME_TITLE_ID_LEN], sid[24] = "";

	if(!ev || !log || !gowithme_journal_is_game(log, title_id, sizeof(title_id))) return;
	gowithme_json_get_str(log, "appSessionId", sid, sizeof(sid));

	if(!strcmp(ev, "ApplicationSessionStart"))
	{
		int again = r->rewound && r->from_time[0] && created && strcmp(created, r->from_time) <= 0;
		gowithme_jfg_start(&r->jfg, title_id, sid, users, n_users, again);
		return;
	}

	gowithme_jfg_end(&r->jfg, title_id, sid);

	gowithme_jsess_t js;
	if(!gowithme_journal_parse_end(log, created, &js) || js.seconds < GOWITHME_MIN_SESSION_SEC) return;
	for(int k = 0; k < (n_users ? n_users : 1); k++)
	{
		if(r->n_found >= (int)(sizeof(r->found) / sizeof(r->found[0]))) return;
		r->found[r->n_found].s = js;
		r->found[r->n_found].row = row;
		r->found[r->n_found].uid = n_users ? users[k] : -1;
		r->n_found++;
	}
}

/* What row `row` is: its record_id and created_date. 1 if it exists, 0 if
 * not, -1 on an SQLite error. A firmware whose tbl_log has no record_id is
 * told rows apart by time alone. */
static int gowithme_journal_row_identity(sqlite3 *db, int64_t row, char id[48], char created[32])
{
	sqlite3_stmt *q = NULL;

	id[0] = created[0] = 0;
	if(sqlite3_prepare_v2(db, "SELECT record_id, created_date FROM tbl_log WHERE rowid = ?", -1, &q, NULL) != SQLITE_OK &&
	   sqlite3_prepare_v2(db, "SELECT NULL, created_date FROM tbl_log WHERE rowid = ?", -1, &q, NULL) != SQLITE_OK)
		return -1;
	sqlite3_bind_int64(q, 1, row);

	int rc = sqlite3_step(q);
	if(rc == SQLITE_ROW)
	{
		const char *a = (const char *)sqlite3_column_text(q, 0), *b = (const char *)sqlite3_column_text(q, 1);
		snprintf(id, 48, "%s", a ? a : "");
		snprintf(created, 32, "%s", b ? b : "");
	}
	sqlite3_finalize(q);
	return rc == SQLITE_ROW ? 1 : rc == SQLITE_DONE ? 0 : -1;
}

/* The newest row at or below `below` created no later than `bound`. Rows lie
 * in the order they were written, so this is a binary search by rowid: a few
 * dozen lookups, however many rows came since. 0 if there is none, -1 on an
 * SQLite error. */
static int64_t gowithme_journal_row_before(sqlite3 *db, int64_t below, const char *bound)
{
	sqlite3_stmt *q = NULL;
	int64_t lo = 0, hi = below, best = 0;

	if(sqlite3_prepare_v2(db, "SELECT rowid, created_date FROM tbl_log WHERE rowid <= ? ORDER BY rowid DESC LIMIT 1",
	                      -1, &q, NULL) != SQLITE_OK)
		return -1;

	/* The answer is best or lies in (lo, hi]. */
	while(hi > lo)
	{
		int64_t mid = lo + (hi - lo + 1) / 2;

		sqlite3_reset(q);
		sqlite3_bind_int64(q, 1, mid);
		int rc = sqlite3_step(q);
		if(rc == SQLITE_DONE) { lo = mid; continue; }
		if(rc != SQLITE_ROW) { best = -1; break; }

		int64_t row = sqlite3_column_int64(q, 0);
		const char *created = (const char *)sqlite3_column_text(q, 1);
		if(created && strcmp(created, bound) <= 0) { best = row; lo = mid; }
		else hi = row - 1;
	}
	sqlite3_finalize(q);
	return best;
}

/* What row the pass stops on, for the next pass to check. 0 on an SQLite
 * error. */
static int gowithme_journal_mark(sqlite3 *db, gowithme_jread_t *r)
{
	if(r->last_row <= 0) { r->last_id[0] = r->last_time[0] = 0; return 1; }
	return gowithme_journal_row_identity(db, r->last_row, r->last_id, r->last_time) >= 0;
}

/* The journal time of the newest row, 0 for an empty table. 0 on an SQLite
 * error, 1 otherwise. */
static int gowithme_journal_newest_time(sqlite3 *db, int64_t *t)
{
	sqlite3_stmt *q = NULL;

	*t = 0;
	if(sqlite3_prepare_v2(db, "SELECT created_date FROM tbl_log ORDER BY rowid DESC LIMIT 1", -1, &q, NULL) != SQLITE_OK)
		return 0;
	int rc = sqlite3_step(q);
	if(rc == SQLITE_ROW && !gowithme_journal_time((const char *)sqlite3_column_text(q, 0), t)) *t = 0;
	sqlite3_finalize(q);
	return rc == SQLITE_ROW || rc == SQLITE_DONE;
}

/* New Start and End rows after r->from. 0 on an SQLite error.
 *
 * The mark first: if its row is gone or another row holds its rowid, rows
 * were deleted and new ones may have taken their rowids (the top of this
 * file). Everything written since then lies above
 * the newest row created before the mark's, less GOWITHME_JOURNAL_SLACK_SEC
 * for rows written in the same second. The window is counted from the
 * mark's own rowid, not from where reading went back to: otherwise, where
 * the last GOWITHME_JOURNAL_SLACK_SEC hold more rows than a window, every
 * pass would end short of the last and never get further. A mark saved by
 * an older version, with no time of its own, goes back
 * GOWITHME_JFG_LOOKBACK_SEC from the newest row. */
static int gowithme_journal_scan_ends(sqlite3 *db, gowithme_jread_t *r)
{
	sqlite3_stmt *q = NULL;
	int rows = 0, rc;

	if(sqlite3_prepare_v2(db, "SELECT ifnull(max(rowid), 0) FROM tbl_log", -1, &q, NULL) != SQLITE_OK) return 0;
	rc = sqlite3_step(q);
	r->max_row = sqlite3_column_int64(q, 0);
	sqlite3_finalize(q);
	if(rc != SQLITE_ROW) return 0;

	if(r->from > 0)
	{
		char id[48], created[32];
		int found = gowithme_journal_row_identity(db, r->from, id, created);

		if(found < 0) return 0;
		if(!found || !gowithme_journal_same_row(id, created, r->from_id, r->from_time))
		{
			int64_t t = 0;
			char bound[32] = "";

			if(r->from_time[0] && gowithme_journal_time(r->from_time, &t)) t -= GOWITHME_JOURNAL_SLACK_SEC;
			else if(!gowithme_journal_newest_time(db, &t)) return 0;
			else if(t) t -= GOWITHME_JFG_LOOKBACK_SEC;
			if(t > 0) gowithme_journal_time_str(bound, t);

			int64_t back = gowithme_journal_row_before(db, r->from < r->max_row ? r->from : r->max_row, bound);
			if(back < 0) return 0;
			if(back < r->from) r->rewound = r->from;
			r->from = back;
		}
	}

	r->last_row = r->from;
	if(r->max_row <= r->from) return gowithme_journal_mark(db, r);

	/* Where the window ends: the rowid of its last row, found on the table's
	 * own tree without reading any row. */
	int64_t upper = r->max_row, counted_from = r->from;
	if(r->rewound && r->from_time[0]) counted_from = r->rewound < r->max_row ? r->rewound : r->max_row;
	if(sqlite3_prepare_v2(db, "SELECT rowid FROM tbl_log WHERE rowid > ? ORDER BY rowid LIMIT 1 OFFSET ?",
	                      -1, &q, NULL) != SQLITE_OK)
		return 0;
	sqlite3_bind_int64(q, 1, counted_from);
	sqlite3_bind_int(q, 2, GOWITHME_JOURNAL_WINDOW - 1);
	rc = sqlite3_step(q);
	if(rc == SQLITE_ROW) upper = sqlite3_column_int64(q, 0);
	sqlite3_finalize(q);
	if(rc != SQLITE_ROW && rc != SQLITE_DONE) return 0;

	if(sqlite3_prepare_v2(db,
	       "SELECT rowid, event_id, created_date, log, user_id0, user_id1, user_id2, user_id3, log_header "
	       "FROM tbl_log WHERE event_id IN ('ApplicationSessionStart', 'ApplicationSessionEnd') "
	       "AND rowid > ? AND rowid <= ? ORDER BY rowid LIMIT ?",
	       -1, &q, NULL) != SQLITE_OK)
		return 0;

	sqlite3_bind_int64(q, 1, r->from);
	sqlite3_bind_int64(q, 2, upper);
	sqlite3_bind_int(q, 3, GOWITHME_JOURNAL_BATCH);

	while((rc = sqlite3_step(q)) == SQLITE_ROW)
	{
		int64_t row = sqlite3_column_int64(q, 0);
		int users[GOWITHME_PLAYERS_MAX];
		int n_users = gowithme_journal_row_users(q, 4, 8, users);

		rows++;
		r->last_row = row;
		gowithme_journal_take_row(r, row, (const char *)sqlite3_column_text(q, 1), (const char *)sqlite3_column_text(q, 2),
		                     (const char *)sqlite3_column_text(q, 3), users, n_users);
	}
	sqlite3_finalize(q);
	if(rc != SQLITE_DONE) return 0;

	/* The whole window was scanned, so the mark moves to its end rather than
	 * to the last End row: otherwise every poll would page through thousands
	 * of telemetry rows after it again. New rows go above max(rowid), and if
	 * the rows above the mark are deleted first, the mark's row goes too. */
	if(rows < GOWITHME_JOURNAL_BATCH) r->last_row = upper;
	r->more = r->last_row < r->max_row;
	return gowithme_journal_mark(db, r);
}

/* A loaded game this run has no word on: its newest Start or End row up to
 * the scanned mark, no older than GOWITHME_JFG_LOOKBACK_SEC. Once per game and
 * run; nothing found is remembered too. 0 on an SQLite error. */
static int gowithme_journal_look_back(sqlite3 *db, gowithme_jread_t *r, const char *title_id)
{
	sqlite3_stmt *q = NULL;
	char needle[48];
	int rc = SQLITE_DONE, found = 0;

	snprintf(needle, sizeof(needle), "\"appTitleId\":\"%s\"", title_id);
	if(sqlite3_prepare_v2(db,
	       "SELECT rowid, event_id, created_date, log, user_id0, user_id1, user_id2, user_id3, log_header "
	       "FROM tbl_log WHERE event_id IN ('ApplicationSessionStart', 'ApplicationSessionEnd') "
	       "AND rowid <= ? ORDER BY rowid DESC",
	       -1, &q, NULL) != SQLITE_OK)
		return 0;
	sqlite3_bind_int64(q, 1, r->last_row);

	while(!found && (rc = sqlite3_step(q)) == SQLITE_ROW)
	{
		const char *ev = (const char *)sqlite3_column_text(q, 1);
		const char *created = (const char *)sqlite3_column_text(q, 2);
		const char *log = (const char *)sqlite3_column_text(q, 3);
		int64_t t;

		if(!gowithme_journal_time(created, &t)) continue;
		if(r->offsets.latest && t < r->offsets.latest - GOWITHME_JFG_LOOKBACK_SEC) break;
		if(!log || !strstr(log, needle)) continue;

		char sid[24] = "";
		int users[GOWITHME_PLAYERS_MAX], n_users = gowithme_journal_row_users(q, 4, 8, users);
		gowithme_json_get_str(log, "appSessionId", sid, sizeof(sid));
		if(!strcmp(ev, "ApplicationSessionStart")) gowithme_jfg_start(&r->jfg, title_id, sid, users, n_users, 0);
		else gowithme_jfg_end(&r->jfg, title_id, sid);
		found = 1;
	}
	sqlite3_finalize(q);
	if(!found && rc != SQLITE_ROW && rc != SQLITE_DONE) return 0;
	if(!found) r->jfg.e[gowithme_jfg_slot(&r->jfg, title_id)].state = GOWITHME_JFG_UNSEEN;
	return 1;
}

/* Whether the session a game was in at `end` may still go on: the game is in
 * memory, and the journal, as far as it is read, has not ended it. For no
 * longer than GOWITHME_JFG_LOOKBACK_SEC: an End can be deleted unread. */
static int gowithme_journal_goes_on(const gowithme_jfg_t *t, int64_t offset, const char *running, const char *title_id,
                               int64_t end, int64_t now)
{
	int i = gowithme_jfg_index(t, title_id);
	int64_t start;

	if(!running || strcmp(running, title_id) || now - end >= GOWITHME_JFG_LOOKBACK_SEC) return 0;
	if(i < 0 || t->e[i].state == GOWITHME_JFG_UNSEEN) return 1;
	if(t->e[i].state == GOWITHME_JFG_CLOSED) return 0;
	return !gowithme_journal_session_start(t->e[i].app_session_id, &start) || start - offset < end;
}

/* Into r->idle, when the journal says the game was not being played between
 * js and je (journal clock): from an End to the next session. So does an app
 * that is no game, and a session under GOWITHME_MIN_SESSION_SEC, which is not
 * queued. 0 on an SQLite error.
 *
 * Rows go from newest to oldest, down to the one that says whether the game
 * was being played at js. A Start without an End, and time no row speaks of,
 * are not idle: a console that died writes no End, and the system deletes
 * rows. */
static int gowithme_journal_idle(sqlite3 *db, gowithme_jread_t *r, const char *title_id, int64_t js, int64_t je)
{
	sqlite3_stmt *q = NULL;
	char needle[48];
	int64_t from = je + 1, next = je;   /* where the row's session begins, and the one after it */
	int rc = SQLITE_DONE;

	snprintf(needle, sizeof(needle), "\"appTitleId\":\"%s\"", title_id);
	if(sqlite3_prepare_v2(db,
	       "SELECT event_id, created_date, log FROM tbl_log "
	       "WHERE event_id IN ('ApplicationSessionStart', 'ApplicationSessionEnd') ORDER BY rowid DESC",
	       -1, &q, NULL) != SQLITE_OK)
		return 0;

	while(from > js && (rc = sqlite3_step(q)) == SQLITE_ROW)
	{
		const char *ev = (const char *)sqlite3_column_text(q, 0);
		const char *created = (const char *)sqlite3_column_text(q, 1);
		const char *log = (const char *)sqlite3_column_text(q, 2);
		char category[32];
		gowithme_jsess_t s;
		int64_t t;

		if(!ev || !gowithme_journal_time(created, &t)) continue;
		if(t < js - GOWITHME_JFG_LOOKBACK_SEC) break;
		if(!log || !strstr(log, needle)) continue;

		if(gowithme_json_get_str(log, "appCategoryType", category, sizeof(category)) && !strstr(category, "game"))
		{
			gowithme_spans_add(&r->idle, title_id, "", js - r->offset, je - r->offset);
			break;
		}

		if(!strcmp(ev, "ApplicationSessionStart")) from = t;
		else
		{
			if(!gowithme_journal_parse_end(log, created, &s)) continue;
			from = s.start;
			if(t < next) gowithme_spans_add(&r->idle, title_id, "", t - r->offset, next - r->offset);
			if(s.seconds < GOWITHME_MIN_SESSION_SEC)
				gowithme_spans_add(&r->idle, title_id, "", s.start - r->offset, t - r->offset);
		}
		if(from < next) next = from;
	}

	sqlite3_finalize(q);
	return rc == SQLITE_ROW || rc == SQLITE_DONE;
}

/* r->idle for the sessions in pending.jsonl that do not go on. 0 on an SQLite
 * error. */
static int gowithme_journal_pending(sqlite3 *db, gowithme_jread_t *r)
{
	static char buf[16384];

	if(!r->offset_known || !gowithme_queue_read(GOWITHME_PENDING_FILE, buf, sizeof(buf))) return 1;

	for(char *line = buf, *nl; (nl = strchr(line, '\n')); line = nl + 1)
	{
		char title_id[GOWITHME_TITLE_ID_LEN], account[GOWITHME_ACCOUNT_LEN];
		int64_t start, end;

		*nl = 0;
		if(!gowithme_session_line_span(line, title_id, sizeof(title_id), account, sizeof(account), &start, &end)) continue;
		if(gowithme_journal_goes_on(&r->jfg, r->offset, r->running, title_id, end, gowithme_now_raw())) continue;
		if(!gowithme_journal_idle(db, r, title_id, start + r->offset, end + r->offset)) return 0;
	}
	return 1;
}

/* One pass over the journal. Returns 1 if it was read and did not change
 * meanwhile; otherwise *why says why not. A quick pass only reads on from
 * the mark: the clock and the loaded game keep what the poll's first pass
 * said of them, and the waiting sessions are the next poll's. */
static int gowithme_journal_read(gowithme_state_t *state, gowithme_jread_t *r, const char *running, int quick, char *why,
                            size_t why_size)
{
	gowithme_db_stamp_t before, after;

	memset(r, 0, sizeof(*r));
	r->jfg = gowithme_jfg;
	snprintf(r->running, sizeof(r->running), "%s", running ? running : "");
	r->offsets = gowithme_journal_offsets;
	r->offset = gowithme_journal_offset;
	r->offset_known = gowithme_journal_offset_known;
	r->from = state->journal_last_row;
	snprintf(r->from_id, sizeof(r->from_id), "%s", state->journal_last_id);
	snprintf(r->from_time, sizeof(r->from_time), "%s", state->journal_last_time);

	if(!gowithme_db_stamp(GOWITHME_JOURNAL_DB, &before)) { snprintf(why, why_size, "being written"); return 0; }

	sqlite3 *db = gowithme_db_open_inplace(GOWITHME_JOURNAL_DB);
	if(!db) { snprintf(why, why_size, "cannot be opened"); return 0; }

	/* The config's created_date is set when the database is created and does
	 * not change as tbl_log rows rotate. A small table, one row by rowid. */
	sqlite3_stmt *generation = NULL;
	int epoch_ok = sqlite3_prepare_v2(db,
	    "SELECT created_date FROM tbl_config ORDER BY rowid LIMIT 1", -1, &generation, NULL) == SQLITE_OK;
	if(epoch_ok && sqlite3_step(generation) == SQLITE_ROW)
	{
		const char *epoch = (const char *)sqlite3_column_text(generation, 0);
		if(epoch) snprintf(r->epoch, sizeof(r->epoch), "%s", epoch);
	}
	sqlite3_finalize(generation);
	if(!epoch_ok || !r->epoch[0])
	{
		snprintf(why, why_size, "unknown journal generation");
		sqlite3_close(db);
		return 0;
	}
	r->from = gowithme_journal_cursor(r->from, state->journal_epoch, r->epoch);
	if(r->from != state->journal_last_row)
	{
		r->recreated = 1;
		r->from_id[0] = r->from_time[0] = 0;
		memset(&r->offsets, 0, sizeof(r->offsets));
		r->offset_known = 0;
	}

	int ok = quick ? gowithme_journal_scan_ends(db, r)
	       : gowithme_journal_calibrate(db, before.mtime, r) &&
	         (!r->offset_known || gowithme_journal_scan_ends(db, r)) &&
	         (!r->running[0] || gowithme_jfg_index(&r->jfg, r->running) >= 0 || gowithme_journal_look_back(db, r, r->running)) &&
	         gowithme_journal_pending(db, r);
	if(!ok) snprintf(why, why_size, "%s", sqlite3_errmsg(db));
	sqlite3_close(db);

	if(ok && !(gowithme_db_stamp(GOWITHME_JOURNAL_DB, &after) && gowithme_db_stamp_same(&before, &after)))
	{
		snprintf(why, why_size, "changed during the read");
		ok = 0;
	}
	return ok;
}

/* What the pass read and state keeps, on disk. */
static void gowithme_journal_keep_mark(gowithme_state_t *state, const char *epoch, int64_t row, const char *id, const char *time)
{
	if(row == state->journal_last_row && !strcmp(state->journal_epoch, epoch) &&
	   !strcmp(state->journal_last_id, id) && !strcmp(state->journal_last_time, time))
		return;
	snprintf(state->journal_epoch, sizeof(state->journal_epoch), "%s", epoch);
	state->journal_last_row = row;
	snprintf(state->journal_last_id, sizeof(state->journal_last_id), "%s", id);
	snprintf(state->journal_last_time, sizeof(state->journal_last_time), "%s", time);
	gowithme_state_save(state);
}

/* Queue what the pass read and update state. Returns how many were queued.
 * While the journal's clock rests on one reading, only what is played is
 * taken: the mark stays, and later passes read the same rows again. */
static int gowithme_journal_commit(gowithme_state_t *state, const char *cfg_account, gowithme_jread_t *r)
{
	static int64_t unsure_since = 0;
	int64_t now = gowithme_now_raw();
	int queued = 0;

	if(r->offset_known && gowithme_offsets_sure(&r->offsets)) unsure_since = 0;
	else if(!unsure_since || now < unsure_since) unsure_since = now;
	gowithme_journal_dated = !unsure_since || now - unsure_since >= GOWITHME_JOURNAL_CLOCK_WAIT_SEC;

	if(!r->offset_known) return 0;

	if(!gowithme_journal_offset_known || r->offset - gowithme_journal_offset > 5 || gowithme_journal_offset - r->offset > 5)
		gowithme_log("journal: its clock minus system = %lld s", (long long)r->offset);
	gowithme_journal_offsets = r->offsets;
	gowithme_journal_offset = r->offset;
	gowithme_journal_offset_known = 1;
	gowithme_jfg = r->jfg;
	gowithme_journal_max_row = r->max_row;

	if(r->recreated)
	{
		gowithme_log("journal: generation changed from %s to %s, database recreated",
		        state->journal_epoch, r->epoch);
		gowithme_journal_keep_mark(state, r->epoch, 0, "", "");
	}

	if(!gowithme_journal_dated) return 0;

	if(r->rewound) gowithme_journal_rewinds++;
	if(r->rewound && !r->from_time[0])
		gowithme_log("journal: the mark at row %lld has no time (an older version saved it), reading again from row %lld (last row %lld)",
		        (long long)r->rewound, (long long)r->from, (long long)r->max_row);
	else if(r->rewound && gowithme_journal_rewinds == 1)
		gowithme_log("journal: row %lld was deleted or replaced, reading again from row %lld (last row %lld); "
		        "later ones are only counted in status.txt",
		        (long long)r->rewound, (long long)r->from, (long long)r->max_row);

	for(int i = 0; i < r->n_found; i++)
	{
		const gowithme_jsess_t *js = &r->found[i].s;
		int64_t start = js->start - gowithme_journal_offset, end = js->end - gowithme_journal_offset;
		char account[GOWITHME_ACCOUNT_LEN], title[GOWITHME_TITLE_LEN], started[GOWITHME_ISO_LEN], ended[GOWITHME_ISO_LEN];
		char line[GOWITHME_RECORD_MAX];

		gowithme_user_account(cfg_account, r->found[i].uid > 0 ? r->found[i].uid : gowithme_user_foreground(),
		                 account, sizeof(account));

		/* One profile for everyone (config.cfg): one session per game session. */
		int again = 0;
		for(int j = 0; j < i && cfg_account && cfg_account[0]; j++)
			if(!strcmp(r->found[j].s.title_id, js->title_id) && !strcmp(r->found[j].s.app_session_id, js->app_session_id))
				again = 1;
		if(again) continue;

		/* An End without an appSessionId has no sourceSessionId; its row
		 * still names it. */
		char id[GOWITHME_JOURNAL_ID_LEN];
		gowithme_journal_session_id(id, js, r->found[i].uid);
		if(!id[0])
			snprintf(id, sizeof(id), "noid:%08x:%s:%lld:%lld", (unsigned)r->found[i].uid, js->title_id,
			         (long long)js->start, (long long)js->end);
		if(gowithme_journal_done_has(id)) continue;

		/* What the poll already sent of it stays out, unless that would
		 * lose more than it keeps from being counted twice: a line holds
		 * one piece, the longest. */
		gowithme_jsess_t part = *js;
		int64_t from = start, to = end, whole = end - start;
		int64_t left = gowithme_spans_left(&gowithme_live_spans, js->title_id, account, &from, &to);
		int cut = whole - left > left - (to - from);
		if(cut) part.seconds = js->seconds * (to - from) / whole;
		if(gowithme_spans_trifle(left, whole) || part.seconds < GOWITHME_MIN_SESSION_SEC)
		{
			gowithme_log("journal: %s already sent from the poll, skipping", js->title_id);
			gowithme_journal_done_add(id);
			continue;
		}
		if(cut)
		{
			gowithme_log("journal: %s partly sent from the poll, sending the rest", js->title_id);
			start = from;
			end = to;
		}
		gowithme_journal_title(js->title_id, title, sizeof(title));
		gowithme_iso_from_unix(started, start);
		gowithme_iso_from_unix(ended, end);

		size_t len = gowithme_journal_record(line, sizeof(line) - 1, account, &part, r->found[i].uid, title,
		                                started, ended);
		line[len++] = '\n';

		/* The queue refused: the mark stops before this row, which will be
		 * processed again. That rowid may hold no row, so the mark carries
		 * this row's time: the next pass goes back to the row before it. */
		if(gowithme_queue_append(GOWITHME_SESSION_QUEUE, line, len) != 0)
		{
			gowithme_log("journal: session %s not queued", js->title_id);
			r->last_row = r->found[i].row - 1;
			r->last_id[0] = 0;
			gowithme_journal_time_str(r->last_time, js->end);
			r->more = 1;
			break;
		}

		gowithme_spans_add(&gowithme_journal_spans, js->title_id, account, start, end);
		gowithme_journal_done_add(id);
		gowithme_log("journal: %s %s - %s, %lld s (%s)", js->title_id, started, ended, (long long)part.seconds, account);
		queued++;
	}

	if(queued) gowithme_spans_save(&gowithme_journal_spans, GOWITHME_JOURNALED_FILE);

	gowithme_journal_keep_mark(state, r->epoch, r->last_row, r->last_id, r->last_time);
	return queued;
}

/* Queues a poll session, less what the journal has queued and the time it
 * says the game was not being played: a line for each piece left. Returns the
 * seconds queued, -1 if the queue refused. */
static int64_t gowithme_pending_send(const char *line, size_t len, const char *title_id, const char *account,
                                int64_t start, int64_t end, const gowithme_spans_t *idle)
{
	char piece[GOWITHME_RECORD_MAX], title[GOWITHME_TITLE_LEN] = "", started[GOWITHME_ISO_LEN], ended[GOWITHME_ISO_LEN];
	int64_t sent = 0, until;

	for(int64_t at = start; gowithme_spans_gap(&gowithme_journal_spans, idle, title_id, account, &at, &until, end); at = until)
	{
		if(gowithme_spans_trifle(until - at, end - start) || until - at < GOWITHME_MIN_SESSION_SEC) continue;
		if(at != start || until != end)
		{
			gowithme_json_get_str(line, "title", title, sizeof(title));
			gowithme_iso_from_unix(started, at);
			gowithme_iso_from_unix(ended, until);
			len = gowithme_build_session(piece, sizeof(piece) - 1, account, title_id, title[0] ? title : title_id,
			                        started, ended, until - at);
			piece[len++] = '\n';
		}
		if(gowithme_queue_append(GOWITHME_SESSION_QUEUE, at != start || until != end ? piece : line, len) != 0) return -1;
		gowithme_spans_add(&gowithme_live_spans, title_id, account, at, until);
		sent += until - at;
	}
	return sent;
}

/* Poll sessions from pending.jsonl. One the journal has queued is dropped,
 * and one that may still go on waits for its End (gowithme_journal_goes_on). The
 * others wait GOWITHME_PENDING_WAIT_SEC, and then what the journal has not brought
 * of them is queued from the poll; should its own copy come later, only what
 * the poll has not sent of that is queued (polled.txt).
 *
 * idle is when the journal says their games were not being played, NULL while
 * it has no answer; running is the loaded game, NULL for none. */
static int gowithme_pending_settle(const gowithme_spans_t *idle, const char *running, int journal_exists, int64_t now)
{
	static char buf[16384];
	char keep[sizeof(buf)];
	size_t kept = 0;
	int queued = 0, given_up = gowithme_journal_seen.fails >= GOWITHME_PENDING_GIVE_UP_POLLS;

	size_t len = gowithme_queue_read(GOWITHME_PENDING_FILE, buf, sizeof(buf));
	if(!len) return 0;

	for(char *line = buf, *nl; (nl = strchr(line, '\n')); line = nl + 1)
	{
		size_t line_len = (size_t)(nl - line) + 1;
		char title_id[GOWITHME_TITLE_ID_LEN], account[GOWITHME_ACCOUNT_LEN];
		int64_t start, end;

		*nl = 0;
		int parsed = gowithme_session_line_span(line, title_id, sizeof(title_id), account, sizeof(account), &start, &end);
		if(!parsed) gowithme_log("pending: unparsable line dropped: %.80s", line);
		*nl = '\n';
		if(!parsed) continue;

		int64_t s = start, e = end, old = now - end;
		if(gowithme_spans_trifle(gowithme_spans_left(&gowithme_journal_spans, title_id, account, &s, &e), end - start))
		{
			gowithme_log("pending: %s queued from the journal, poll session dropped", title_id);
			continue;
		}

		int due = !journal_exists ||
		          (((idle && old >= GOWITHME_PENDING_WAIT_SEC) || (given_up && old >= GOWITHME_PENDING_GIVE_UP_SEC)) &&
		           !gowithme_journal_goes_on(&gowithme_jfg, gowithme_journal_offset, running, title_id, end, now));
		int64_t sent = due ? gowithme_pending_send(line, line_len, title_id, account, start, end, idle) : -1;
		if(sent > 0)
		{
			gowithme_log("pending: %s not brought by the journal, sending the poll session (%lld of %lld s)", title_id,
			        (long long)sent, (long long)(end - start));
			queued++;
		}
		else if(!sent) gowithme_log("pending: %s was not being played by the journal, poll session dropped", title_id);
		else if(kept + line_len < sizeof(keep))
		{
			memcpy(keep + kept, line, line_len);
			kept += line_len;
		}
	}

	if(queued) gowithme_spans_save(&gowithme_live_spans, GOWITHME_POLLED_FILE);

	/* All of them wait, for hours if a game is being played. */
	if(kept == len && (long)len >= gowithme_file_size(GOWITHME_PENDING_FILE)) return queued;

	/* Append what remains first, then cut what was read: a crash in between
	 * repeats a line, and the server collapses identical lines. */
	if(kept && gowithme_queue_append(GOWITHME_PENDING_FILE, keep, kept) != 0) return queued;
	gowithme_queue_consume(GOWITHME_PENDING_FILE, len);

	return queued;
}

/* A poll session closed: wait for the journal. */
static void gowithme_pending_add(const char *line, size_t len)
{
	if(gowithme_queue_append(GOWITHME_PENDING_FILE, line, len) != 0)
		gowithme_log("pending: session not saved: %.*s", (int)len - 1, line);
	else
		gowithme_log("poll session: %.*s", (int)len - 1, line);
}

/* Whether the journal says the loaded game title_id is being played: 1 yes
 * (users: who started it, if the rows say), 0 left (still loaded), -1 no word
 * (the journal is unreadable, or silent about it). */
static int gowithme_journal_playing(const char *title_id, int *users, int *n_users)
{
	return gowithme_jfg_playing(&gowithme_jfg, title_id, users, n_users);
}

/* Called on every poll; running is the loaded game, NULL for none. Returns
 * how many sessions were queued. */
static int gowithme_journal_poll(gowithme_state_t *state, const char *cfg_account, int64_t now, const char *running)
{
	struct stat st;
	char why[128] = "";
	int queued = 0, ok = 0, passes = 0;
	int exists = stat(GOWITHME_JOURNAL_DB, &st) == 0;
	int waiting = gowithme_file_size(GOWITHME_PENDING_FILE) > 0;

	/* The journal should confirm a waiting session quickly: that decides
	 * when the "recorded" notification arrives. */
	/* While a game is loaded, every poll: the journal says whether it is played. */
	if(!waiting && !running && !gowithme_journal_seen.forced && now < gowithme_journal_seen.next_check) return 0;
	gowithme_journal_seen.next_check = now + GOWITHME_JOURNAL_IDLE_SEC;

	gowithme_spans_load_once();

	if(!exists)
	{
		if(!gowithme_journal_seen.missing_logged) gowithme_log("journal %s missing, sessions come from the poll only", GOWITHME_JOURNAL_DB);
		gowithme_journal_seen.missing_logged = 1;
	}
	else
	{
		gowithme_journal_seen.missing_logged = 0;
		for(int i = 0; i < GOWITHME_JOURNAL_TRIES && !ok; i++) ok = gowithme_journal_read(state, &gowithme_jread, running, 0, why, sizeof(why));
	}

	if(ok)
	{
		if(gowithme_journal_seen.fails >= GOWITHME_JOURNAL_FAILS_LOG)
			gowithme_log("journal: readable again after %d failed polls", gowithme_journal_seen.fails);
		gowithme_journal_seen.fails = 0;
		queued += gowithme_journal_commit(state, cfg_account, &gowithme_jread);

		/* Far behind: on through the journal without waiting for the next
		 * poll. A pass that fails here is simply the next poll's. */
		int misses = 0;
		int64_t from = state->journal_last_row, until = gowithme_now_raw() + GOWITHME_JOURNAL_CATCHUP_SEC;
		while(gowithme_journal_dated && gowithme_jread.more && passes < GOWITHME_JOURNAL_CATCHUP_PASSES &&
		      gowithme_now_raw() < until)
		{
			static gowithme_jread_t next;
			char skip[128];

			if(!gowithme_journal_read(state, &next, running, 1, skip, sizeof(skip)))
			{
				misses++;
				continue;
			}
			gowithme_jread = next;
			queued += gowithme_journal_commit(state, cfg_account, &gowithme_jread);
			passes++;
		}
		gowithme_journal_behind.more = gowithme_jread.more;
		gowithme_journal_behind.max_row = gowithme_jread.max_row;
		if(passes)
			gowithme_log("journal: catching up, rows %lld to %lld of %lld in %d passes (%d thrown away)", (long long)from,
			        (long long)state->journal_last_row, (long long)gowithme_jread.max_row, passes, misses);
	}
	else if(exists)
	{
		/* A pass that overlaps a write is routine. Log only when it drags on:
		 * poll sessions then go out only after half an hour. */
		gowithme_journal_seen.fails++;
		if(gowithme_journal_seen.fails == GOWITHME_JOURNAL_FAILS_LOG || gowithme_journal_seen.fails % 360 == 0)
			gowithme_log("journal: unreadable for %d polls in a row (%s), poll sessions go out in %d min",
			        gowithme_journal_seen.fails, why, GOWITHME_PENDING_GIVE_UP_SEC / 60);
	}

	/* What the first pass said of the waiting sessions holds only if it left
	 * nothing to read. */
	int answers = ok && gowithme_journal_dated && !passes && !gowithme_jread.more;
	if(waiting) queued += gowithme_pending_settle(answers ? &gowithme_jread.idle : NULL, running, exists, now);

	/* Not read, not all of it, or only to learn its clock: again on the next poll. */
	gowithme_journal_seen.forced = exists && (!ok || !gowithme_journal_dated || gowithme_jread.more);

	return queued;
}

/* How far the journal is read, in percent, while there is more of it to
 * read; -1 once the tracker has caught up (or has not looked yet). */
static int gowithme_journal_progress(const gowithme_state_t *state)
{
	if(!gowithme_journal_behind.more || gowithme_journal_behind.max_row <= 0) return -1;

	int64_t pct = state->journal_last_row * 100 / gowithme_journal_behind.max_row;
	return pct < 0 ? 0 : pct > 99 ? 99 : (int)pct;
}

#endif /* GOWITHME_HOST_TEST */

#endif /* GOWITHME_JOURNAL_H */
