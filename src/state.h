/* State kept between runs: the last trophy notification processed and the
 * last journal row read for sessions, with what that row was (journal.h).
 *
 * A single "key = value" file, rewritten whole through a temp file and
 * rename. Losing it is harmless: notifications and the journal are read
 * again, and the server is idempotent: a repeated trophy lands in known
 * rather than new, and a journal session sent again is matched by its
 * sourceSessionId, whatever the clock offset did to its times.
 */

#ifndef GOWITHME_STATE_H
#define GOWITHME_STATE_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "config.h"

#define GOWITHME_STATE_FILE GOWITHME_DATA_DIR "/state.txt"

typedef struct
{
	int64_t notif_last_id;
	int64_t journal_last_row;
	char journal_epoch[32];
	char journal_last_id[48];    /* record_id of row journal_last_row */
	char journal_last_time[32];  /* its created_date, journal clock */
} gowithme_state_t;

static void gowithme_state_load(gowithme_state_t *s)
{
	char line[128];
	FILE *f = fopen(GOWITHME_STATE_FILE, "r");

	memset(s, 0, sizeof(*s));
	if(!f) return;

	while(fgets(line, sizeof(line), f))
		if(!strncmp(line, "notif_last_id = ", 16))
			s->notif_last_id = strtoll(line + 16, NULL, 10);
		else if(!strncmp(line, "journal_last_row = ", 19))
			s->journal_last_row = strtoll(line + 19, NULL, 10);
		else if(!strncmp(line, "journal_epoch = ", 16))
		{
			line[strcspn(line, "\r\n")] = 0;
			snprintf(s->journal_epoch, sizeof(s->journal_epoch), "%.31s", line + 16);
		}
		else if(!strncmp(line, "journal_last_id = ", 18))
		{
			line[strcspn(line, "\r\n")] = 0;
			snprintf(s->journal_last_id, sizeof(s->journal_last_id), "%.47s", line + 18);
		}
		else if(!strncmp(line, "journal_last_time = ", 20))
		{
			line[strcspn(line, "\r\n")] = 0;
			snprintf(s->journal_last_time, sizeof(s->journal_last_time), "%.31s", line + 20);
		}

	fclose(f);
}

static void gowithme_state_save(const gowithme_state_t *s)
{
	const char *tmp = GOWITHME_STATE_FILE ".tmp";
	FILE *f = fopen(tmp, "w");

	if(!f) return;
	fprintf(f, "notif_last_id = %lld\n", (long long)s->notif_last_id);
	fprintf(f, "journal_last_row = %lld\n", (long long)s->journal_last_row);
	fprintf(f, "journal_epoch = %s\n", s->journal_epoch);
	fprintf(f, "journal_last_id = %s\n", s->journal_last_id);
	fprintf(f, "journal_last_time = %s\n", s->journal_last_time);
	int failed = fflush(f) != 0 || ferror(f);
	fsync(fileno(f));
	fclose(f);

	if(failed) unlink(tmp);
	else rename(tmp, GOWITHME_STATE_FILE);
}

#endif /* GOWITHME_STATE_H */
