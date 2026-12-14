/* Uploads to the server.
 *
 *   POST /ingest/v1/heartbeat: who is playing, once a minute and on every change;
 *   POST /ingest/v1/sessions:  a batch of closed sessions from the queue;
 *   POST /ingest/v1/trophies:  one trophy queue line per request.
 *
 * Only the sessions response is read, for the "recorded" notification
 * (reply.h). GET /sync and watermark backfill are not used: the queues on
 * disk are the source of truth and the server is idempotent.
 *
 * Status codes: 200 removes the lines from the queue; 400 and 413 remove
 * them too, since the body will not get better and retrying forever would
 * jam the queue; 401, 429, 5xx and network errors keep them for the next
 * attempt.
 */

#ifndef GOWITHME_UPLOAD_H
#define GOWITHME_UPLOAD_H

#include <stdint.h>
#include <string.h>

#include "clock.h"
#include "config.h"
#include "console.h"
#include "http.h"
#include "isotime.h"
#include "log.h"
#include "notif.h"
#include "queue.h"
#include "recent.h"
#include "record.h"
#include "reply.h"
#include "session.h"

#define GOWITHME_PATH_HEARTBEAT "/ingest/v1/heartbeat"
#define GOWITHME_PATH_SESSIONS  "/ingest/v1/sessions"
#define GOWITHME_PATH_TROPHIES  "/ingest/v1/trophies"

#define GOWITHME_SESSION_QUEUE  GOWITHME_DATA_DIR "/sessions.jsonl"

/* A session batch. The server's limits (500 rows, 1 MB) are far higher, but
 * its answer names every row it took and has to fit gowithme_batch_reply whole:
 * the notifications and the page's list are read from it. */
#define GOWITHME_BATCH_READ (32 * 1024)
#define GOWITHME_BATCH_ROWS 20

/* Trophies per pass: the first run may find dozens, and the poll loop is
 * single-threaded. The rest go in later passes. */
#define GOWITHME_TROPHIES_PER_PASS 10

static char gowithme_batch_lines[GOWITHME_BATCH_READ];
static char gowithme_batch_body[GOWITHME_BATCH_READ + 64];
static char gowithme_batch_reply[6144];

static int gowithme_code_consumes(int code)
{
	return code == 200 || code == 400 || code == 413;
}

/* Shifts the timestamps in a chunk of the queue by the clock offset. The
 * queue holds raw console time: offline there is no offset, it arrives with
 * the Date header. Timestamps have a fixed width, so the edit is in place,
 * without parsing JSON. */
static void gowithme_batch_fix_times(char *buf, size_t len)
{
	static const char *keys[] = { "\"startedAt\":\"", "\"endedAt\":\"", "\"earnedAt\":\"" };

	if(!gowithme_clock_offset) return;

	for(size_t k = 0; k < sizeof(keys) / sizeof(keys[0]); k++)
	{
		size_t kl = strlen(keys[k]);
		char *p = buf;

		while((p = strstr(p, keys[k])) != NULL && (size_t)(p - buf) + kl + GOWITHME_ISO_LEN - 1 <= len)
		{
			gowithme_iso_shift(p + kl, gowithme_clock_offset);
			p += kl;
		}
	}
}

/* Whose profile the console page shows (reply.h), as of the last answer. */
static gowithme_profile_t gowithme_profile;

/* The newest payload release the server knows of (reply.h); "" until it says. */
static char gowithme_latest[16] = "";

/* What the profile open on the console recorded, as the server last counted
 * it (reply.h); the whole console from a server that does not tell profiles
 * apart. */
static gowithme_recorded_t gowithme_recorded = { -1, -1, -1 };

/* The last heartbeat answer asked for every trophy set again (reply.h). */
static int gowithme_resync_asked = 0;

/* s is the game's session, others the co-op players' (main.c); foreground:
 * the profile open on the console; code_wanted: the console page is on
 * screen to show a code for it. */
static int gowithme_send_heartbeat(const gowithme_config_t *cfg, const gowithme_session_t *s, const gowithme_session_t *others,
                              int n_others, const char *foreground, int code_wanted)
{
	char body[GOWITHME_RECORD_MAX], sent[GOWITHME_ISO_LEN], started[GOWITHME_PLAYERS_MAX][GOWITHME_ISO_LEN], resp[2048];
	gowithme_hb_player_t players[GOWITHME_PLAYERS_MAX];
	int n = 0;

	gowithme_iso_from_unix(sent, gowithme_now());
	for(int i = -1; i < n_others && n < GOWITHME_PLAYERS_MAX; i++)
	{
		const gowithme_session_t *p = i < 0 ? s : &others[i];
		if(!p->active || (i >= 0 && strcmp(p->title_id, s->title_id))) continue;
		gowithme_iso_from_unix(started[n], p->start + gowithme_clock_offset);
		players[n].account = p->account;
		players[n].started_at = started[n];
		n++;
	}

	size_t len = gowithme_build_heartbeat(body, sizeof(body), sent, gowithme_console_name(), gowithme_console_id(),
	                                 gowithme_console_firmware(), foreground, code_wanted, players, s->active ? n : 0, s->title_id,
	                                 s->title[0] ? s->title : s->title_id);

	int code = gowithme_http_request(cfg, GOWITHME_PATH_HEARTBEAT, body, len, cfg->token, resp, sizeof(resp));
	if(code == 200)
	{
		gowithme_profile_t was = gowithme_profile;
		gowithme_reply_profile(resp, &gowithme_profile);
		if(strcmp(was.url, gowithme_profile.url) && gowithme_profile.url[0]) gowithme_log("profile: %s", gowithme_profile.url);
		if(gowithme_profile.unclaimed && !was.unclaimed) gowithme_log("profile \"%s\" is nobody's on the site", foreground);
		if(gowithme_profile.code[0] && strcmp(was.code, gowithme_profile.code)) gowithme_log("profile code for \"%s\" on the page", foreground);
		gowithme_reply_recorded(resp, &gowithme_recorded);
		gowithme_resync_asked = gowithme_reply_resync(resp);
		char latest[sizeof(gowithme_latest)];
		if(gowithme_reply_latest(resp, latest, sizeof(latest)) && strcmp(latest, gowithme_latest))
		{
			gowithme_log("latest release: %s", latest);
			snprintf(gowithme_latest, sizeof(gowithme_latest), "%s", latest);
		}
	}
	return code;
}

/* Returns the HTTP status, GOWITHME_HTTP_ERR_*, or 0 if there was nothing to send. */
static int gowithme_upload_sessions(const gowithme_config_t *cfg)
{
	size_t len = gowithme_queue_read(GOWITHME_SESSION_QUEUE, gowithme_batch_lines, sizeof(gowithme_batch_lines));
	if(!len) return 0;

	/* The first GOWITHME_BATCH_ROWS lines; the rest stay queued. */
	int lines = 0;
	for(size_t i = 0; i < len; i++)
		if(gowithme_batch_lines[i] == '\n' && ++lines == GOWITHME_BATCH_ROWS)
		{
			len = i + 1;
			gowithme_batch_lines[len] = 0;
			break;
		}

	gowithme_batch_fix_times(gowithme_batch_lines, len);

	/* Lines are ready objects; join them into {"sessions":[...]}. */
	char *p = gowithme_batch_body, *end = gowithme_batch_body + sizeof(gowithme_batch_body);
	int count = 0;

	p = gowithme_lit(p, end, "{\"sessions\":[");
	for(char *line = gowithme_batch_lines; *line;)
	{
		char *nl = strchr(line, '\n');
		if(!nl) break;
		*nl = 0;
		if(nl > line)
		{
			if(count++) p = gowithme_lit(p, end, ",");
			p = gowithme_lit(p, end, line);
		}
		line = nl + 1;
	}
	p = gowithme_lit(p, end, "]}");

	if(!count) { gowithme_queue_consume(GOWITHME_SESSION_QUEUE, len); return 0; }

	int code = gowithme_http_request(cfg, GOWITHME_PATH_SESSIONS, gowithme_batch_body, (size_t)(p - gowithme_batch_body),
	                            cfg->token, gowithme_batch_reply, sizeof(gowithme_batch_reply));
	gowithme_log("sessions: %d -> %d", count, code);

	if(gowithme_code_consumes(code)) gowithme_queue_consume(GOWITHME_SESSION_QUEUE, len);

	/* "7 min recorded · 41 min total": what the server accepted and counted. */
	if(code == 200)
	{
		char texts[GOWITHME_REPLY_MAX_EACH][256];
		int n = gowithme_reply_messages(gowithme_batch_reply, gowithme_now(), texts, GOWITHME_REPLY_MAX_EACH);
		for(int i = 0; i < n; i++) gowithme_toast("%s", texts[i]);
		gowithme_recent_answer(gowithme_batch_reply, gowithme_now());
	}
	return code;
}

/* Each trophy queue line is a ready request body. */
static int gowithme_upload_trophies(const gowithme_config_t *cfg)
{
	int code = 0;

	for(int i = 0; i < GOWITHME_TROPHIES_PER_PASS; i++)
	{
		size_t len = gowithme_queue_read(GOWITHME_TROPHY_QUEUE, gowithme_batch_lines, sizeof(gowithme_batch_lines));
		if(!len) break;

		char *nl = strchr(gowithme_batch_lines, '\n');
		size_t line_len = (size_t)(nl - gowithme_batch_lines) + 1;

		gowithme_batch_fix_times(gowithme_batch_lines, line_len);
		code = gowithme_http_post(cfg, GOWITHME_PATH_TROPHIES, gowithme_batch_lines, line_len - 1);
		gowithme_log("trophies: %.*s -> %d", 60, gowithme_batch_lines, code);

		if(!gowithme_code_consumes(code)) break;
		gowithme_queue_consume(GOWITHME_TROPHY_QUEUE, line_len);
	}

	return code;
}

#endif /* GOWITHME_UPLOAD_H */
