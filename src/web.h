/* The page the tile opens: http://127.0.0.1:GOWITHME_WEB_PORT/ (tile.h).
 *
 * For someone who has only the television in front of them: not linked yet,
 * it shows the code and a QR code for gowithme.club/ps5?code=..., so a phone
 * camera does the typing; linked, it says when the console last reported and
 * shows the profile of whoever is signed in on the console as a link and a QR
 * code (profileUrl, which the server names in the heartbeat answer). When
 * that profile is nobody's on the site yet, someone other than the owner is
 * at the console: the page asks them to claim it with a code ("claim"), in the
 * same way and at the same address as linking the console.
 *
 *   GET  /                 assets/page.html, which draws everything from /state
 *   GET  /icon.png         the tile icon, for the page header
 *   GET  /state            the current state as JSON, with "latest" when a
 *                          newer payload is out (the header says so),
 *                          "history" while the play history is being read and
 *                          "error", a code for support, when the server is out
 *                          of reach or the main loop hangs before the first code
 *   GET  /help             the Help screen's QR codes
 *   POST /pair             a new pairing window once the old one ran out (pair.h)
 *   POST /report           the Help screen's "Send a report" (report.h); /state
 *                          then says how it goes
 *   POST /welcome          the welcome screen was read; it is not shown again
 *   POST /popups?on=1|0    the settings' switch for routine notifications (log.h)
 *   POST /autoload?on=1|0  the settings' switch for starting with the console
 *                          (autoload.h)
 *
 * Until the console is linked, the page opens on a welcome screen that says
 * what the service does, once: its button sends /welcome, and the main loop
 * keeps the answer in GOWITHME_WELCOME_FILE across runs.
 *
 * The server listens on 127.0.0.1 only: the page is for the console's own
 * browser and nothing is exposed to the network. /state carries the pairing
 * code, and a page elsewhere could reach 127.0.0.1 by a domain that resolves
 * there (DNS rebinding), so a request is served only when its Host is
 * 127.0.0.1 or localhost.
 *
 * It runs in its own thread with one connection at a time. The main loop
 * publishes a copy of what the page shows (gowithme_web_publish) and reads the
 * page's requests (gowithme_web_pair_wanted, gowithme_web_welcome_read,
 * gowithme_web_popups_wanted, gowithme_web_autoload_wanted, gowithme_web_report_wanted) and whether it is open (gowithme_web_opened,
 * gowithme_web_open: the page asks for /state every 3 s); the thread copies that
 * view under a lock and builds the JSON from the copy, so the loop stays the
 * single owner of everything else, the config included. A switch the loop
 * has not written yet already shows in the view, so the page never sees it
 * flip back.
 *
 * Request parsing, the Host check, the language and the state JSON are pure,
 * covered by a host test.
 */

#ifndef GOWITHME_WEB_H
#define GOWITHME_WEB_H

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>

#include "config.h"
#include "json.h"
#include "qrcodegen.h"
#include "record.h"
#include "version.h"

#define GOWITHME_WEB_STATE_MAX 8192
#define GOWITHME_WEB_REQ_MAX 2048
/* Up to version 10 at medium correction: 213 bytes, a profile address with
 * room to spare. */
#define GOWITHME_WEB_QR_MAX_VERSION 10
#define GOWITHME_WEB_RECENT_MAX 3

/* Where to write to us, as the Help screen's QR codes: the site's support
 * contacts and this repository. */
#define GOWITHME_WEB_TELEGRAM "https://t.me/gowithme_club_support"
#define GOWITHME_WEB_DISCORD  "https://discord.gg/Zyn8TFWPEv"
#define GOWITHME_WEB_GITHUB   "https://github.com/gowithme-club/ps5-playtime-tracker"

/* What the QR code opens: the pairing page with the code filled in. The site
 * fills it in but never sends it by itself. */
#define GOWITHME_WEB_QR_PREFIX "https://gowithme.club/ps5?code="

/* Present once the welcome screen was read. */
#define GOWITHME_WELCOME_FILE GOWITHME_DATA_DIR "/welcome.txt"

/* Method, path, query and Host from a request head. Returns 1 once the head
 * is complete (an empty line), 0 if more is needed or it is malformed. */
static int gowithme_web_parse(const char *req, size_t len, char *method, size_t msize,
                         char *path, size_t psize, char *query, size_t qsize,
                         char *host, size_t hsize)
{
	method[0] = path[0] = query[0] = host[0] = 0;

	const char *head_end = NULL;
	for(size_t i = 0; i + 3 < len; i++)
		if(!memcmp(req + i, "\r\n\r\n", 4)) { head_end = req + i; break; }
	if(!head_end) return 0;

	const char *sp1 = memchr(req, ' ', (size_t)(head_end - req));
	if(!sp1) return 0;
	const char *sp2 = memchr(sp1 + 1, ' ', (size_t)(head_end - sp1 - 1));
	if(!sp2) return 0;

	snprintf(method, msize, "%.*s", (int)(sp1 - req), req);
	snprintf(path, psize, "%.*s", (int)(sp2 - sp1 - 1), sp1 + 1);

	/* The query part does not choose the route. */
	char *q = strchr(path, '?');
	if(q)
	{
		snprintf(query, qsize, "%s", q + 1);
		*q = 0;
	}

	for(const char *line = strstr(req, "\r\n"); line && line < head_end; line = strstr(line + 2, "\r\n"))
	{
		const char *name = line + 2;
		if(!strncasecmp(name, "Host:", 5))
		{
			const char *v = name + 5;
			while(*v == ' ' || *v == '\t') v++;
			const char *e = strstr(v, "\r\n");
			if(e) snprintf(host, hsize, "%.*s", (int)(e - v), v);
			break;
		}
	}
	return method[0] && path[0] == '/';
}

/* The console's own browser asks for 127.0.0.1 or localhost, with or without
 * the port; anything else is a name someone else chose. */
static int gowithme_web_host_ok(const char *host)
{
	static const char *names[] = { "127.0.0.1", "localhost" };

	for(size_t i = 0; i < sizeof(names) / sizeof(names[0]); i++)
	{
		size_t n = strlen(names[i]);
		if(!strncasecmp(host, names[i], n) && (host[n] == 0 || host[n] == ':')) return 1;
	}
	return 0;
}

/* on=1 or on=0 in the query: 1 or 0, -1 for anything else. */
static int gowithme_web_on(const char *query)
{
	for(const char *p = query; p && *p; p = strchr(p, '&') ? strchr(p, '&') + 1 : NULL)
		if(!strncmp(p, "on=", 3) && (p[3] == '0' || p[3] == '1') && (p[4] == 0 || p[4] == '&')) return p[3] - '0';
	return -1;
}

#define GOWITHME_WEB_ERROR_MAX 16
/* How long the page waits for the first code before it says where the loop
 * is: longer than a slow start and a request that times out. */
#define GOWITHME_WEB_STUCK_SEC 120

typedef struct
{
	char    state[16];      /* linked, claim, code, connecting, offline, stopped */
	/* For support, "" if nothing is wrong: what the request came to (offline,
	 * http.h) or the step the loop hangs in (connecting, crash.h). */
	char    error[GOWITHME_WEB_ERROR_MAX];
	char    code[8];        /* the pairing code, or for claim the profile code */
	int64_t code_left;      /* seconds until the pairing code changes, -1 unknown */
	char    profile[64];    /* claim: the profile signed in on the console */
	int64_t sync_ago;       /* seconds since the last answer, -1 never */
	long    queued;         /* bytes waiting to be sent */
	char    profile_url[256];
	/* What the console recorded (reply.h); -1 until the server says. */
	int64_t rec_seconds, rec_games, rec_trophies;
	/* The last sessions the site received, newest first (recent.h). */
	struct
	{
		char    name[GOWITHME_TITLE_LEN];
		int64_t seconds, ago;
	} recent[GOWITHME_WEB_RECENT_MAX];
	int     recent_count;
	int     history;        /* percent of the play history read so far, -1 when all of it is */
	int     welcome;        /* open on the welcome screen */
	char    latest[16];     /* a newer payload release, "" if none */
	int     popups;         /* routine notifications on (config.h) */
	/* Whether Payload Manager's autoload is there to switch, and whether
	 * the tracker is on its list (autoload.h). */
	int     autoload_known, autoload;
	/* The report asked for on the Help screen (report.h): "" none,
	 * "sending", "sent" with the code to quote, "failed" with the error. */
	char    report[8];
	char    report_code[12];
	char    report_error[GOWITHME_WEB_ERROR_MAX];
} gowithme_web_view_t;

/* The loop publishes nothing while it hangs, so the page's thread says it:
 * waited is how long the view has been "connecting", step where the loop is. */
static void gowithme_web_stuck(gowithme_web_view_t *v, int64_t waited, const char *step)
{
	if(!strcmp(v->state, "connecting") && waited >= GOWITHME_WEB_STUCK_SEC)
		snprintf(v->error, sizeof(v->error), "%s", step);
}

/* The QR code for text as rows of 0 and 1, the way the page draws it. */
static char *gowithme_web_qr(char *p, const char *end, const char *text)
{
	uint8_t qr[qrcodegen_BUFFER_LEN_FOR_VERSION(GOWITHME_WEB_QR_MAX_VERSION)];
	uint8_t tmp[qrcodegen_BUFFER_LEN_FOR_VERSION(GOWITHME_WEB_QR_MAX_VERSION)];

	if(!qrcodegen_encodeText(text, tmp, qr, qrcodegen_Ecc_MEDIUM, 1, GOWITHME_WEB_QR_MAX_VERSION, qrcodegen_Mask_AUTO, 1))
		return gowithme_lit(p, end, "[]");

	int size = qrcodegen_getSize(qr);
	p = gowithme_lit(p, end, "[");
	for(int y = 0; y < size; y++)
	{
		p = gowithme_lit(p, end, y ? ",\"" : "\"");
		for(int x = 0; x < size && p < end - 1; x++) *p++ = qrcodegen_getModule(qr, x, y) ? '1' : '0';
		*p = 0;
		p = gowithme_lit(p, end, "\"");
	}
	return gowithme_lit(p, end, "]");
}

static size_t gowithme_web_state_json(char *out, size_t size, const gowithme_web_view_t *v)
{
	char *p = out, *end = out + size, text[320];

	p = gowithme_lit(p, end, "{");
	p = gowithme_json_kv(p, end, "version", GOWITHME_VERSION);
	p = gowithme_lit(p, end, ",");
	p = gowithme_json_kv(p, end, "state", v->state);
	if(v->error[0])
	{
		p = gowithme_lit(p, end, ",");
		p = gowithme_json_kv(p, end, "error", v->error);
	}
	if(v->profile[0])
	{
		p = gowithme_lit(p, end, ",");
		p = gowithme_json_kv(p, end, "profile", v->profile);
	}
	if(v->code[0])
	{
		snprintf(text, sizeof(text), GOWITHME_WEB_QR_PREFIX "%s", v->code);
		p = gowithme_lit(p, end, ",");
		p = gowithme_json_kv(p, end, "code", v->code);
		p = gowithme_lit(p, end, ",\"qr\":");
		p = gowithme_web_qr(p, end, text);
		if(v->code_left >= 0)
		{
			p = gowithme_lit(p, end, ",\"codeLeft\":");
			p = gowithme_i64(p, end, v->code_left);
		}
	}
	p = gowithme_lit(p, end, ",\"syncAgo\":");
	p = gowithme_i64(p, end, v->sync_ago);
	p = gowithme_lit(p, end, ",\"queued\":");
	p = gowithme_i64(p, end, v->queued);
	if(v->profile_url[0])
	{
		p = gowithme_lit(p, end, ",");
		p = gowithme_json_kv(p, end, "profileUrl", v->profile_url);
		p = gowithme_lit(p, end, ",\"profileQr\":");
		p = gowithme_web_qr(p, end, v->profile_url);
	}
	if(v->rec_seconds >= 0)
	{
		p = gowithme_lit(p, end, ",\"recorded\":{\"seconds\":");
		p = gowithme_i64(p, end, v->rec_seconds);
		p = gowithme_lit(p, end, ",\"games\":");
		p = gowithme_i64(p, end, v->rec_games);
		p = gowithme_lit(p, end, ",\"trophies\":");
		p = gowithme_i64(p, end, v->rec_trophies);
		p = gowithme_lit(p, end, "}");
	}
	if(v->recent_count > 0)
	{
		p = gowithme_lit(p, end, ",\"recent\":[");
		for(int i = 0; i < v->recent_count && i < GOWITHME_WEB_RECENT_MAX; i++)
		{
			p = gowithme_lit(p, end, i ? ",{" : "{");
			p = gowithme_json_kv(p, end, "name", v->recent[i].name);
			p = gowithme_lit(p, end, ",\"seconds\":");
			p = gowithme_i64(p, end, v->recent[i].seconds);
			p = gowithme_lit(p, end, ",\"ago\":");
			p = gowithme_i64(p, end, v->recent[i].ago);
			p = gowithme_lit(p, end, "}");
		}
		p = gowithme_lit(p, end, "]");
	}
	if(v->history >= 0)
	{
		p = gowithme_lit(p, end, ",\"history\":");
		p = gowithme_i64(p, end, v->history);
	}
	if(v->welcome) p = gowithme_lit(p, end, ",\"welcome\":true");
	if(v->latest[0])
	{
		p = gowithme_lit(p, end, ",");
		p = gowithme_json_kv(p, end, "latest", v->latest);
	}
	p = gowithme_lit(p, end, v->popups ? ",\"popups\":true" : ",\"popups\":false");
	if(v->autoload_known) p = gowithme_lit(p, end, v->autoload ? ",\"autoload\":true" : ",\"autoload\":false");
	if(v->report[0])
	{
		p = gowithme_lit(p, end, ",\"report\":{");
		p = gowithme_json_kv(p, end, "state", v->report);
		if(v->report_code[0])
		{
			p = gowithme_lit(p, end, ",");
			p = gowithme_json_kv(p, end, "code", v->report_code);
		}
		if(v->report_error[0])
		{
			p = gowithme_lit(p, end, ",");
			p = gowithme_json_kv(p, end, "error", v->report_error);
		}
		p = gowithme_lit(p, end, "}");
	}
	p = gowithme_lit(p, end, "}");
	return (size_t)(p - out) < size - 1 ? (size_t)(p - out) : 0;
}

/* The Help screen's QR codes: they never change, so the page asks once. */
static size_t gowithme_web_help_json(char *out, size_t size)
{
	char *p = out, *end = out + size;

	p = gowithme_lit(p, end, "{\"telegram\":");
	p = gowithme_web_qr(p, end, GOWITHME_WEB_TELEGRAM);
	p = gowithme_lit(p, end, ",\"discord\":");
	p = gowithme_web_qr(p, end, GOWITHME_WEB_DISCORD);
	p = gowithme_lit(p, end, ",\"github\":");
	p = gowithme_web_qr(p, end, GOWITHME_WEB_GITHUB);
	p = gowithme_lit(p, end, "}");
	return (size_t)(p - out) < size - 1 ? (size_t)(p - out) : 0;
}

#ifndef GOWITHME_HOST_TEST

#include <netinet/in.h>
#include <pthread.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include "asset.h"
#include "clock.h"
#include "crash.h"
#include "log.h"

static pthread_mutex_t gowithme_web_lock = PTHREAD_MUTEX_INITIALIZER;
static gowithme_web_view_t gowithme_web_view = { .state = "connecting", .code_left = -1, .sync_ago = -1, .rec_seconds = -1,
                                       .rec_games = -1, .rec_trophies = -1, .history = -1, .popups = 1 };
/* Raw time the view became "connecting". */
static int64_t gowithme_web_connecting_at = 0;
static int gowithme_web_pair_flag = 0;
static int gowithme_web_welcome_flag = 0;
/* The switch's last press, 1 or 0, until the loop takes it; -1 none. */
static int gowithme_web_popups_req = -1;
static int gowithme_web_autoload_req = -1;
static int gowithme_web_opened_flag = 0;
/* The report: asked for, and how it went. The loop's view does not carry
 * it, so a refresh never wipes it. */
static int gowithme_web_report_flag = 0;
static char gowithme_web_report_state[8] = "";
static char gowithme_web_report_code[12] = "";
static char gowithme_web_report_error[GOWITHME_WEB_ERROR_MAX] = "";
/* Raw time of the page's last /state request. */
static int64_t gowithme_web_seen_at = 0;

/* 1 once each time the page is opened. */
static int gowithme_web_opened(void)
{
	return __atomic_exchange_n(&gowithme_web_opened_flag, 0, __ATOMIC_ACQ_REL);
}

/* The page is on screen: it asked for /state within the last few seconds. */
static int gowithme_web_open(void)
{
	return gowithme_now_raw() - __atomic_load_n(&gowithme_web_seen_at, __ATOMIC_ACQUIRE) < 10;
}

static void gowithme_web_publish(const gowithme_web_view_t *v)
{
	pthread_mutex_lock(&gowithme_web_lock);
	if(!gowithme_web_connecting_at || strcmp(gowithme_web_view.state, v->state)) gowithme_web_connecting_at = gowithme_now_raw();
	gowithme_web_view = *v;
	int want = __atomic_load_n(&gowithme_web_popups_req, __ATOMIC_ACQUIRE);
	if(want >= 0) gowithme_web_view.popups = want;
	want = __atomic_load_n(&gowithme_web_autoload_req, __ATOMIC_ACQUIRE);
	if(want >= 0) gowithme_web_view.autoload = want;
	pthread_mutex_unlock(&gowithme_web_lock);
}

/* 1 once per press of the page's button. */
static int gowithme_web_pair_wanted(void)
{
	return __atomic_exchange_n(&gowithme_web_pair_flag, 0, __ATOMIC_ACQ_REL);
}

/* The switch's new position, 1 or 0, once per press; -1 if not pressed. */
static int gowithme_web_popups_wanted(void)
{
	return __atomic_exchange_n(&gowithme_web_popups_req, -1, __ATOMIC_ACQ_REL);
}

/* The same for the autoload switch. */
static int gowithme_web_autoload_wanted(void)
{
	return __atomic_exchange_n(&gowithme_web_autoload_req, -1, __ATOMIC_ACQ_REL);
}

/* 1 once per press of "Send a report". */
static int gowithme_web_report_wanted(void)
{
	return __atomic_exchange_n(&gowithme_web_report_flag, 0, __ATOMIC_ACQ_REL);
}

/* How the report went: its code, or the error if it was not taken. */
static void gowithme_web_report_done(const char *code, const char *error)
{
	pthread_mutex_lock(&gowithme_web_lock);
	snprintf(gowithme_web_report_state, sizeof(gowithme_web_report_state), "%s", error[0] ? "failed" : "sent");
	snprintf(gowithme_web_report_code, sizeof(gowithme_web_report_code), "%s", error[0] ? "" : code);
	snprintf(gowithme_web_report_error, sizeof(gowithme_web_report_error), "%s", error);
	pthread_mutex_unlock(&gowithme_web_lock);
}

/* 1 once the welcome screen's button was pressed. */
static int gowithme_web_welcome_read(void)
{
	return __atomic_exchange_n(&gowithme_web_welcome_flag, 0, __ATOMIC_ACQ_REL);
}

static void gowithme_web_send(int s, const char *status, const char *type, const void *body, size_t len)
{
	char head[256];
	int n = snprintf(head, sizeof(head),
		"HTTP/1.1 %s\r\nContent-Type: %s\r\nContent-Length: %zu\r\n"
		"Cache-Control: no-store\r\nConnection: close\r\n\r\n", status, type, len);

	if(send(s, head, (size_t)n, 0) != n) return;
	const char *b = body;
	while(len)
	{
		ssize_t w = send(s, b, len, 0);
		if(w <= 0) return;
		b += w;
		len -= (size_t)w;
	}
}

static void gowithme_web_serve(int s)
{
	char req[GOWITHME_WEB_REQ_MAX], method[8], path[64], query[64], host[64];
	size_t got = 0;

	while(got < sizeof(req) - 1)
	{
		ssize_t r = recv(s, req + got, sizeof(req) - 1 - got, 0);
		if(r <= 0) return;
		got += (size_t)r;
		req[got] = 0;
		if(gowithme_web_parse(req, got, method, sizeof(method), path, sizeof(path), query, sizeof(query), host, sizeof(host))) break;
	}
	if(!path[0]) return;

	if(!gowithme_web_host_ok(host))
	{
		gowithme_log("page: refused a request for host \"%s\"", host);
		gowithme_web_send(s, "403 Forbidden", "text/plain", "", 0);
		return;
	}

	if(!strcmp(method, "GET") && !strcmp(path, "/"))
	{
		gowithme_web_send(s, "200 OK", "text/html; charset=utf-8", gowithme_page_html, (size_t)(gowithme_page_html_end - gowithme_page_html));
	}
	else if(!strcmp(method, "GET") && !strcmp(path, "/icon.png"))
	{
		gowithme_web_send(s, "200 OK", "image/png", gowithme_icon_png, (size_t)(gowithme_icon_png_end - gowithme_icon_png));
	}
	else if(!strcmp(method, "GET") && !strcmp(path, "/state"))
	{
		static char json[GOWITHME_WEB_STATE_MAX];
		gowithme_web_view_t v;

		/* The page's first request names its language and window size. */
		if(strstr(query, "first=1"))
		{
			gowithme_log("page: shown (%s)", query);
			__atomic_store_n(&gowithme_web_opened_flag, 1, __ATOMIC_RELEASE);
		}
		__atomic_store_n(&gowithme_web_seen_at, gowithme_now_raw(), __ATOMIC_RELEASE);

		pthread_mutex_lock(&gowithme_web_lock);
		v = gowithme_web_view;
		/* A page opened anew starts without the last report's outcome. */
		if(strstr(query, "first=1") && strcmp(gowithme_web_report_state, "sending"))
			gowithme_web_report_state[0] = gowithme_web_report_code[0] = gowithme_web_report_error[0] = 0;
		snprintf(v.report, sizeof(v.report), "%s", gowithme_web_report_state);
		snprintf(v.report_code, sizeof(v.report_code), "%s", gowithme_web_report_code);
		snprintf(v.report_error, sizeof(v.report_error), "%s", gowithme_web_report_error);
		int64_t waited = gowithme_web_connecting_at ? gowithme_now_raw() - gowithme_web_connecting_at : 0;
		pthread_mutex_unlock(&gowithme_web_lock);
		gowithme_web_stuck(&v, waited, gowithme_step_names[gowithme_step]);

		size_t n = gowithme_web_state_json(json, sizeof(json), &v);
		if(n) gowithme_web_send(s, "200 OK", "application/json", json, n);
		else  gowithme_web_send(s, "500 Internal Server Error", "text/plain", "", 0);
	}
	else if(!strcmp(method, "GET") && !strcmp(path, "/help"))
	{
		static char json[GOWITHME_WEB_STATE_MAX];
		size_t n = gowithme_web_help_json(json, sizeof(json));

		if(n) gowithme_web_send(s, "200 OK", "application/json", json, n);
		else  gowithme_web_send(s, "500 Internal Server Error", "text/plain", "", 0);
	}
	else if(!strcmp(method, "POST") && !strcmp(path, "/pair"))
	{
		__atomic_store_n(&gowithme_web_pair_flag, 1, __ATOMIC_RELEASE);
		gowithme_web_send(s, "202 Accepted", "application/json", "{}", 2);
	}
	else if(!strcmp(method, "POST") && !strcmp(path, "/report"))
	{
		pthread_mutex_lock(&gowithme_web_lock);
		if(strcmp(gowithme_web_report_state, "sending"))
		{
			snprintf(gowithme_web_report_state, sizeof(gowithme_web_report_state), "sending");
			gowithme_web_report_code[0] = gowithme_web_report_error[0] = 0;
			__atomic_store_n(&gowithme_web_report_flag, 1, __ATOMIC_RELEASE);
		}
		pthread_mutex_unlock(&gowithme_web_lock);
		gowithme_web_send(s, "202 Accepted", "application/json", "{}", 2);
	}
	else if(!strcmp(method, "POST") && !strcmp(path, "/welcome"))
	{
		__atomic_store_n(&gowithme_web_welcome_flag, 1, __ATOMIC_RELEASE);
		gowithme_web_send(s, "202 Accepted", "application/json", "{}", 2);
	}
	else if(!strcmp(method, "POST") && !strcmp(path, "/popups"))
	{
		int on = gowithme_web_on(query);
		if(on < 0)
		{
			gowithme_web_send(s, "400 Bad Request", "text/plain", "", 0);
			return;
		}
		pthread_mutex_lock(&gowithme_web_lock);
		gowithme_web_view.popups = on;
		__atomic_store_n(&gowithme_web_popups_req, on, __ATOMIC_RELEASE);
		pthread_mutex_unlock(&gowithme_web_lock);
		gowithme_web_send(s, "202 Accepted", "application/json", "{}", 2);
	}
	else if(!strcmp(method, "POST") && !strcmp(path, "/autoload"))
	{
		int on = gowithme_web_on(query);
		if(on < 0)
		{
			gowithme_web_send(s, "400 Bad Request", "text/plain", "", 0);
			return;
		}
		pthread_mutex_lock(&gowithme_web_lock);
		gowithme_web_view.autoload = on;
		__atomic_store_n(&gowithme_web_autoload_req, on, __ATOMIC_RELEASE);
		pthread_mutex_unlock(&gowithme_web_lock);
		gowithme_web_send(s, "202 Accepted", "application/json", "{}", 2);
	}
	else gowithme_web_send(s, "404 Not Found", "text/plain", "", 0);
}

static void *gowithme_web_worker(void *arg)
{
	(void)arg;
	int logged = 0;

	for(;;)
	{
		int ls = socket(AF_INET, SOCK_STREAM, 0);
		int one = 1;
		struct sockaddr_in a;

		memset(&a, 0, sizeof(a));
		a.sin_family = AF_INET;
		a.sin_port = htons(GOWITHME_WEB_PORT);
		a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

		if(ls < 0) { sleep(5); continue; }
		setsockopt(ls, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));

		/* A copy being replaced may hold the port for a moment. */
		if(bind(ls, (struct sockaddr *)&a, sizeof(a)) != 0 || listen(ls, 4) != 0)
		{
			if(!logged++) gowithme_log("page: port %d busy, retrying", GOWITHME_WEB_PORT);
			close(ls);
			sleep(5);
			continue;
		}
		gowithme_log("page: http://127.0.0.1:%d/", GOWITHME_WEB_PORT);

		for(;;)
		{
			int s = accept(ls, NULL, NULL);
			if(s < 0) continue;

			struct timeval tv = { 3, 0 };
			setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
			setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
			gowithme_web_serve(s);
			close(s);
		}
	}
	return NULL;
}

static void gowithme_web_start(void)
{
	pthread_t th;
	if(pthread_create(&th, NULL, gowithme_web_worker, NULL) == 0) pthread_detach(th);
	else gowithme_log("page: no thread");
}

#endif /* GOWITHME_HOST_TEST */

#endif /* GOWITHME_WEB_H */
