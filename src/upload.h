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

#ifndef GWM_UPLOAD_H
#define GWM_UPLOAD_H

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

#define GWM_PATH_HEARTBEAT "/ingest/v1/heartbeat"
#define GWM_PATH_SESSIONS  "/ingest/v1/sessions"
#define GWM_PATH_TROPHIES  "/ingest/v1/trophies"

#define GWM_SESSION_QUEUE  GWM_DATA_DIR "/sessions.jsonl"

/* A session batch. The server's limits (500 rows, 1 MB) are far higher, but
 * its answer names every row it took and has to fit gwm_batch_reply whole:
 * the notifications and the page's list are read from it. */
#define GWM_BATCH_READ (32 * 1024)
#define GWM_BATCH_ROWS 20

/* Trophies per pass: the first run may find dozens, and the poll loop is
 * single-threaded. The rest go in later passes. */
#define GWM_TROPHIES_PER_PASS 10

static char gwm_batch_lines[GWM_BATCH_READ];
static char gwm_batch_body[GWM_BATCH_READ + 64];
static char gwm_batch_reply[6144];

static int gwm_code_consumes(int code)
{
	return code == 200 || code == 400 || code == 413;
}

/* Shifts the timestamps in a chunk of the queue by the clock offset. The
 * queue holds raw console time: offline there is no offset, it arrives with
 * the Date header. Timestamps have a fixed width, so the edit is in place,
 * without parsing JSON. */
static void gwm_batch_fix_times(char *buf, size_t len)
{
	static const char *keys[] = { "\"startedAt\":\"", "\"endedAt\":\"", "\"earnedAt\":\"" };

	if(!gwm_clock_offset) return;

	for(size_t k = 0; k < sizeof(keys) / sizeof(keys[0]); k++)
	{
		size_t kl = strlen(keys[k]);
		char *p = buf;

		while((p = strstr(p, keys[k])) != NULL && (size_t)(p - buf) + kl + GWM_ISO_LEN - 1 <= len)
		{
			gwm_iso_shift(p + kl, gwm_clock_offset);
			p += kl;
		}
	}
}

/* Whose profile the console page shows (reply.h), as of the last answer. */
static gwm_profile_t gwm_profile;

/* The newest payload release the server knows of (reply.h); "" until it says. */
static char gwm_latest[16] = "";

/* What the profile open on the console recorded, as the server last counted
 * it (reply.h); the whole console from a server that does not tell profiles
 * apart. */
static gwm_recorded_t gwm_recorded = { -1, -1, -1 };

/* s is the game's session, others the co-op players' (main.c); foreground:
 * the profile open on the console; code_wanted: the console page is on
 * screen to show a code for it. */
static int gwm_send_heartbeat(const gwm_config_t *cfg, const gwm_session_t *s, const gwm_session_t *others,
                              int n_others, const char *foreground, int code_wanted)
{
	char body[GWM_RECORD_MAX], sent[GWM_ISO_LEN], started[GWM_PLAYERS_MAX][GWM_ISO_LEN], resp[2048];
	gwm_hb_player_t players[GWM_PLAYERS_MAX];
	int n = 0;

	gwm_iso_from_unix(sent, gwm_now());
	for(int i = -1; i < n_others && n < GWM_PLAYERS_MAX; i++)
	{
		const gwm_session_t *p = i < 0 ? s : &others[i];
		if(!p->active || (i >= 0 && strcmp(p->title_id, s->title_id))) continue;
		gwm_iso_from_unix(started[n], p->start + gwm_clock_offset);
		players[n].account = p->account;
		players[n].started_at = started[n];
		n++;
	}

	size_t len = gwm_build_heartbeat(body, sizeof(body), sent, gwm_console_name(), gwm_console_id(),
	                                 gwm_console_firmware(), foreground, code_wanted, players, s->active ? n : 0, s->title_id,
	                                 s->title[0] ? s->title : s->title_id);

	int code = gwm_http_request(cfg, GWM_PATH_HEARTBEAT, body, len, cfg->token, resp, sizeof(resp));
	if(code == 200)
	{
		gwm_profile_t was = gwm_profile;
		gwm_reply_profile(resp, &gwm_profile);
		if(strcmp(was.url, gwm_profile.url) && gwm_profile.url[0]) gwm_log("profile: %s", gwm_profile.url);
		if(gwm_profile.unclaimed && !was.unclaimed) gwm_log("profile \"%s\" is nobody's on the site", foreground);
		if(gwm_profile.code[0] && strcmp(was.code, gwm_profile.code)) gwm_log("profile code for \"%s\" on the page", foreground);
		gwm_reply_recorded(resp, &gwm_recorded);
		char latest[sizeof(gwm_latest)];
		if(gwm_reply_latest(resp, latest, sizeof(latest)) && strcmp(latest, gwm_latest))
		{
			gwm_log("latest release: %s", latest);
			snprintf(gwm_latest, sizeof(gwm_latest), "%s", latest);
		}
	}
	return code;
}

/* Returns the HTTP status, GWM_HTTP_ERR_*, or 0 if there was nothing to send. */
static int gwm_upload_sessions(const gwm_config_t *cfg)
{
	size_t len = gwm_queue_read(GWM_SESSION_QUEUE, gwm_batch_lines, sizeof(gwm_batch_lines));
	if(!len) return 0;

	/* The first GWM_BATCH_ROWS lines; the rest stay queued. */
	int lines = 0;
	for(size_t i = 0; i < len; i++)
		if(gwm_batch_lines[i] == '\n' && ++lines == GWM_BATCH_ROWS)
		{
			len = i + 1;
			gwm_batch_lines[len] = 0;
			break;
		}

	gwm_batch_fix_times(gwm_batch_lines, len);

	/* Lines are ready objects; join them into {"sessions":[...]}. */
	char *p = gwm_batch_body, *end = gwm_batch_body + sizeof(gwm_batch_body);
	int count = 0;

	p = gwm_lit(p, end, "{\"sessions\":[");
	for(char *line = gwm_batch_lines; *line;)
	{
		char *nl = strchr(line, '\n');
		if(!nl) break;
		*nl = 0;
		if(nl > line)
		{
			if(count++) p = gwm_lit(p, end, ",");
			p = gwm_lit(p, end, line);
		}
		line = nl + 1;
	}
	p = gwm_lit(p, end, "]}");

	if(!count) { gwm_queue_consume(GWM_SESSION_QUEUE, len); return 0; }

	int code = gwm_http_request(cfg, GWM_PATH_SESSIONS, gwm_batch_body, (size_t)(p - gwm_batch_body),
	                            cfg->token, gwm_batch_reply, sizeof(gwm_batch_reply));
	gwm_log("sessions: %d -> %d", count, code);

	if(gwm_code_consumes(code)) gwm_queue_consume(GWM_SESSION_QUEUE, len);

	/* "7 min recorded · 41 min total": what the server accepted and counted. */
	if(code == 200)
	{
		char texts[GWM_REPLY_MAX_EACH][256];
		int n = gwm_reply_messages(gwm_batch_reply, gwm_now(), texts, GWM_REPLY_MAX_EACH);
		for(int i = 0; i < n; i++) gwm_toast("%s", texts[i]);
		gwm_recent_answer(gwm_batch_reply, gwm_now());
	}
	return code;
}

/* Each trophy queue line is a ready request body. */
static int gwm_upload_trophies(const gwm_config_t *cfg)
{
	int code = 0;

	for(int i = 0; i < GWM_TROPHIES_PER_PASS; i++)
	{
		size_t len = gwm_queue_read(GWM_TROPHY_QUEUE, gwm_batch_lines, sizeof(gwm_batch_lines));
		if(!len) break;

		char *nl = strchr(gwm_batch_lines, '\n');
		size_t line_len = (size_t)(nl - gwm_batch_lines) + 1;

		gwm_batch_fix_times(gwm_batch_lines, line_len);
		code = gwm_http_post(cfg, GWM_PATH_TROPHIES, gwm_batch_lines, line_len - 1);
		gwm_log("trophies: %.*s -> %d", 60, gwm_batch_lines, code);

		if(!gwm_code_consumes(code)) break;
		gwm_queue_consume(GWM_TROPHY_QUEUE, line_len);
	}

	return code;
}

#endif /* GWM_UPLOAD_H */
