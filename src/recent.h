/* The last sessions the site received, for the tile's page (web.h).
 *
 * The server answers POST /ingest/v1/sessions with the rows it accepted
 * (reply.h). The newest three are kept, across runs, in GWM_RECENT_FILE: the
 * page lists them under what the console recorded, so a person sees that
 * yesterday's evening arrived. A line of the file is the time a session
 * ended, its length and the game's name, tab-separated.
 *
 * The list belongs to the profile the console reports to: it is dropped when
 * the console is unlinked.
 *
 * Everything but the file is pure and covered by a host test.
 */

#ifndef GWM_RECENT_H
#define GWM_RECENT_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"
#include "reply.h"

#define GWM_RECENT_MAX  3
#define GWM_RECENT_FILE GWM_DATA_DIR "/recent.txt"
/* Rows of one answer looked at: a batch is 25 sessions at most. */
#define GWM_RECENT_ROWS 32

typedef struct
{
	char    title[GWM_TITLE_LEN];
	int64_t seconds;
	int64_t ended;   /* server time */
} gwm_recent_row_t;

typedef struct
{
	gwm_recent_row_t rows[GWM_RECENT_MAX];
	int              count;
} gwm_recent_t;

/* Puts a session in its place, newest first. Returns 1 if the list changed. */
static int gwm_recent_add(gwm_recent_t *r, const char *title, int64_t seconds, int64_t ended)
{
	int at = 0;

	if(!title[0] || seconds <= 0 || ended <= 0) return 0;
	for(int i = 0; i < r->count; i++)
		if(r->rows[i].ended == ended && !strcmp(r->rows[i].title, title)) return 0;
	while(at < r->count && r->rows[at].ended >= ended) at++;
	if(at >= GWM_RECENT_MAX) return 0;

	if(r->count < GWM_RECENT_MAX) r->count++;
	for(int i = r->count - 1; i > at; i--) r->rows[i] = r->rows[i - 1];
	memset(&r->rows[at], 0, sizeof(r->rows[at]));
	snprintf(r->rows[at].title, sizeof(r->rows[at].title), "%s", title);
	r->rows[at].seconds = seconds;
	r->rows[at].ended = ended;
	return 1;
}

/* The sessions of one answer. Returns 1 if the list changed. */
static int gwm_recent_take(gwm_recent_t *r, const char *body, int64_t now)
{
	static gwm_reply_row_t rows[GWM_RECENT_ROWS];
	int64_t accepted = 0;
	int count = gwm_reply_parse(body, now, rows, GWM_RECENT_ROWS, &accepted), changed = 0;

	for(int i = 0; i < count; i++)
		changed |= gwm_recent_add(r, rows[i].title, rows[i].seconds, rows[i].ended);
	return changed;
}

/* One line of the file; a name never holds a tab or a line break here. */
static int gwm_recent_line(const gwm_recent_row_t *row, char *out, size_t size)
{
	char title[GWM_TITLE_LEN];

	snprintf(title, sizeof(title), "%s", row->title);
	for(char *c = title; *c; c++)
		if(*c == '\t' || *c == '\n' || *c == '\r') *c = ' ';
	return snprintf(out, size, "%lld\t%lld\t%s\n", (long long)row->ended, (long long)row->seconds, title);
}

static int gwm_recent_parse_line(const char *line, gwm_recent_row_t *row)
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

#ifndef GWM_HOST_TEST

static gwm_recent_t gwm_recent;

static void gwm_recent_load(void)
{
	char line[GWM_TITLE_LEN + 64];
	gwm_recent_row_t row;
	FILE *f = fopen(GWM_RECENT_FILE, "r");

	memset(&gwm_recent, 0, sizeof(gwm_recent));
	if(!f) return;
	while(fgets(line, sizeof(line), f))
		if(gwm_recent_parse_line(line, &row)) gwm_recent_add(&gwm_recent, row.title, row.seconds, row.ended);
	fclose(f);
}

static void gwm_recent_save(void)
{
	char line[GWM_TITLE_LEN + 64];
	const char *tmp = GWM_RECENT_FILE ".tmp";
	FILE *f = fopen(tmp, "w");

	if(!f) return;
	for(int i = 0; i < gwm_recent.count; i++)
	{
		gwm_recent_line(&gwm_recent.rows[i], line, sizeof(line));
		fputs(line, f);
	}
	if(fclose(f)) remove(tmp);
	else rename(tmp, GWM_RECENT_FILE);
}

/* The answer to a batch of sessions. */
static void gwm_recent_answer(const char *body, int64_t now)
{
	if(gwm_recent_take(&gwm_recent, body, now)) gwm_recent_save();
}

static void gwm_recent_forget(void)
{
	memset(&gwm_recent, 0, sizeof(gwm_recent));
	remove(GWM_RECENT_FILE);
}

#endif /* GWM_HOST_TEST */

#endif /* GWM_RECENT_H */
