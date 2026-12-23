/* What reaches the session queue after an evening of play: the poll loop's
 * journal, session and open-session modules beside a console that writes its
 * journal (real SQLite) every ten seconds, while the payload is handed over,
 * killed or loses power mid-game. Every run of the payload is a process of
 * its own, so nothing but the files outlives it. */

#include "check.h"

#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>

#define fsync(fd) ((void)(fd), 0)

#include "config.h"
#undef GOWITHME_DATA_DIR
#define GOWITHME_DATA_DIR "."
#define GOWITHME_JOURNAL_DB "./sl2_log.db"
#define GOWITHME_CLOCK_H
#define GOWITHME_GAME_H
#define GOWITHME_USER_H
#define GOWITHME_UPLOAD_H
#define GOWITHME_LOG_H
#define GOWITHME_SESSION_QUEUE GOWITHME_DATA_DIR "/sessions.jsonl"
#define GOWITHME_LOG_FILE GOWITHME_DATA_DIR "/log.txt"
#define GOWITHME_LOG_OLD_FILE GOWITHME_DATA_DIR "/log.old.txt"

static int64_t clock_now;
static int64_t gowithme_now_raw(void) { return clock_now; }
static void gowithme_log(const char *fmt, ...) { (void)fmt; }
static int gowithme_game_title(const char *id, char *out, size_t n) { (void)id; snprintf(out, n, "A Game"); return 1; }
static void gowithme_user_account(const char *a, int uid, char *out, size_t n) { (void)a; (void)uid; snprintf(out, n, "Player"); }
static int gowithme_user_foreground(void) { return 317125740; }

#include "journal.h"
#include "open.h"

#define GAME  "PPSA38500"
#define T0    1765800000LL   /* times below are seconds from here */
#define AHEAD 284            /* the journal's clock minus the system's */

/* A stretch in the foreground. Without an End the console died, or the
 * system deleted the row before anyone read it. stays: how long the game is
 * in memory after it. */
typedef struct { int from, to, end, stays; } play_t;

/* A run of the payload and how it ended. */
enum { HANDED_OVER, KILLED, POWER_CUT };
typedef struct { int from, to, how; } run_t;

typedef struct
{
	play_t plays[4];
	run_t runs[4];
	int quiet_from, quiet_to;   /* no telemetry; at the end of it a row is deleted */
	int busy_from, busy_to;     /* the journal is being written whenever the payload looks */
} evening_t;

static sqlite3 *console;

static void journal_row(const char *event, int64_t at, const char *log)
{
	sqlite3_stmt *q;
	char created[32];

	gowithme_journal_time_str(created, at + AHEAD);
	CHECK(sqlite3_prepare_v2(console, "INSERT INTO tbl_log(event_id, created_date, updated_date, log, record_id, user_id0) "
	                         "VALUES(?, ?, ?, ?, hex(randomblob(16)), 317125740)", -1, &q, NULL) == SQLITE_OK);
	sqlite3_bind_text(q, 1, event, -1, SQLITE_STATIC);
	sqlite3_bind_text(q, 2, created, -1, SQLITE_STATIC);
	sqlite3_bind_text(q, 3, created, -1, SQLITE_STATIC);
	sqlite3_bind_text(q, 4, log, -1, SQLITE_STATIC);
	CHECK(sqlite3_step(q) == SQLITE_DONE);
	sqlite3_finalize(q);
}

/* What the console writes in the ten seconds up to t. */
static void console_step(const evening_t *e, int t)
{
	char log[256];
	int written = -1;

	unlink(GOWITHME_JOURNAL_DB "-journal");
	if(t >= e->busy_from && t < e->busy_to)
	{
		FILE *f = fopen(GOWITHME_JOURNAL_DB "-journal", "wb");
		CHECK(f && fputc(0, f) == 0 && fclose(f) == 0);
	}

	for(int i = 0; i < 4; i++)
	{
		const play_t *p = &e->plays[i];
		long long id = (T0 + p->from + AHEAD + GOWITHME_JOURNAL_EPOCH) * 1000000LL;

		if(p->to && p->from > t - 10 && p->from <= t)
		{
			snprintf(log, sizeof(log), "{\"appCategoryType\":\"ps5_native_game\",\"appTitleId\":\"" GAME "\",\"appSessionId\":\"%lld\"}", id);
			journal_row("ApplicationSessionStart", T0 + p->from, log);
			written = p->from;
		}
		if(p->to && p->end && p->to > t - 10 && p->to <= t)
		{
			snprintf(log, sizeof(log), "{\"appCategoryType\":\"ps5_native_game\",\"appTitleId\":\"" GAME "\",\"appSessionId\":\"%lld\","
			         "\"totalFgTime\":%d}", id, p->to - p->from);
			journal_row("ApplicationSessionEnd", T0 + p->to, log);
			written = p->to;
		}
	}

	if(t < e->quiet_from || t >= e->quiet_to)
	{
		journal_row("TelemetryDropped", T0 + t, "{}");
		written = t;
	}
	else if(t + 10 >= e->quiet_to)
	{
		CHECK(sqlite3_exec(console, "DELETE FROM tbl_log WHERE rowid = 1", NULL, NULL, NULL) == SQLITE_OK);
		written = t;
	}

	if(written < 0) return;
	struct timeval at[2] = { { (time_t)(T0 + written), 0 }, { (time_t)(T0 + written), 0 } };
	CHECK(utimes(GOWITHME_JOURNAL_DB, at) == 0);
}

static const char *in_memory(const evening_t *e, int t)
{
	for(int i = 0; i < 4; i++)
		if(e->plays[i].to && t >= e->plays[i].from && t < e->plays[i].to + e->plays[i].stays) return GAME;
	return NULL;
}

static void payload_run(const evening_t *e, const run_t *run)
{
	gowithme_state_t state;
	gowithme_session_t s;
	char line[GOWITHME_RECORD_MAX];
	int changed, users[GOWITHME_PLAYERS_MAX], n_users;
	size_t len;

	gowithme_state_load(&state);
	clock_now = T0 + run->from;
	gowithme_open_restore();
	gowithme_session_init(&s);

	for(int t = run->from; t < run->to; t += 10)
	{
		clock_now = T0 + t;
		console_step(e, t);
		const char *game = in_memory(e, t);

		gowithme_journal_poll(&state, "", clock_now, game);
		int playing = game && gowithme_journal_playing(game, users, &n_users) != 0;
		len = gowithme_session_update(&s, clock_now, playing ? game : "", "A Game", "Player", line, sizeof(line), &changed);
		if(len) gowithme_pending_add(line, len);
		gowithme_open_save(&s, NULL, 0, clock_now);
	}

	if(run->how != HANDED_OVER) return;
	clock_now = T0 + run->to;
	len = gowithme_session_close(&s, clock_now, line, sizeof(line));
	if(len) gowithme_pending_add(line, len);
	gowithme_open_save(&s, NULL, 0, clock_now);
}

/* The console from one moment to the next, with the payload or without. */
static void phase(const evening_t *e, int from, int to, const run_t *run)
{
	fflush(NULL);
	pid_t pid = fork();
	if(!pid)
	{
		CHECK(sqlite3_open(GOWITHME_JOURNAL_DB, &console) == SQLITE_OK);
		sqlite3_exec(console, "PRAGMA journal_mode = MEMORY; PRAGMA synchronous = OFF", NULL, NULL, NULL);
		if(run) payload_run(e, run);
		else for(int t = from; t < to; t += 10) console_step(e, t);
		sqlite3_close(console);
		_exit(gowithme_failures ? 1 : 0);
	}
	int status = -1;
	CHECK(pid > 0 && waitpid(pid, &status, 0) == pid && WIFEXITED(status) && WEXITSTATUS(status) == 0);
}

/* What the server is sent: "journal 120-3720" and "poll 120-1320" by time in
 * the queue, one line per sourceSessionId. */
static const char *evening(const evening_t *e)
{
	static char out[1024];
	static const char *files[] = { GOWITHME_JOURNAL_DB, GOWITHME_SESSION_QUEUE, GOWITHME_PENDING_FILE, GOWITHME_POLLED_FILE,
	                               GOWITHME_JOURNALED_FILE, GOWITHME_STATE_FILE, GOWITHME_OPEN_FILE, GOWITHME_JOURNAL_DB "-journal" };
	sqlite3 *db;

	for(size_t i = 0; i < sizeof(files) / sizeof(files[0]); i++) unlink(files[i]);
	CHECK(sqlite3_open(GOWITHME_JOURNAL_DB, &db) == SQLITE_OK);
	CHECK(sqlite3_exec(db, "CREATE TABLE tbl_log(event_id TEXT, created_date TEXT, updated_date TEXT, log TEXT, log_header TEXT, record_id TEXT,"
	                   "user_id0 INTEGER DEFAULT -1, user_id1 INTEGER DEFAULT -1, user_id2 INTEGER DEFAULT -1, user_id3 INTEGER DEFAULT -1);"
	                   "CREATE TABLE tbl_config(created_date TEXT);"
	                   "INSERT INTO tbl_config VALUES('2026-10-10T10:51:14.00Z')", NULL, NULL, NULL) == SQLITE_OK);
	sqlite3_close(db);

	int at = 0, dead = 0;
	for(int i = 0; i < 4 && e->runs[i].to; i++)
	{
		if(!dead) phase(e, at, e->runs[i].from, NULL);
		phase(e, e->runs[i].from, e->runs[i].to, &e->runs[i]);
		at = e->runs[i].to;
		dead = e->runs[i].how == POWER_CUT;
	}

	static char queue[65536], ids[4096];
	size_t len = gowithme_queue_read(GOWITHME_SESSION_QUEUE, queue, sizeof(queue) - 1);
	queue[len] = 0;
	out[0] = ids[0] = 0;
	for(char *line = queue, *nl; (nl = strchr(line, '\n')); line = nl + 1)
	{
		char title_id[GOWITHME_TITLE_ID_LEN], account[GOWITHME_ACCOUNT_LEN], id[GOWITHME_JOURNAL_ID_LEN] = "";
		int64_t a, b;

		*nl = 0;
		CHECK(gowithme_session_line_span(line, title_id, sizeof(title_id), account, sizeof(account), &a, &b));
		CHECK_STR(title_id, GAME);
		CHECK_STR(account, "Player");
		if(gowithme_json_get_str(line, "sourceSessionId", id, sizeof(id)))
		{
			if(strstr(ids, id)) continue;
			snprintf(ids + strlen(ids), sizeof(ids) - strlen(ids), "%s ", id);
		}
		snprintf(out + strlen(out), sizeof(out) - strlen(out), "%s%s %lld-%lld", out[0] ? ", " : "", id[0] ? "journal" : "poll",
		         (long long)(a - T0), (long long)(b - T0));
	}
	return out;
}

static void sessions(void)
{
	/* A game from start to finish. */
	CHECK_STR(evening(&(evening_t){ .plays = { { 120, 3720, 1, 0 } }, .runs = { { 0, 4200, KILLED } } }), "journal 120-3720");

	/* The payload is started again mid-game: updated, or killed and started
	 * by hand. The session stays whole. */
	CHECK_STR(evening(&(evening_t){ .plays = { { 120, 4920, 1, 0 } }, .runs = { { 0, 1320, HANDED_OVER }, { 1320, 5400, KILLED } } }),
	          "journal 120-4920");
	CHECK_STR(evening(&(evening_t){ .plays = { { 120, 4920, 1, 0 } }, .runs = { { 0, 1320, KILLED }, { 1350, 5400, KILLED } } }),
	          "journal 120-4920");

	/* The same, and the game ends while the payload is not running. */
	CHECK_STR(evening(&(evening_t){ .plays = { { 120, 1500, 1, 0 } }, .runs = { { 0, 1320, HANDED_OVER }, { 1800, 2400, KILLED } } }),
	          "journal 120-1500");

	/* The console dies mid-game: what the poll saw is sent after it is back,
	 * less the last minute. After a restart that is two sessions. */
	CHECK_STR(evening(&(evening_t){ .plays = { { 120, 4920, 0, 0 } }, .runs = { { 0, 4920, POWER_CUT }, { 5400, 6000, KILLED } } }),
	          "poll 120-4870");
	CHECK_STR(evening(&(evening_t){ .plays = { { 120, 4920, 0, 0 } },
	                                .runs = { { 0, 1320, HANDED_OVER }, { 1320, 4920, POWER_CUT }, { 5400, 6000, KILLED } } }),
	          "poll 120-1320, poll 1320-4870");

	/* Left for the home screen, the game stays in memory: nobody plays it. */
	CHECK_STR(evening(&(evening_t){ .plays = { { 120, 1320, 1, 3000 } }, .runs = { { 0, 5400, KILLED } } }), "journal 120-1320");
	CHECK_STR(evening(&(evening_t){ .plays = { { 120, 1320, 1, 3000 } }, .runs = { { 2000, 5400, KILLED } } }), "journal 120-1320");

	/* The same while the journal cannot be read: the poll goes on counting,
	 * and the journal takes that back. A half of a session waits that out. */
	CHECK_STR(evening(&(evening_t){ .plays = { { 120, 1320, 1, 3000 } }, .runs = { { 0, 5400, KILLED } }, .busy_from = 1300, .busy_to = 1900 }),
	          "journal 120-1320");
	CHECK_STR(evening(&(evening_t){ .plays = { { 120, 4920, 1, 0 } }, .runs = { { 0, 1320, HANDED_OVER }, { 1320, 5400, KILLED } },
	                                .busy_from = 1500, .busy_to = 3600 }),
	          "journal 120-4920");

	/* Left and resumed between two polls: one session of the poll, two of
	 * the journal. Without the first End, the poll brings the first. */
	CHECK_STR(evening(&(evening_t){ .plays = { { 120, 1322, 1, 0 }, { 1326, 2520, 1, 0 } }, .runs = { { 0, 3000, KILLED } } }),
	          "journal 120-1322, journal 1326-2520");
	CHECK_STR(evening(&(evening_t){ .plays = { { 120, 1322, 0, 0 }, { 1326, 2520, 1, 0 } }, .runs = { { 0, 3000, KILLED } } }),
	          "journal 1326-2520, poll 120-1326");

	/* The journal's file changed without a new row before the payload
	 * started, and its clock reads 160 s low at first. */
	CHECK_STR(evening(&(evening_t){ .plays = { { 120, 1320, 1, 0 } }, .runs = { { 1500, 2400, KILLED } }, .quiet_from = 1340, .quiet_to = 1500 }),
	          "journal 120-1320");
}

static int lines_in(const char *path)
{
	char buf[8192];
	int n = 0;
	size_t len = gowithme_queue_read(path, buf, sizeof(buf));
	for(size_t i = 0; i < len; i++) if(buf[i] == '\n') n++;
	return n;
}

static void open_file(void)
{
	gowithme_session_t own, coop[2];
	char line[GOWITHME_RECORD_MAX], buf[4096];
	int64_t start;

	gowithme_session_init(&own);
	gowithme_session_init(&coop[0]);
	gowithme_session_init(&coop[1]);
	unlink(GOWITHME_OPEN_FILE);
	unlink(GOWITHME_PENDING_FILE);

	/* Too short to count yet, then a line that ends at the last poll. */
	gowithme_session_open(&own, T0, GAME, "A Game", "Player");
	gowithme_open_save(&own, coop, 2, T0);
	CHECK(lines_in(GOWITHME_OPEN_FILE) == 0);
	own.last_seen = T0 + 10;
	gowithme_open_save(&own, coop, 2, T0 + 10);
	CHECK(lines_in(GOWITHME_OPEN_FILE) == 1);

	/* Once a minute from then on, and at once when a player comes in. */
	own.last_seen = T0 + 60;
	gowithme_open_save(&own, coop, 2, T0 + 60);
	buf[gowithme_queue_read(GOWITHME_OPEN_FILE, buf, sizeof(buf) - 1)] = 0;
	CHECK(strstr(buf, "\"seconds\":10") != NULL);
	own.last_seen = T0 + 70;
	gowithme_open_save(&own, coop, 2, T0 + 70);
	buf[gowithme_queue_read(GOWITHME_OPEN_FILE, buf, sizeof(buf) - 1)] = 0;
	CHECK(strstr(buf, "\"seconds\":70") != NULL);
	gowithme_session_open(&coop[1], T0 + 80, GAME, "A Game", "Second");
	own.last_seen = coop[1].last_seen = T0 + 90;
	gowithme_open_save(&own, coop, 2, T0 + 90);
	CHECK(lines_in(GOWITHME_OPEN_FILE) == 2);
	CHECK(own.active && coop[1].active);

	/* The run ended there. One of the two had closed: its line is in
	 * pending.jsonl already, with its real end. */
	start = T0;
	own.last_seen = T0 + 95;
	size_t len = gowithme_session_close(&own, T0 + 95, line, sizeof(line));
	gowithme_pending_add(line, len);
	gowithme_open_restore();
	CHECK(lines_in(GOWITHME_PENDING_FILE) == 2 && access(GOWITHME_OPEN_FILE, F_OK) != 0);
	CHECK(gowithme_open_closed(GAME, "Player", start) && gowithme_open_closed(GAME, "Second", T0 + 80));
	CHECK(!gowithme_open_closed(GAME, "Second", start) && !gowithme_open_closed("PPSA90505", "Player", start));
	gowithme_open_restore();
	CHECK(lines_in(GOWITHME_PENDING_FILE) == 2);

	/* No session, no file. */
	gowithme_open_save(&own, coop, 2, T0 + 100);
	CHECK(lines_in(GOWITHME_OPEN_FILE) == 1);
	gowithme_session_init(&coop[1]);
	gowithme_open_save(&own, coop, 2, T0 + 110);
	CHECK(access(GOWITHME_OPEN_FILE, F_OK) != 0);
	unlink(GOWITHME_PENDING_FILE);
}

int main(void)
{
	char dir[] = "/tmp/gowithme_journal_play_XXXXXX", command[64];

	CHECK(mkdtemp(dir) != NULL);
	CHECK(chdir(dir) == 0);
	sessions();
	open_file();
	CHECK(chdir("/") == 0);
	snprintf(command, sizeof(command), "rm -rf %s", dir);
	CHECK(system(command) == 0);
	return gowithme_report("journal play");
}
