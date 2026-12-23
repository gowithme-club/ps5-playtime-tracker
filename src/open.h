/* The session being played, on disk.
 *
 * An open session lives in memory (session.h), and the journal writes its
 * End only when the game is left. A console that freezes or loses power
 * mid-game does neither, and the evening would leave nothing but a Start in
 * the journal. So while a game is played, the session is written to
 * open.jsonl at least every GOWITHME_OPEN_SEC: the queue line it would give
 * if it closed at the last poll, one per player.
 *
 * A session that closes goes to pending.jsonl first and leaves this file in
 * the same poll. So a file found at the start means the last run was cut
 * short, by the console or by someone who stopped the payload, and its lines
 * join the closed ones: the journal says what becomes of them (journal.h).
 */

#ifndef GOWITHME_OPEN_H
#define GOWITHME_OPEN_H

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "config.h"
#include "journal.h"
#include "log.h"
#include "queue.h"
#include "record.h"
#include "session.h"

#define GOWITHME_OPEN_FILE GOWITHME_DATA_DIR "/open.jsonl"
#define GOWITHME_OPEN_SEC  60

/* Whether pending.jsonl already holds the session: it closed, and the run
 * ended before open.jsonl was rewritten. That line knows its real end. */
static int gowithme_open_closed(const char *title_id, const char *account, int64_t start)
{
	char line[GOWITHME_RECORD_MAX], id[GOWITHME_TITLE_ID_LEN], name[GOWITHME_ACCOUNT_LEN];
	int64_t s, e;
	int found = 0;
	FILE *f = fopen(GOWITHME_PENDING_FILE, "r");

	if(!f) return 0;
	while(!found && fgets(line, sizeof(line), f))
		found = gowithme_session_line_span(line, id, sizeof(id), name, sizeof(name), &s, &e) &&
		        s == start && !strcmp(id, title_id) && !strcmp(name, account);
	fclose(f);
	return found;
}

/* Once, before the first poll. */
static void gowithme_open_restore(void)
{
	char buf[GOWITHME_PLAYERS_MAX * GOWITHME_RECORD_MAX];

	gowithme_queue_read(GOWITHME_OPEN_FILE, buf, sizeof(buf));
	for(char *line = buf, *nl; (nl = strchr(line, '\n')); line = nl + 1)
	{
		char title_id[GOWITHME_TITLE_ID_LEN], account[GOWITHME_ACCOUNT_LEN];
		int64_t start, end;

		*nl = 0;
		if(!gowithme_session_line_span(line, title_id, sizeof(title_id), account, sizeof(account), &start, &end)) continue;
		if(gowithme_open_closed(title_id, account, start)) continue;
		gowithme_log("the last run ended with %s open", title_id);
		*nl = '\n';
		gowithme_pending_add(line, (size_t)(nl - line) + 1);
	}
	unlink(GOWITHME_OPEN_FILE);
}

/* At the end of every poll, and before the payload exits with its sessions
 * closed. own is the session of who started the game, coop those of the
 * others. */
static void gowithme_open_save(const gowithme_session_t *own, const gowithme_session_t *coop, int n_coop, int64_t now)
{
	static int64_t starts[GOWITHME_PLAYERS_MAX], saved_at;
	static int whole = 1;   /* every open session has a line in the file */
	char buf[GOWITHME_PLAYERS_MAX * GOWITHME_RECORD_MAX];
	size_t len = 0;
	int changed = 0, open = 0;

	for(int i = 0; i < GOWITHME_PLAYERS_MAX; i++)
	{
		const gowithme_session_t *s = i ? i <= n_coop ? &coop[i - 1] : NULL : own;
		int64_t start = s && s->active ? s->start : 0;

		if(start != starts[i]) changed = 1;
		starts[i] = start;
		if(start) open++;
	}
	if(!changed && (!open || (whole && now >= saved_at && now - saved_at < GOWITHME_OPEN_SEC))) return;

	whole = 1;
	for(int i = 0; i < GOWITHME_PLAYERS_MAX; i++)
	{
		if(!starts[i]) continue;
		gowithme_session_t s = i ? coop[i - 1] : *own;   /* a copy: closing clears it */
		size_t n = gowithme_session_close(&s, s.last_seen, buf + len, sizeof(buf) - len);
		if(!n) whole = 0;   /* too short to count yet */
		len += n;
	}
	saved_at = now;

	if(!len)
	{
		unlink(GOWITHME_OPEN_FILE);
		return;
	}

	FILE *f = fopen(GOWITHME_OPEN_FILE ".tmp", "w");
	if(!f) return;
	int failed = fwrite(buf, 1, len, f) != len || fflush(f) != 0;
	fsync(fileno(f));
	fclose(f);
	if(failed) unlink(GOWITHME_OPEN_FILE ".tmp");
	else rename(GOWITHME_OPEN_FILE ".tmp", GOWITHME_OPEN_FILE);
}

#endif /* GOWITHME_OPEN_H */
