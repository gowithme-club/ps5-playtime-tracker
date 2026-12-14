/* The last sessions the site received, for the tile's page (web.h).
 *
 * The server answers POST /ingest/v1/sessions with the rows it accepted
 * (reply.h). The newest three are kept, across runs, in GOWITHME_RECENT_FILE: the
 * page lists them under what the console recorded, so a person sees that
 * yesterday's evening arrived. A line of the file is the time a session
 * ended, its length and the game's name, tab-separated.
 *
 * The list belongs to the profile the console reports to: it is dropped when
 * the console is unlinked, and the file's first line carries a mark of the
 * key it was made under (never the key), so a list left by another link is
 * not shown. The answer does not say whose a session is; in local co-op
 * every player's row ends within seconds of the others, and one is listed.
 *
 * Everything but the file is pure and covered by a host test.
 */

#ifndef GOWITHME_RECENT_H
#define GOWITHME_RECENT_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"
#include "reply.h"

#define GOWITHME_RECENT_MAX  3
#define GOWITHME_RECENT_FILE GOWITHME_DATA_DIR "/recent.txt"
/* Rows of one answer looked at: more than a batch holds (upload.h). */
#define GOWITHME_RECENT_ROWS 32
/* Rows of one game ending this close are one evening of several players. */
#define GOWITHME_RECENT_SAME_SEC 120

typedef struct
{
	char    title[GOWITHME_TITLE_LEN];
	int64_t seconds;
	int64_t ended;   /* server time */
} gowithme_recent_row_t;

typedef struct
{
	gowithme_recent_row_t rows[GOWITHME_RECENT_MAX];
	int              count;
	uint32_t         key;   /* gowithme_recent_mark of the device key */
} gowithme_recent_t;

/* A mark of the device key: FNV-1a, enough to tell two links apart. */
static uint32_t gowithme_recent_mark(const char *token)
{
	uint32_t h = 2166136261u;

	for(; *token; token++) h = (h ^ (unsigned char)*token) * 16777619u;
	return h;
}

/* Puts a session in its place, newest first. Returns 1 if the list changed. */
static int gowithme_recent_add(gowithme_recent_t *r, const char *title, int64_t seconds, int64_t ended)
{
	int at = 0;

	if(!title[0] || seconds <= 0 || ended <= 0) return 0;
	for(int i = 0; i < r->count; i++)
	{
		int64_t apart = r->rows[i].ended - ended;

		if(strcmp(r->rows[i].title, title) || apart > GOWITHME_RECENT_SAME_SEC || apart < -GOWITHME_RECENT_SAME_SEC) continue;
		/* The same evening again: the longer of the two stays. */
		if(r->rows[i].seconds >= seconds) return 0;
		r->rows[i].seconds = seconds;
		return 1;
	}
	while(at < r->count && r->rows[at].ended >= ended) at++;
	if(at >= GOWITHME_RECENT_MAX) return 0;

	if(r->count < GOWITHME_RECENT_MAX) r->count++;
	for(int i = r->count - 1; i > at; i--) r->rows[i] = r->rows[i - 1];
	memset(&r->rows[at], 0, sizeof(r->rows[at]));
	snprintf(r->rows[at].title, sizeof(r->rows[at].title), "%s", title);
	r->rows[at].seconds = seconds;
	r->rows[at].ended = ended;
	return 1;
}

/* The sessions of one answer. Returns 1 if the list changed. */
static int gowithme_recent_take(gowithme_recent_t *r, const char *body, int64_t now)
{
	static gowithme_reply_row_t rows[GOWITHME_RECENT_ROWS];
	int64_t accepted = 0;
	int count = gowithme_reply_parse(body, now, rows, GOWITHME_RECENT_ROWS, &accepted), changed = 0;

	for(int i = 0; i < count; i++)
		changed |= gowithme_recent_add(r, rows[i].title, rows[i].seconds, rows[i].ended);
	return changed;
}

/* One line of the file; a name never holds a tab or a line break here. */
static int gowithme_recent_line(const gowithme_recent_row_t *row, char *out, size_t size)
{
	char title[GOWITHME_TITLE_LEN];

	snprintf(title, sizeof(title), "%s", row->title);
	for(char *c = title; *c; c++)
		if(*c == '\t' || *c == '\n' || *c == '\r') *c = ' ';
	return snprintf(out, size, "%lld\t%lld\t%s\n", (long long)row->ended, (long long)row->seconds, title);
}

static int gowithme_recent_parse_line(const char *line, gowithme_recent_row_t *row)
{
	char *end;
	long long ended = strtoll(line, &end, 10), seconds;

	if(*end != '\t') return 0;
	seconds = strtoll(end + 1, &end, 10);
	if(*end != '\t' || ended <= 0 || seconds <= 0) return 0;

	memset(row, 0, sizeof(*row));
	snprintf(row->title, sizeof(row->title), "%s", end + 1);
	row->title[strcspn(row->title, "\r\n")] = 0;
	row->ended = ended;
	row->seconds = seconds;
	return row->title[0] != 0;
}

#ifndef GOWITHME_HOST_TEST

static gowithme_recent_t gowithme_recent;

static void gowithme_recent_load(void)
{
	char line[GOWITHME_TITLE_LEN + 64];
	gowithme_recent_row_t row;
	FILE *f = fopen(GOWITHME_RECENT_FILE, "r");

	memset(&gowithme_recent, 0, sizeof(gowithme_recent));
	if(!f) return;
	while(fgets(line, sizeof(line), f))
	{
		if(!strncmp(line, "key\t", 4)) gowithme_recent.key = (uint32_t)strtoul(line + 4, NULL, 16);
		else if(gowithme_recent_parse_line(line, &row)) gowithme_recent_add(&gowithme_recent, row.title, row.seconds, row.ended);
	}
	fclose(f);
}

static void gowithme_recent_save(void)
{
	char line[GOWITHME_TITLE_LEN + 64];
	const char *tmp = GOWITHME_RECENT_FILE ".tmp";
	FILE *f = fopen(tmp, "w");

	if(!f) return;
	fprintf(f, "key\t%08x\n", (unsigned)gowithme_recent.key);
	for(int i = 0; i < gowithme_recent.count; i++)
	{
		gowithme_recent_line(&gowithme_recent.rows[i], line, sizeof(line));
		fputs(line, f);
	}
	if(fclose(f)) remove(tmp);
	else rename(tmp, GOWITHME_RECENT_FILE);
}

/* The answer to a batch of sessions. */
static void gowithme_recent_answer(const char *body, int64_t now)
{
	if(gowithme_recent_take(&gowithme_recent, body, now)) gowithme_recent_save();
}

static void gowithme_recent_forget(void)
{
	memset(&gowithme_recent, 0, sizeof(gowithme_recent));
	remove(GOWITHME_RECENT_FILE);
}

/* The key the console reports with now: a list made under another is dropped. */
static void gowithme_recent_owner(const char *token)
{
	uint32_t key = gowithme_recent_mark(token);

	if(gowithme_recent.key == key) return;
	if(gowithme_recent.count) gowithme_recent_forget();
	gowithme_recent.key = key;
}

#endif /* GOWITHME_HOST_TEST */

#endif /* GOWITHME_RECENT_H */
