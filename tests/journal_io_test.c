/* Integration with real SQLite and files; PS5 services are stubbed. */

#include "check.h"
#include <stdarg.h>
#include <stdlib.h>
#include "config.h"
#undef GOWITHME_DATA_DIR
#define GOWITHME_DATA_DIR "."
#define GOWITHME_GAME_H
#define GOWITHME_USER_H
#define GOWITHME_UPLOAD_H
#define GOWITHME_LOG_H
#define GOWITHME_SESSION_QUEUE GOWITHME_DATA_DIR "/sessions.jsonl"
#define GOWITHME_LOG_FILE GOWITHME_DATA_DIR "/log.txt"
#define GOWITHME_LOG_OLD_FILE GOWITHME_DATA_DIR "/log.old.txt"
static int log_lines;
static char log_last[256];
static void gowithme_log(const char *fmt, ...)
{
 va_list ap; va_start(ap, fmt); vsnprintf(log_last, sizeof(log_last), fmt, ap); va_end(ap);
 log_lines++;
}
static int gowithme_game_title(const char *id, char *out, size_t n) { snprintf(out,n,"%s",id); return 1; }
static void gowithme_user_account(const char *a, int uid, char *out, size_t n) { (void)uid; snprintf(out,n,"%s",a); }
static int gowithme_user_foreground(void) { return 1; }
static int gowithme_user_id_of(const char *a) { return a && !strcmp(a, "Mira") ? 317125740 : -1; }
#include "journal.h"

int main(void)
{
 char dir[] = "/tmp/gowithme_journal_io_XXXXXX";
 CHECK(mkdtemp(dir) != NULL);
 CHECK(chdir(dir) == 0);
 sqlite3 *db = NULL; sqlite3_open(":memory:", &db);
 sqlite3_exec(db, "CREATE TABLE tbl_log(user_id0 INTEGER,user_id1 INTEGER DEFAULT -1,user_id2 INTEGER DEFAULT -1,user_id3 INTEGER DEFAULT -1,created_date TEXT,updated_date TEXT,log TEXT,log_header TEXT,event_id TEXT)", NULL,NULL,NULL);
 sqlite3_exec(db, "INSERT INTO tbl_log(rowid,user_id0,created_date,updated_date,log,event_id) VALUES(10,1,'2026-10-28T00:10:39Z','2026-10-28T00:10:39Z','{\"appCategoryType\":\"ps5_game\",\"appTitleId\":\"PPSA94004\",\"totalFgTime\":301}','ApplicationSessionEnd')", NULL,NULL,NULL);
 /* Row 11, the mark, was written at 00:20 and deleted: row 10 is older, so
  * nothing is read again. */
 gowithme_jread_t r = {0}; r.from = 11; r.offset_known = 1;
 snprintf(r.from_time, sizeof(r.from_time), "2026-10-28T00:20:00.00Z");
 CHECK(gowithme_journal_scan_ends(db, &r));
 CHECK(r.rewound == 11 && r.from == 10 && r.last_row == 10 && r.n_found == 0);
 CHECK_STR(r.last_time, "2026-10-28T00:10:39Z");
 memset(&r, 0, sizeof(r)); r.offset_known = 1;
 r.from = gowithme_journal_cursor(11, "old", "new");
 CHECK(gowithme_journal_scan_ends(db, &r));
 CHECK(r.n_found == 1 && r.last_row == 10);
 sqlite3_close(db);

 /* The system deletes the rows it uploaded, the newest included, and a new
  * row takes max(rowid) + 1: rows read before give their rowids to rows
  * written later. Shaped like the console's tbl_log, with record_id. */
 db = NULL; sqlite3_open(":memory:", &db);
 sqlite3_exec(db, "CREATE TABLE tbl_log(event_id TEXT,created_date TEXT,updated_date TEXT,log TEXT,log_header TEXT,record_id TEXT,"
   "user_id0 INTEGER DEFAULT -1,user_id1 INTEGER DEFAULT -1,user_id2 INTEGER DEFAULT -1,user_id3 INTEGER DEFAULT -1)", NULL,NULL,NULL);
 const char *row_sql = "INSERT INTO tbl_log(rowid,event_id,created_date,log,record_id,user_id0) VALUES(?,?,?,?,?,317125739)";
 #define ROW(id, ev, t, log, rec) do { sqlite3_stmt *s_; sqlite3_prepare_v2(db, row_sql, -1, &s_, NULL); \
   sqlite3_bind_int64(s_, 1, id); sqlite3_bind_text(s_, 2, ev, -1, SQLITE_STATIC); sqlite3_bind_text(s_, 3, t, -1, SQLITE_STATIC); \
   sqlite3_bind_text(s_, 4, log, -1, SQLITE_STATIC); sqlite3_bind_text(s_, 5, rec, -1, SQLITE_STATIC); \
   CHECK(sqlite3_step(s_) == SQLITE_DONE); sqlite3_finalize(s_); } while(0)
 const char *gta_end = "{\"appCategoryType\":\"ps5_native_game\",\"appTitleId\":\"PPSA38500\",\"appSessionId\":\"63932958000000000\","
   "\"totalFgTime\":5220,\"sessionEndReason\":\"exit\",\"abnormalTermination\":false}";
 for(int i = 1; i <= 40; i++)
 {
   char t[32], rec[16];
   snprintf(t, sizeof(t), "2026-12-15T19:%02d:00.00Z", i);
   snprintf(rec, sizeof(rec), "old-%d", i);
   ROW(i, "TelemetryDropped", t, "{}", rec);
 }
 memset(&r, 0, sizeof(r)); r.offset_known = 1;
 CHECK(gowithme_journal_scan_ends(db, &r));
 CHECK(r.last_row == 40 && r.n_found == 0);
 CHECK_STR(r.last_id, "old-40");
 CHECK_STR(r.last_time, "2026-12-15T19:40:00.00Z");

 /* Rows 31-40 go to Sony and are deleted; the game's End, written at 20:27,
  * takes rowid 31, below the mark. */
 sqlite3_exec(db, "DELETE FROM tbl_log WHERE rowid > 30", NULL,NULL,NULL);
 ROW(31, "ApplicationSessionEnd", "2026-12-15T20:27:00.00Z", gta_end, "new-31");
 gowithme_jread_t next = {0}; next.offset_known = 1; next.from = r.last_row;
 snprintf(next.from_id, sizeof(next.from_id), "%s", r.last_id);
 snprintf(next.from_time, sizeof(next.from_time), "%s", r.last_time);
 CHECK(gowithme_journal_scan_ends(db, &next));
 CHECK(next.rewound == 40 && next.from == 30 && next.n_found == 1 && next.last_row == 31);
 CHECK(next.found[0].s.seconds == 5220 && !strcmp(next.found[0].s.title_id, "PPSA38500"));
 CHECK_STR(next.last_id, "new-31");

 /* The same, but more rows came after the End than were deleted: the mark's
  * rowid holds another row now. */
 sqlite3_exec(db, "DELETE FROM tbl_log WHERE rowid > 30", NULL,NULL,NULL);
 ROW(31, "ApplicationSessionEnd", "2026-12-15T20:27:00.00Z", gta_end, "new-31");
 for(int i = 32; i <= 45; i++)
 {
   char t[32], rec[16];
   snprintf(t, sizeof(t), "2026-12-15T20:%02d:00.00Z", i);
   snprintf(rec, sizeof(rec), "new-%d", i);
   ROW(i, "TelemetryDropped", t, "{}", rec);
 }
 memset(&next, 0, sizeof(next)); next.offset_known = 1; next.from = r.last_row;
 snprintf(next.from_id, sizeof(next.from_id), "%s", r.last_id);
 snprintf(next.from_time, sizeof(next.from_time), "%s", r.last_time);
 CHECK(gowithme_journal_scan_ends(db, &next));
 CHECK(next.rewound == 40 && next.from == 30 && next.n_found == 1 && next.last_row == 45);

 /* Nothing deleted: the mark stays and reads on. */
 gowithme_jread_t again = {0}; again.offset_known = 1; again.from = next.last_row;
 snprintf(again.from_id, sizeof(again.from_id), "%s", next.last_id);
 snprintf(again.from_time, sizeof(again.from_time), "%s", next.last_time);
 CHECK(gowithme_journal_scan_ends(db, &again));
 CHECK(!again.rewound && again.from == 45 && again.n_found == 0 && again.last_row == 45);

 /* A mark saved by an older version has no time: rows below it may never
  * have been read, so reading goes back 12 hours from the newest row, whether
  * or not a row stands on it. */
 memset(&again, 0, sizeof(again)); again.offset_known = 1; again.from = 44;
 CHECK(gowithme_journal_scan_ends(db, &again));
 CHECK(again.rewound == 44 && again.from == 0 && again.n_found == 1 && again.last_row == 45);
 CHECK_STR(again.last_id, "new-45");
 memset(&again, 0, sizeof(again)); again.offset_known = 1; again.from = 115840;
 CHECK(gowithme_journal_scan_ends(db, &again));
 CHECK(again.rewound == 115840 && again.from == 0 && again.n_found == 1);
 ROW(46, "TelemetryDropped", "2026-12-16T09:00:00.00Z", "{}", "new-46");
 memset(&again, 0, sizeof(again)); again.offset_known = 1; again.from = 115840;
 CHECK(gowithme_journal_scan_ends(db, &again));
 CHECK(again.rewound == 115840 && again.from == 45 && again.n_found == 0 && again.last_row == 46);

 /* The search by time steps over gaps between rowids. */
 CHECK(gowithme_journal_row_before(db, 45, "2026-12-15T19:30:30.00Z") == 30);
 CHECK(gowithme_journal_row_before(db, 45, "2026-12-15T20:27:00.00Z") == 31);
 CHECK(gowithme_journal_row_before(db, 45, "2026-12-15T18:00:00.00Z") == 0);
 CHECK(gowithme_journal_row_before(db, 1000, "2026-12-16T00:00:00.00Z") == 45);
 sqlite3_exec(db, "DELETE FROM tbl_log WHERE rowid % 3 = 0", NULL,NULL,NULL);
 CHECK(gowithme_journal_row_before(db, 45, "2026-12-15T19:30:30.00Z") == 29);
 CHECK(gowithme_journal_row_before(db, 30, "2026-12-15T19:20:00.00Z") == 20);
 sqlite3_close(db);

 /* Where the last two minutes hold more rows than a window, a pass that goes
  * back still ends past the mark it went back from. */
 db = NULL; sqlite3_open(":memory:", &db);
 sqlite3_exec(db, "CREATE TABLE tbl_log(event_id TEXT,created_date TEXT,updated_date TEXT,log TEXT,log_header TEXT,record_id TEXT,"
   "user_id0 INTEGER DEFAULT -1,user_id1 INTEGER DEFAULT -1,user_id2 INTEGER DEFAULT -1,user_id3 INTEGER DEFAULT -1)", NULL,NULL,NULL);
 sqlite3_exec(db, "BEGIN", NULL,NULL,NULL);
 for(int i = 1; i <= 1500; i++)
 {
   char t[32], rec[16];
   snprintf(t, sizeof(t), "2026-12-15T19:%02d:%02d.%02dZ", i / 600, i / 10 % 60, i % 10 * 10);
   snprintf(rec, sizeof(rec), "r-%d", i);
   ROW(i, "TelemetryDropped", t, "{}", rec);
 }
 sqlite3_exec(db, "COMMIT", NULL,NULL,NULL);
 memset(&again, 0, sizeof(again)); again.offset_known = 1; again.from = 1200;
 snprintf(again.from_id, sizeof(again.from_id), "gone");
 snprintf(again.from_time, sizeof(again.from_time), "2026-12-15T19:02:00.00Z");
 CHECK(gowithme_journal_scan_ends(db, &again));
 CHECK(again.rewound == 1200 && again.from == 0 && again.last_row == 1500 && !again.more);
 sqlite3_close(db);
 #undef ROW

 /* Played or left, from Start and End rows; who a session belongs to. Rows
  * shaped like the console's: Mira (0x12e6f46c) starts Burnout, Fire signs
  * in on a second controller and the journal names nobody else. */
 db = NULL; sqlite3_open(":memory:", &db);
 sqlite3_exec(db, "CREATE TABLE tbl_log(user_id0 INTEGER,user_id1 INTEGER DEFAULT -1,user_id2 INTEGER DEFAULT -1,user_id3 INTEGER DEFAULT -1,created_date TEXT,updated_date TEXT,log TEXT,log_header TEXT,event_id TEXT)", NULL,NULL,NULL);
 const char *start_burnout = "INSERT INTO tbl_log(rowid,user_id0,created_date,log,log_header,event_id) VALUES(20,317125740,'2026-11-26T17:48:29.00Z',"
   "'{\"appCategoryType\":\"ps5_native_game\",\"appTitleId\":\"PPSA92006\",\"appSessionId\":\"63931312109000000\"}',"
   "'{\"localUserIds\":[\"12e6f46c\"]}','ApplicationSessionStart')";
 sqlite3_exec(db, start_burnout, NULL,NULL,NULL);
 sqlite3_exec(db, "INSERT INTO tbl_log(rowid,user_id0,created_date,log,event_id) VALUES(21,317125739,'2026-11-26T17:48:50.00Z','{\"isGuestUser\":false}','ConsoleLogin')", NULL,NULL,NULL);
 memset(&r, 0, sizeof(r)); r.from = 15; r.offset_known = 1;
 CHECK(gowithme_journal_scan_ends(db, &r));
 int users[GOWITHME_PLAYERS_MAX], n_users;
 CHECK(gowithme_jfg_playing(&r.jfg, "PPSA92006", users, &n_users) == 1 && n_users == 1 && users[0] == 317125740);
 sqlite3_exec(db, "INSERT INTO tbl_log(rowid,user_id0,created_date,log,log_header,event_id) VALUES(30,317125740,'2026-11-26T18:05:00.00Z',"
   "'{\"appCategoryType\":\"ps5_native_game\",\"appTitleId\":\"PPSA92006\",\"appSessionId\":\"63931312109000000\",\"totalFgTime\":991,\"sessionEndReason\":\"suspend\"}',"
   "'{\"localUserIds\":[\"12e6f46c\"]}','ApplicationSessionEnd')", NULL,NULL,NULL);
 #define READ_ON(x) do { (x).from = (x).last_row; (x).n_found = 0; (x).rewound = 0; \
   snprintf((x).from_id, sizeof((x).from_id), "%s", (x).last_id); \
   snprintf((x).from_time, sizeof((x).from_time), "%s", (x).last_time); } while(0)
 READ_ON(r);
 CHECK(gowithme_journal_scan_ends(db, &r));
 CHECK(gowithme_jfg_playing(&r.jfg, "PPSA92006", users, &n_users) == 0);
 CHECK(r.n_found == 1 && r.found[0].uid == 317125740);

 /* The session ends with a row per profile signed in, each a session of
  * its own, whatever the controller said (Remote Play counts 0). */
 sqlite3_exec(db, "INSERT INTO tbl_log(rowid,user_id0,created_date,log,log_header,event_id) VALUES(40,317125739,'2026-11-26T18:30:00.00Z',"
   "'{\"appCategoryType\":\"ps5_native_game\",\"appTitleId\":\"PPSA92006\",\"appSessionId\":\"63931314000000000\",\"totalFgTime\":324,\"userControllerActiveTime\":0}',"
   "'{\"localUserIds\":[\"12e6f46b\"]}','ApplicationSessionEnd')", NULL,NULL,NULL);
 sqlite3_exec(db, "INSERT INTO tbl_log(rowid,user_id0,created_date,log,log_header,event_id) VALUES(41,317125740,'2026-11-26T18:30:00.00Z',"
   "'{\"appCategoryType\":\"ps5_native_game\",\"appTitleId\":\"PPSA92006\",\"appSessionId\":\"63931314000000000\",\"totalFgTime\":324,\"userControllerActiveTime\":321}',"
   "'{\"localUserIds\":[\"12e6f46c\"]}','ApplicationSessionEnd')", NULL,NULL,NULL);
 READ_ON(r);
 CHECK(gowithme_journal_scan_ends(db, &r));
 CHECK(!r.rewound && r.n_found == 2 && r.found[0].uid == 317125739 && r.found[1].uid == 317125740);

 /* A copy started later looks back once: left, so the loaded game is not
  * played; a game the journal never saw is unknown. */
 gowithme_jread_t fresh; memset(&fresh, 0, sizeof(fresh)); fresh.last_row = 30;
 CHECK(gowithme_journal_look_back(db, &fresh, "PPSA92006"));
 CHECK(gowithme_jfg_playing(&fresh.jfg, "PPSA92006", users, &n_users) == 0);
 CHECK(gowithme_journal_look_back(db, &fresh, "PPSA99306"));
 CHECK(gowithme_jfg_playing(&fresh.jfg, "PPSA99306", users, &n_users) == -1);
 fresh.last_row = 25;
 memset(&fresh.jfg, 0, sizeof(fresh.jfg));
 CHECK(gowithme_journal_look_back(db, &fresh, "PPSA92006"));
 CHECK(gowithme_jfg_playing(&fresh.jfg, "PPSA92006", users, &n_users) == 1);

 /* Mira's journal session covers her poll session, not Fire's. */
 int64_t js, je;
 gowithme_iso_to_unix("2026-11-26T17:49:00Z", &js); gowithme_iso_to_unix("2026-11-26T18:04:00Z", &je);
 CHECK(gowithme_journal_covers(db, "PPSA92006", 317125740, js, je) == 1);
 CHECK(gowithme_journal_covers(db, "PPSA92006", 317125739, js, je) == 0);
 CHECK(gowithme_journal_covers(db, "PPSA92006", -1, js, je) == 1);

 /* What the journal does not count: a media app, and a game in the
  * foreground for seconds. */
 sqlite3_exec(db, "INSERT INTO tbl_log(rowid,user_id0,created_date,log,event_id) VALUES(50,317125739,'2026-11-26T19:00:00.00Z',"
   "'{\"appCategoryType\":\"ps5_native_media_app\",\"appTitleId\":\"PPSA01650\",\"appSessionId\":\"63931315200000000\",\"totalFgTime\":1200}',"
   "'ApplicationSessionEnd')", NULL,NULL,NULL);
 sqlite3_exec(db, "INSERT INTO tbl_log(rowid,user_id0,created_date,log,event_id) VALUES(51,317125739,'2026-11-26T19:30:00.00Z',"
   "'{\"appCategoryType\":\"ps5_native_game\",\"appTitleId\":\"PPSA99306\",\"appSessionId\":\"63931316400000000\",\"totalFgTime\":5}',"
   "'ApplicationSessionEnd')", NULL,NULL,NULL);
 gowithme_iso_to_unix("2026-11-26T18:40:00Z", &js); gowithme_iso_to_unix("2026-11-26T19:00:00Z", &je);
 CHECK(gowithme_journal_covers(db, "PPSA01650", -1, js, je) == 2);
 gowithme_iso_to_unix("2026-11-26T19:00:00Z", &js); gowithme_iso_to_unix("2026-11-26T19:30:00Z", &je);
 CHECK(gowithme_journal_covers(db, "PPSA99306", 317125739, js, je) == 3);

 /* A game played for two hours, then started again for seconds: the short
  * session does not drop the poll session while the long one's End is gone,
  * and does not hide that End when it is there. */
 sqlite3_exec(db, "INSERT INTO tbl_log(rowid,user_id0,created_date,log,event_id) VALUES(60,317125739,'2026-11-26T20:00:00.00Z',"
   "'{\"appCategoryType\":\"ps5_native_game\",\"appTitleId\":\"PPSA77001\",\"appSessionId\":\"63931320000000000\"}',"
   "'ApplicationSessionStart')", NULL,NULL,NULL);
 sqlite3_exec(db, "INSERT INTO tbl_log(rowid,user_id0,created_date,log,event_id) VALUES(62,317125739,'2026-11-26T21:58:25.00Z',"
   "'{\"appCategoryType\":\"ps5_native_game\",\"appTitleId\":\"PPSA77001\",\"appSessionId\":\"63931327105000000\"}',"
   "'ApplicationSessionStart')", NULL,NULL,NULL);
 sqlite3_exec(db, "INSERT INTO tbl_log(rowid,user_id0,created_date,log,event_id) VALUES(63,317125739,'2026-11-26T21:58:30.00Z',"
   "'{\"appCategoryType\":\"ps5_native_game\",\"appTitleId\":\"PPSA77001\",\"appSessionId\":\"63931327105000000\",\"totalFgTime\":5}',"
   "'ApplicationSessionEnd')", NULL,NULL,NULL);
 gowithme_iso_to_unix("2026-11-26T20:00:10Z", &js); gowithme_iso_to_unix("2026-11-26T21:59:00Z", &je);
 CHECK(gowithme_journal_covers(db, "PPSA77001", -1, js, je) == 1);
 gowithme_iso_to_unix("2026-11-26T21:58:20Z", &js);
 CHECK(gowithme_journal_covers(db, "PPSA77001", -1, js, je) == 3);
 sqlite3_exec(db, "INSERT INTO tbl_log(rowid,user_id0,created_date,log,event_id) VALUES(61,317125739,'2026-11-26T21:57:00.00Z',"
   "'{\"appCategoryType\":\"ps5_native_game\",\"appTitleId\":\"PPSA77001\",\"appSessionId\":\"63931320000000000\",\"totalFgTime\":7000}',"
   "'ApplicationSessionEnd')", NULL,NULL,NULL);
 gowithme_iso_to_unix("2026-11-26T20:00:10Z", &js);
 CHECK(gowithme_journal_covers(db, "PPSA77001", -1, js, je) == 1);
 sqlite3_close(db);

 gowithme_state_t state = {0}, loaded;
 state.journal_last_row = 12345;
 snprintf(state.journal_epoch, sizeof(state.journal_epoch), "2026-10-10T10:51:14.00Z");
 gowithme_state_save(&state); gowithme_state_load(&loaded);
 CHECK(loaded.journal_last_row == 12345);
 CHECK_STR(loaded.journal_epoch, state.journal_epoch);
 CHECK(!loaded.journal_last_id[0] && !loaded.journal_last_time[0]);
 snprintf(state.journal_last_id, sizeof(state.journal_last_id), "0b6f2c3e-8d41-4f7a-9c55-2e1d7a6b9f30");
 snprintf(state.journal_last_time, sizeof(state.journal_last_time), "2026-12-15T19:40:00.00Z");
 gowithme_state_save(&state); gowithme_state_load(&loaded);
 CHECK_STR(loaded.journal_last_id, state.journal_last_id);
 CHECK_STR(loaded.journal_last_time, state.journal_last_time);

 /* What becomes of a poll session: the journal's own copy was queued, the
  * title is no game, or it was in the foreground for seconds: dropped. Shown
  * by the journal but never read from it: sent after the wait, and the
  * journal's copy, should it come, is skipped. */
 {
   const char *titles[] = { "PPSA38500", "PPSA01650", "PPSA99306", "PPSA90505" };
   int64_t s0, e0;
   char pl[GOWITHME_RECORD_MAX];
   gowithme_iso_to_unix("2026-12-15T12:00:00Z", &s0); gowithme_iso_to_unix("2026-12-15T13:30:00Z", &e0);
   FILE *pf = fopen(GOWITHME_PENDING_FILE, "w");
   for(int k = 0; k < 4; k++)
   {
     size_t n = gowithme_build_session(pl, sizeof(pl)-1, "Player", titles[k], titles[k],
       "2026-12-15T12:00:00Z", "2026-12-15T13:30:00Z", 5400);
     pl[n++] = '\n';
     fwrite(pl, 1, n, pf);
   }
   fclose(pf);
   gowithme_spans_add(&gowithme_journal_spans, "PPSA38500", "Player", s0 + 40, e0 + 40);
   signed char cov[GOWITHME_PENDING_LINES] = { 1, 2, 3, 1 };
   CHECK(gowithme_pending_settle(cov, 1, e0 + 60) == 0);
   CHECK(gowithme_queue_read(GOWITHME_PENDING_FILE, pl, sizeof(pl)) > 0 && strstr(pl, "PPSA90505") && !strstr(pl, "PPSA38500"));
   signed char cov2[GOWITHME_PENDING_LINES] = { 1 };
   CHECK(gowithme_pending_settle(cov2, 1, e0 + GOWITHME_PENDING_WAIT_SEC) == 1);
   CHECK(gowithme_file_size(GOWITHME_PENDING_FILE) <= 0);
   CHECK(gowithme_queue_read(GOWITHME_SESSION_QUEUE, pl, sizeof(pl)) > 0 && strstr(pl, "PPSA90505"));
   gowithme_spans_t polled = {0}, journaled = {0};
   gowithme_spans_load(&polled, GOWITHME_POLLED_FILE);
   CHECK(polled.n == 1 && gowithme_spans_hit(&polled, "PPSA90505", "Player", s0 + 30, e0 + 30));
   gowithme_spans_save(&gowithme_journal_spans, GOWITHME_JOURNALED_FILE);
   gowithme_spans_load(&journaled, GOWITHME_JOURNALED_FILE);
   CHECK(journaled.n == 1 && gowithme_spans_hit(&journaled, "PPSA38500", "Player", s0, e0));
   CHECK(!gowithme_spans_hit(&journaled, "PPSA38500", "Mira", s0, e0));
   unlink(GOWITHME_SESSION_QUEUE); unlink(GOWITHME_POLLED_FILE); unlink(GOWITHME_JOURNALED_FILE);
 }

 /* Passes that go back over rows read an End again: it is queued once. Where
  * telemetry flows that is most passes, so only the first such pass of a
  * run, or one from a mark with no time, is logged. */
 {
   gowithme_state_t st = {0};
   gowithme_jread_t p = {0};
   char q[4096];
   p.offset_known = 1; p.n_found = 1; p.last_row = 31;
   p.found[0].row = 31; p.found[0].uid = 317125739;
   snprintf(p.epoch, sizeof(p.epoch), "2026-10-10T10:51:14.00Z");
   snprintf(p.found[0].s.title_id, sizeof(p.found[0].s.title_id), "PPSA92006");
   snprintf(p.found[0].s.app_session_id, sizeof(p.found[0].s.app_session_id), "63932990000000000");
   gowithme_iso_to_unix("2026-12-15T12:00:00Z", &p.found[0].s.start);
   gowithme_iso_to_unix("2026-12-15T12:30:00Z", &p.found[0].s.end);
   p.found[0].s.seconds = 1800;
   CHECK(gowithme_journal_commit(&st, "Player", &p) == 1);

   snprintf(p.from_time, sizeof(p.from_time), "2026-12-15T12:31:00.00Z");
   p.rewound = 40; log_lines = 0;
   CHECK(gowithme_journal_commit(&st, "Player", &p) == 0);
   CHECK(log_lines == 1 && strstr(log_last, "row 40 was deleted or replaced") && strstr(log_last, "status.txt"));
   log_lines = 0;
   CHECK(gowithme_journal_commit(&st, "Player", &p) == 0);
   CHECK(log_lines == 0 && gowithme_journal_rewinds == 2);
   p.from_time[0] = 0;
   CHECK(gowithme_journal_commit(&st, "Player", &p) == 0);
   CHECK(log_lines == 1 && !strstr(log_last, "status.txt"));
   size_t n = gowithme_queue_read(GOWITHME_SESSION_QUEUE, q, sizeof(q) - 1);
   q[n] = 0;
   const char *first = strstr(q, "63932990000000000");
   CHECK(first && !strstr(first + 1, "63932990000000000"));

   /* The next session of the same game has its own appSessionId. */
   snprintf(p.found[0].s.app_session_id, sizeof(p.found[0].s.app_session_id), "63932992000000000");
   CHECK(gowithme_journal_commit(&st, "Player", &p) == 1);

   /* An End without an appSessionId is known by its row: queued once too. */
   p.found[0].s.app_session_id[0] = 0;
   snprintf(p.found[0].s.title_id, sizeof(p.found[0].s.title_id), "PPSA92007");
   CHECK(gowithme_journal_commit(&st, "Player", &p) == 1);
   CHECK(gowithme_journal_commit(&st, "Player", &p) == 0);
   unlink(GOWITHME_SESSION_QUEUE); unlink(GOWITHME_JOURNALED_FILE); unlink(GOWITHME_STATE_FILE);
 }

 char line[GOWITHME_RECORD_MAX];
 size_t len = gowithme_build_session(line,sizeof(line)-1,"Player","CUSA03980","BioShock",
   "2026-10-28T00:00:00Z","2026-10-28T00:01:00Z",60);
 line[len++]='\n';
 FILE *f=fopen(GOWITHME_PENDING_FILE,"w");
 while(ftell(f)+(long)len <= GOWITHME_QUEUE_MAX_BYTES) fwrite(line,1,len,f);
 long before=ftell(f); fclose(f);
 int64_t end; gowithme_iso_to_unix("2026-10-28T00:01:00Z",&end);
 CHECK(gowithme_pending_settle(NULL,1,end+10) == 0);
 CHECK(gowithme_file_size(GOWITHME_PENDING_FILE) == before);
 unlink(GOWITHME_PENDING_FILE); unlink(GOWITHME_STATE_FILE);
 CHECK(chdir("/") == 0); rmdir(dir);
 return gowithme_report("journal IO");
}
