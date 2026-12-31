/* Pairing the console with an on-screen code.
 *
 * There is no good way to type a token on a PS5: no keyboard, no SD card,
 * and FTP is too much to ask. So without a token the payload asks the server
 * for a code (POST /ingest/v1/pair), shows it in a notification ("Code
 * 123 456" under "Enter it at gowithme.club/ps5") and every few seconds asks
 * whether it was entered (POST /ingest/v1/pair/poll). The notification names
 * the page because it is all a person sees: someone who only downloaded the
 * file has to learn from it where the code goes. Once the code is entered on the
 * site, the next poll brings the key; the payload writes it to config.cfg
 * and carries on as usual.
 *
 * The tile in Media (tile.h, web.h) shows the code with a QR code and
 * follows a new one by itself, so notifications only send people there:
 * twice, when the first code arrives and two minutes later. A PS5
 * notification fades in a few seconds and its duration cannot be set; with
 * the tile deleted the code itself is the notification, repeated every 10
 * seconds while it is valid. A code lives 10 minutes; when it expires the
 * payload takes a new one.
 *
 * New codes are taken for 20 minutes after the first one: two codes, enough
 * to sign up on the site. Then the payload says once that the console is not
 * linked and shows no more codes until "Show code" on the tile (web.h) or
 * the payload is loaded again. A console nobody
 * links, one in a loader's autoload say, must not repeat a code through every
 * game. Sessions and trophies keep queueing meanwhile.
 *
 * Response parsing is pure, covered by a host test.
 */

#ifndef GOWITHME_PAIR_H
#define GOWITHME_PAIR_H

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "isotime.h"
#include "json.h"
#include "record.h"

#define GOWITHME_PATH_PAIR      "/ingest/v1/pair"
#define GOWITHME_PATH_PAIR_POLL "/ingest/v1/pair/poll"

/* The page that explains the tracker and takes the code. */
#define GOWITHME_PAIR_URL "gowithme.club/ps5"

#define GOWITHME_PAIR_TOAST_EVERY_SEC 10
/* Reminders to open the tile: how many, and how far apart. */
#define GOWITHME_PAIR_NUDGES          2
#define GOWITHME_PAIR_NUDGE_AFTER_SEC 120
#define GOWITHME_PAIR_RETRY_SEC       60
#define GOWITHME_PAIR_WINDOW_SEC      (20 * 60)
/* How long the server keeps a code, when its answer does not say. */
#define GOWITHME_PAIR_CODE_SEC        (10 * 60)

typedef struct
{
	int     active;
	char    code[8];
	char    secret[96];
	int     interval;
	int64_t next_poll;
	int64_t next_toast;
	int64_t next_start;
	/* What the last request for a code came to (http.h), 0 once one arrived. */
	int     failed;
	/* When the code on show runs out: in raw time, and as the server said
	 * it (0 if it did not). */
	int64_t code_end;
	int64_t code_until;
	/* No new codes after this; 0 until the first code arrives. */
	int64_t window_end;
	/* No more pairing in this run. */
	int     done;
	/* Reminders to open the tile sent in this run. */
	int     nudges;
} gowithme_pair_t;

/* Whether to ask for a new code now: 1 yes, 0 not yet, -1 never again in
 * this run. The window starts with the first code, not with the payload: a
 * console that comes online later still gets its full 20 minutes. */
static int gowithme_pair_may_start(const gowithme_pair_t *p, int64_t now)
{
	if(p->done || (p->window_end && now >= p->window_end)) return -1;
	return now >= p->next_start;
}

/* {"code":"123456","secret":"…","expiresAt":"…","interval":5} */
static int gowithme_pair_parse_start(const char *body, gowithme_pair_t *p)
{
	int64_t interval = 0;

	if(!gowithme_json_get_str(body, "code", p->code, sizeof(p->code)) || strlen(p->code) != 6) return 0;
	if(!gowithme_json_get_str(body, "secret", p->secret, sizeof(p->secret)) || !p->secret[0]) return 0;

	p->interval = (gowithme_json_get_i64(body, "interval", &interval) && interval >= 2 && interval <= 60)
		? (int)interval : 5;

	/* The code's own end, on the server's clock. */
	char until[GOWITHME_ISO_LEN + 8];
	p->code_until = 0;
	if(gowithme_json_get_str(body, "expiresAt", until, sizeof(until)) && strlen(until) >= 19)
	{
		until[19] = 'Z';
		until[20] = 0;
		if(!gowithme_iso_to_unix(until, &p->code_until)) p->code_until = 0;
	}
	return 1;
}

/* Poll response: 1 paired, 0 still waiting, -1 unexpected.
 *
 * The device key is the secret received with the code: the server stores its
 * hash when the code is entered and issues no tokens. An early server version
 * still sent a separate token; if one is present it is used, otherwise the
 * secret. */
static int gowithme_pair_parse_poll(const char *body, const char *secret, char *token, size_t size)
{
	char status[16];

	if(!gowithme_json_get_str(body, "status", status, sizeof(status))) return -1;
	if(!strcmp(status, "pending")) return 0;
	if(strcmp(status, "paired")) return -1;

	if(!gowithme_json_get_str(body, "token", token, size) || !token[0])
		snprintf(token, size, "%s", secret);
	return token[0] ? 1 : -1;
}

static size_t gowithme_pair_start_body(char *out, size_t size, const char *profile, const char *device,
                                  const char *console_id)
{
	char *p = out, *end = out + size;

	p = gowithme_lit(p, end, "{");
	p = gowithme_json_kv(p, end, "platform", GOWITHME_PLATFORM);
	if(device && device[0])
	{
		p = gowithme_lit(p, end, ",");
		p = gowithme_json_kv(p, end, "device", device);
	}
	if(console_id && console_id[0])
	{
		p = gowithme_lit(p, end, ",");
		p = gowithme_json_kv(p, end, "consoleId", console_id);
	}
	if(profile && profile[0])
	{
		p = gowithme_lit(p, end, ",");
		p = gowithme_json_kv(p, end, "profile", profile);
	}
	p = gowithme_lit(p, end, "}");
	return (size_t)(p - out);
}

#ifndef GOWITHME_HOST_TEST

#include "clock.h"
#include "config.h"
#include "console.h"
#include "http.h"
#include "log.h"
#include "version.h"

static void gowithme_pair_toast(const gowithme_pair_t *p)
{
	gowithme_alert(GOWITHME_TR(PAIR_CODE),
	          p->code, p->code + 3);
}

/* One pairing step, called every second while there is no token. tile says
 * whether the tile is on the home screen to send people to. Returns 1 once
 * the key is received and written to the config. */
static int gowithme_pair_tick(gowithme_pair_t *p, const gowithme_config_t *cfg, const char *profile, int tile)
{
	char body[512], resp[1024];
	int64_t now = gowithme_now_raw();

	if(p->done) return 0;

	if(!p->active)
	{
		int may = gowithme_pair_may_start(p, now);
		if(may < 0)
		{
			gowithme_log("pairing: no code entered in %d min, stopping until the next start", GOWITHME_PAIR_WINDOW_SEC / 60);
			p->done = 1;
			if(tile) gowithme_alert("%s", GOWITHME_TR(NOT_LINKED_TILE));
			else gowithme_alert("%s", GOWITHME_TR(NOT_LINKED_LOAD));
			return 0;
		}
		if(!may) return 0;

		size_t len = gowithme_pair_start_body(body, sizeof(body), profile, gowithme_console_name(), gowithme_console_id());
		int code = gowithme_http_request(cfg, GOWITHME_PATH_PAIR, body, len, NULL, resp, sizeof(resp));

		if(code != 200 || !gowithme_pair_parse_start(resp, p))
		{
			gowithme_log("pairing: no code from the server (%d), retry in %d s", code, GOWITHME_PAIR_RETRY_SEC);
			/* From the end of the request, which can outlast the pause: the page
			 * says there is no connection only while the pause lasts. */
			p->next_start = gowithme_now_raw() + GOWITHME_PAIR_RETRY_SEC;
			p->failed = code;
			return 0;
		}

		gowithme_log("pairing: code %s", p->code);
		if(!p->window_end) p->window_end = now + GOWITHME_PAIR_WINDOW_SEC;
		p->active = 1;
		p->failed = 0;
		/* The answer has just set the clock offset (http.h). */
		int64_t left = p->code_until ? p->code_until - gowithme_now() : GOWITHME_PAIR_CODE_SEC;
		p->code_end = now + (left > 0 && left <= 3600 ? left : GOWITHME_PAIR_CODE_SEC);
		p->next_poll = now + p->interval;
		p->next_toast = now;
	}

	if(now >= p->next_toast)
	{
		if(!tile)
		{
			gowithme_pair_toast(p);
			p->next_toast = now + GOWITHME_PAIR_TOAST_EVERY_SEC;
		}
		else if(p->nudges < GOWITHME_PAIR_NUDGES)
		{
			gowithme_alert("%s", GOWITHME_TR(LINK_PS5));
			p->nudges++;
			p->next_toast = now + GOWITHME_PAIR_NUDGE_AFTER_SEC;
		}
	}

	if(now < p->next_poll) return 0;
	p->next_poll = now + p->interval;

	int n = snprintf(body, sizeof(body), "{\"secret\":\"%s\"}", p->secret);
	int code = gowithme_http_request(cfg, GOWITHME_PATH_PAIR_POLL, body, (size_t)n, NULL, resp, sizeof(resp));

	/* The code expired or the server forgot it: start over with a new one. */
	if(code == 404 || code == 410)
	{
		gowithme_log("pairing: code %s no longer valid (%d), taking a new one", p->code, code);
		p->active = 0;
		p->next_start = now;
		return 0;
	}

	if(code != 200)
	{
		/* Network or server trouble: the code is still valid, ask again later. */
		p->next_poll = gowithme_now_raw() + 30;
		return 0;
	}

	char token[GOWITHME_TOKEN_MAX];
	int state = gowithme_pair_parse_poll(resp, p->secret, token, sizeof(token));
	if(state <= 0) return 0;

	if(gowithme_config_save(GOWITHME_CONFIG_FILE, "token", token) != 0)
	{
		gowithme_log("pairing: done, but the key could not be written to " GOWITHME_CONFIG_FILE);
		return 0;
	}

	gowithme_log("pairing: done, key saved");
	p->active = 0;
	return 1;
}

#endif /* GOWITHME_HOST_TEST */

#endif /* GOWITHME_PAIR_H */
