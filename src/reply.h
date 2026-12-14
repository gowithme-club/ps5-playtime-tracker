/* The "recorded" notification after sessions are uploaded.
 *
 * The server answers POST /ingest/v1/sessions with the rows it accepted:
 * title, length and totalSeconds, the player's all-time playtime for that
 * game across platforms. The payload shows it after the game is closed:
 *
 *   gowithme.club: Ace Combat 7: Skies Unknown
 *   7 min recorded · 41 min total
 *
 * or, on a console set to Russian (lang.h), «Записано 7 мин · всего 41 мин».
 *
 * Only fresh sessions are announced: a queue built up offline goes out in one
 * batch, and forty notifications about yesterday help no one. More than three
 * fresh sessions at once become a single summary line.
 *
 * Parsing is pure and covered by a host test.
 */

#ifndef GOWITHME_REPLY_H
#define GOWITHME_REPLY_H

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "isotime.h"
#include "json.h"
#include "lang.h"
#include "record.h"
#include "version.h"

/* Fresh: ended no more than an hour ago. */
#define GOWITHME_REPLY_RECENT_SEC 3600
/* Up to this many notifications, one per session; more become one summary. */
#define GOWITHME_REPLY_MAX_EACH 3
/* A duration as gowithme_format_span writes it: Thai takes three bytes a letter. */
#define GOWITHME_SPAN_LEN 64

/* "< 1 min", "7 min", "2 h 5 min", in the console's language: «2 ч 5 мин». */
static void gowithme_format_span(int64_t seconds, char *out, size_t size)
{
	if(seconds < 60)
	{
		snprintf(out, size, "%s", GOWITHME_TR(SPAN_LT1));
		return;
	}

	int64_t minutes = seconds / 60;
	if(minutes < 60) snprintf(out, size, GOWITHME_TR(SPAN_MIN), (long long)minutes);
	else             snprintf(out, size, GOWITHME_TR(SPAN_HMIN), (long long)(minutes / 60), (long long)(minutes % 60));
}

typedef struct
{
	char    title[GOWITHME_TITLE_LEN];
	int64_t seconds;
	int64_t total;    /* 0: the server could not compute it */
	int64_t ended;    /* server time, 0 unknown */
	int     recent;
} gowithme_reply_row_t;

/* The next {...} object of an array starting at *p. Session rows are flat,
 * but a title may contain braces and quotes, so JSON strings are skipped
 * properly. Returns the object's start and sets *end past it, or NULL when
 * the array is over. */
static const char *gowithme_json_next_object(const char *p, const char **end)
{
	while(*p && *p != '{' && *p != ']') p++;
	if(*p != '{') return NULL;

	const char *start = p;
	int depth = 0, in_str = 0;

	for(; *p; p++)
	{
		if(in_str)
		{
			if(*p == '\\' && p[1]) p++;
			else if(*p == '"') in_str = 0;
			continue;
		}
		if(*p == '"') in_str = 1;
		else if(*p == '{') depth++;
		else if(*p == '}' && --depth == 0) { *end = p + 1; return start; }
	}
	return NULL;
}

/* Parses the server's answer. Returns the number of rows in rows (at most
 * max) and sets *accepted to the total the server accepted. */
static int gowithme_reply_parse(const char *body, int64_t now, gowithme_reply_row_t *rows, int max, int64_t *accepted)
{
	int64_t n = 0;
	int count = 0;

	*accepted = gowithme_json_get_i64(body, "accepted", &n) ? n : 0;

	const char *p = gowithme_json_find(body, "sessions");
	if(!p || *p != '[') return 0;
	p++;

	const char *end = NULL, *obj;
	while(count < max && (obj = gowithme_json_next_object(p, &end)) != NULL)
	{
		char one[1024], ended[GOWITHME_ISO_LEN + 4];
		size_t len = (size_t)(end - obj);
		if(len >= sizeof(one)) len = sizeof(one) - 1;
		memcpy(one, obj, len);
		one[len] = 0;
		p = end;

		gowithme_reply_row_t *r = &rows[count];
		memset(r, 0, sizeof(*r));
		gowithme_json_get_str(one, "titleName", r->title, sizeof(r->title));
		gowithme_json_get_i64(one, "seconds", &r->seconds);
		gowithme_json_get_i64(one, "totalSeconds", &r->total);

		/* The server sends endedAt with milliseconds; seconds are enough. */
		int64_t t;
		if(gowithme_json_get_str(one, "endedAt", ended, sizeof(ended)) && strlen(ended) >= 19)
		{
			ended[19] = 'Z';
			ended[20] = 0;
			if(gowithme_iso_to_unix(ended, &t))
			{
				r->ended = t;
				r->recent = now - t <= GOWITHME_REPLY_RECENT_SEC;
			}
		}
		count++;
	}

	return count;
}

/* What this console has recorded, from the heartbeat answer's
 * "recorded":{"seconds":…,"games":…,"trophies":…}: the tile's page shows it.
 * -1 everywhere until a server sends it. */
typedef struct
{
	int64_t seconds, games, trophies;
} gowithme_recorded_t;

/* 1 and the three numbers when the answer carries the object whole. */
static int gowithme_reply_recorded(const char *body, gowithme_recorded_t *out)
{
	const char *v = gowithme_json_find(body, "recorded");
	const char *close = v && *v == '{' ? strchr(v, '}') : NULL;
	char obj[160];
	gowithme_recorded_t r;

	if(!close || (size_t)(close - v + 1) >= sizeof(obj)) return 0;
	memcpy(obj, v, (size_t)(close - v + 1));
	obj[close - v + 1] = 0;

	if(!gowithme_json_get_i64(obj, "seconds", &r.seconds) || !gowithme_json_get_i64(obj, "games", &r.games)
		|| !gowithme_json_get_i64(obj, "trophies", &r.trophies)) return 0;
	if(r.seconds < 0 || r.games < 0 || r.trophies < 0) return 0;
	*out = r;
	return 1;
}

/* Whose profile the tile shows, from the heartbeat answer. The server answers
 * for the profile open on the console (record.h): the page of the person who
 * owns it, or, when it is nobody's on the site while the console's owner has
 * one of their own there, that it can be claimed ("profileUnclaimed") and,
 * once the tile asked, the code that claims it ("profileCode"). What the
 * answer leaves out is cleared: a profile that changed hands must not keep
 * the last one's page or code. Only an https address on the site is taken. */
typedef struct
{
	char url[256];
	int  unclaimed;
	char code[8];
} gowithme_profile_t;

static void gowithme_reply_profile(const char *body, gowithme_profile_t *out)
{
	char code[sizeof(out->code)];
	int unclaimed = 0;

	memset(out, 0, sizeof(*out));
	if(gowithme_json_get_str(body, "profileUrl", out->url, sizeof(out->url)) && strncmp(out->url, "https://gowithme.club/", 22))
		out->url[0] = 0;
	if(gowithme_json_get_bool(body, "profileUnclaimed", &unclaimed) && unclaimed)
	{
		out->unclaimed = 1;
		out->url[0] = 0;
		if(gowithme_json_get_str(body, "profileCode", code, sizeof(code)) && strlen(code) == 6
			&& strspn(code, "0123456789") == 6)
			snprintf(out->code, sizeof(out->code), "%s", code);
	}
}

/* The newest payload release, from the heartbeat answer's "latestVersion"
 * (the server reads GitHub, which the payload cannot reach). 1 and the
 * version when the answer has one of the form X.Y.Z. */
static int gowithme_reply_latest(const char *body, char *out, size_t size)
{
	char v[16];
	int a, b, c;
	char tail;

	if(!gowithme_json_get_str(body, "latestVersion", v, sizeof(v))) return 0;
	if(sscanf(v, "%d.%d.%d%c", &a, &b, &c, &tail) != 3 || a < 0 || b < 0 || c < 0) return 0;
	snprintf(out, size, "%s", v);
	return 1;
}

/* Whether the server asks for every trophy set again ("resyncTrophies",
 * after it lost them); it clears the flag once a set arrives. */
static int gowithme_reply_resync(const char *body)
{
	int resync = 0;
	return gowithme_json_get_bool(body, "resyncTrophies", &resync) && resync;
}

/* Whether version a is newer than b, both X.Y.Z. */
static int gowithme_version_newer(const char *a, const char *b)
{
	int x[3] = { 0 }, y[3] = { 0 };

	if(sscanf(a, "%d.%d.%d", &x[0], &x[1], &x[2]) != 3 || sscanf(b, "%d.%d.%d", &y[0], &y[1], &y[2]) != 3) return 0;
	for(int i = 0; i < 3; i++)
		if(x[i] != y[i]) return x[i] > y[i];
	return 0;
}

/* Notification texts. Returns how many; each goes to texts[i]. */
static int gowithme_reply_messages(const char *body, int64_t now, char texts[][256], int max_texts)
{
	gowithme_reply_row_t rows[8];
	int64_t accepted = 0;
	int count = gowithme_reply_parse(body, now, rows, 8, &accepted), recent = 0, out = 0;
	int64_t sum = 0;
	char span[GOWITHME_SPAN_LEN], total[GOWITHME_SPAN_LEN];

	for(int i = 0; i < count; i++)
	{
		sum += rows[i].seconds;
		if(rows[i].recent) recent++;
	}
	if(!recent || max_texts < 1) return 0;

	/* Many at once: one line. The sum is shown only when the server listed
	 * every accepted row; otherwise it would be the sum of a part. */
	if(recent > GOWITHME_REPLY_MAX_EACH || accepted > count)
	{
		gowithme_format_span(sum, span, sizeof(span));
		if(accepted == count)
			snprintf(texts[0], 256, GOWITHME_TR(SESSIONS_PLAYED),
			         (long long)accepted, span);
		else
			snprintf(texts[0], 256, GOWITHME_TR(SESSIONS), (long long)accepted);
		return 1;
	}

	for(int i = 0; i < count && out < max_texts; i++)
	{
		if(!rows[i].recent) continue;
		gowithme_format_span(rows[i].seconds, span, sizeof(span));
		if(rows[i].total > 0)
		{
			gowithme_format_span(rows[i].total, total, sizeof(total));
			snprintf(texts[out++], 256, GOWITHME_TR(GAME_TOTAL),
			         rows[i].title, span, total);
		}
		else
		{
			snprintf(texts[out++], 256, GOWITHME_TR(GAME), rows[i].title, span);
		}
	}
	return out;
}

#endif /* GOWITHME_REPLY_H */
