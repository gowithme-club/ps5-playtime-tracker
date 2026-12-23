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

 /* When a game was not being played, from the same rows: before the first
  * session of the day nobody knows, between two of them it was not, and after
  * the last End it was not either. */
 #define T(clock) (gowithme_iso_to_unix("2026-11-26T" clock "Z", &t_), t_)
 #define IDLE(id, a, b) do { memset(&r.idle, 0, sizeof(r.idle)); r.offset = 0; \
   CHECK(gowithme_journal_idle(db, &r, id, T(a), T(b))); } while(0)
 #define IS_IDLE(id, a, b) (left_s = T(a), left_e = T(b), gowithme_spans_left(&r.idle, id, "Fire", &left_s, &left_e) == 0)
 int64_t t_, left_s, left_e;
 IDLE("PPSA92006", "17:49:00", "18:40:00");
 CHECK(r.idle.n == 2 && IS_IDLE("PPSA92006", "18:05:00", "18:20:00") && IS_IDLE("PPSA92006", "18:30:00", "18:40:00"));
 CHECK(!IS_IDLE("PPSA92006", "17:49:00", "17:49:10") && !IS_IDLE("PPSA92006", "18:20:00", "18:30:00"));
 IDLE("PPSA92006", "18:06:00", "18:10:00");
 CHECK(IS_IDLE("PPSA92006", "18:06:00", "18:10:00"));
 IDLE("PPSA92006", "18:21:00", "18:29:00");
 CHECK(r.idle.n == 0);
 IDLE("PPSA92006", "17:40:00", "17:50:00");
 CHECK(r.idle.n == 0);

 /* It is kept in system time. */
 r.offset = 60; memset(&r.idle, 0, sizeof(r.idle));
 CHECK(gowithme_journal_idle(db, &r, "PPSA92006", T("18:06:00"), T("18:10:00")));
 CHECK(r.idle.n == 1 && r.idle.s[0].start == T("18:04:00") && r.idle.s[0].end == T("18:09:00"));

 /* Nor is a media app played, or a game that was in the foreground for
  * seconds. */
 sqlite3_exec(db, "INSERT INTO tbl_log(rowid,user_id0,created_date,log,event_id) VALUES(50,317125739,'2026-11-26T19:00:00.00Z',"
   "'{\"appCategoryType\":\"ps5_native_media_app\",\"appTitleId\":\"PPSA01650\",\"appSessionId\":\"63931315200000000\",\"totalFgTime\":1200}',"
   "'ApplicationSessionEnd')", NULL,NULL,NULL);
 sqlite3_exec(db, "INSERT INTO tbl_log(rowid,user_id0,created_date,log,event_id) VALUES(51,317125739,'2026-11-26T19:30:00.00Z',"
   "'{\"appCategoryType\":\"ps5_native_game\",\"appTitleId\":\"PPSA99306\",\"appSessionId\":\"63931316400000000\",\"totalFgTime\":5}',"
   "'ApplicationSessionEnd')", NULL,NULL,NULL);
 IDLE("PPSA01650", "18:40:00", "19:00:00");
 CHECK(IS_IDLE("PPSA01650", "18:40:00", "19:00:00"));
 IDLE("PPSA99306", "19:00:10", "19:30:10");
 CHECK(IS_IDLE("PPSA99306", "19:00:10", "19:30:10"));

 /* A game played for two hours, then started again for seconds. While the
  * long session has no End, by a power cut or because the row was deleted,
  * it was played up to the next Start. */
 sqlite3_exec(db, "INSERT INTO tbl_log(rowid,user_id0,created_date,log,event_id) VALUES(60,317125739,'2026-11-26T20:00:00.00Z',"
   "'{\"appCategoryType\":\"ps5_native_game\",\"appTitleId\":\"PPSA77001\",\"appSessionId\":\"63931320000000000\"}',"
   "'ApplicationSessionStart')", NULL,NULL,NULL);
 IDLE("PPSA77001", "20:00:10", "21:58:40");
 CHECK(r.idle.n == 0);
 sqlite3_exec(db, "INSERT INTO tbl_log(rowid,user_id0,created_date,log,event_id) VALUES(62,317125739,'2026-11-26T21:58:25.00Z',"
   "'{\"appCategoryType\":\"ps5_native_game\",\"appTitleId\":\"PPSA77001\",\"appSessionId\":\"63931327105000000\"}',"
   "'ApplicationSessionStart')", NULL,NULL,NULL);
 sqlite3_exec(db, "INSERT INTO tbl_log(rowid,user_id0,created_date,log,event_id) VALUES(63,317125739,'2026-11-26T21:58:30.00Z',"
   "'{\"appCategoryType\":\"ps5_native_game\",\"appTitleId\":\"PPSA77001\",\"appSessionId\":\"63931327105000000\",\"totalFgTime\":5}',"
   "'ApplicationSessionEnd')", NULL,NULL,NULL);
 IDLE("PPSA77001", "20:00:10", "21:59:00");
 CHECK(IS_IDLE("PPSA77001", "21:58:25", "21:59:00") && !IS_IDLE("PPSA77001", "20:00:10", "21:58:25"));
 CHECK(left_e - left_s == 7095);
 sqlite3_exec(db, "INSERT INTO tbl_log(rowid,user_id0,created_date,log,event_id) VALUES(61,317125739,'2026-11-26T21:57:00.00Z',"
   "'{\"appCategoryType\":\"ps5_native_game\",\"appTitleId\":\"PPSA77001\",\"appSessionId\":\"63931320000000000\",\"totalFgTime\":7000}',"
   "'ApplicationSessionEnd')", NULL,NULL,NULL);
 IDLE("PPSA77001", "20:00:10", "21:59:00");
 CHECK(IS_IDLE("PPSA77001", "21:57:00", "21:59:00"));
 sqlite3_close(db);

 /* A poll session waits while the session it is part of may go on. */
 {
   gowithme_jfg_t jfg = {0};
   int64_t end = T("20:30:00"), now = end + 3600, off = 100;
   int one[1] = { 1 };
   CHECK(!gowithme_journal_goes_on(&jfg, off, NULL, "PPSA77001", end, now));
   CHECK(!gowithme_journal_goes_on(&jfg, off, "PPSA92006", "PPSA77001", end, now));
   CHECK(gowithme_journal_goes_on(&jfg, off, "PPSA77001", "PPSA77001", end, now));      /* no word of the journal yet */
   gowithme_jfg_start(&jfg, "PPSA77001", "63931320000000000", one, 1, 0);
   CHECK(gowithme_journal_goes_on(&jfg, off, "PPSA77001", "PPSA77001", end, now));
   CHECK(!gowithme_journal_goes_on(&jfg, off, "PPSA77001", "PPSA77001", end, end + GOWITHME_JFG_LOOKBACK_SEC));
   CHECK(!gowithme_journal_goes_on(&jfg, off, "PPSA77001", "PPSA77001", T("19:58:20"), now));   /* it is a later one */
   gowithme_jfg_end(&jfg, "PPSA77001", "63931320000000000");
   CHECK(!gowithme_journal_goes_on(&jfg, off, "PPSA77001", "PPSA77001", end, now));
 }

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

 /* What becomes of a poll session: queued from the journal, it is dropped at
  * once; the others wait. Then what the journal has not brought is queued, a
  * line for each piece, less the time the game was not being played. */
 {
   const char *titles[] = { "PPSA38500", "PPSA01650", "PPSA90505", "PPSA99306" };
   int64_t s0, e0;
   char pl[4096];
   size_t n;
   gowithme_iso_to_unix("2026-12-15T12:00:00Z", &s0); gowithme_iso_to_unix("2026-12-15T13:30:00Z", &e0);
   #define PEND(count) do { FILE *pf = fopen(GOWITHME_PENDING_FILE, "w"); \
     for(int k = 0; k < (count); k++) \
     { \
       n = gowithme_build_session(pl, sizeof(pl) - 1, "Player", titles[k], "A Game", \
         "2026-12-15T12:00:00Z", "2026-12-15T13:30:00Z", 5400); \
       pl[n++] = '\n'; \
       fwrite(pl, 1, n, pf); \
     } \
     fclose(pf); } while(0)
   #define HOLDS(path) (n = gowithme_queue_read(path, pl, sizeof(pl) - 1), pl[n] = 0, pl)
   gowithme_spans_t none = {0}, no_play = {0}, polled = {0}, journaled = {0};
   int64_t due = e0 + GOWITHME_PENDING_WAIT_SEC;
   PEND(4);
   gowithme_spans_add(&gowithme_journal_spans, "PPSA38500", "Player", s0 + 40, e0 + 40);
   gowithme_spans_add(&no_play, "PPSA01650", "", s0 - 600, e0 + 600);
   gowithme_spans_add(&no_play, "PPSA99306", "", s0 + 1800, s0 + 2400);
   gowithme_spans_add(&no_play, "PPSA99306", "", s0 + 5340, e0);
   CHECK(gowithme_pending_settle(&no_play, NULL, 1, due - 1) == 0);
   HOLDS(GOWITHME_PENDING_FILE);
   CHECK(!strstr(pl, "PPSA38500") && strstr(pl, "PPSA01650") && strstr(pl, "PPSA90505") && strstr(pl, "PPSA99306"));

   /* The journal has no answer, or the session may go on: it still waits. */
   CHECK(gowithme_pending_settle(NULL, NULL, 1, due) == 0);
   PEND(1); titles[0] = "PPSA90505"; PEND(1);
   CHECK(gowithme_pending_settle(&none, "PPSA90505", 1, due) == 0 && strstr(HOLDS(GOWITHME_PENDING_FILE), "PPSA90505"));
   CHECK(gowithme_file_size(GOWITHME_SESSION_QUEUE) <= 0);

   titles[0] = "PPSA38500"; PEND(4);
   CHECK(gowithme_pending_settle(&no_play, NULL, 1, due) == 2);
   CHECK(gowithme_file_size(GOWITHME_PENDING_FILE) <= 0);
   HOLDS(GOWITHME_SESSION_QUEUE);
   CHECK(!strstr(pl, "PPSA38500") && !strstr(pl, "PPSA01650") && strstr(pl, "PPSA90505"));
   CHECK(strstr(pl, "\"startedAt\":\"2026-12-15T12:00:00Z\",\"endedAt\":\"2026-12-15T13:30:00Z\",\"seconds\":5400"));
   CHECK(strstr(pl, "\"title\":\"A Game\",\"platform\":\"ps5-cfw\",\"startedAt\":\"2026-12-15T12:00:00Z\",\"endedAt\":\"2026-12-15T12:30:00Z\",\"seconds\":1800"));
   CHECK(strstr(pl, "\"startedAt\":\"2026-12-15T12:40:00Z\",\"endedAt\":\"2026-12-15T13:29:00Z\",\"seconds\":2940"));
   gowithme_spans_load(&polled, GOWITHME_POLLED_FILE);
   CHECK(polled.n == 3);

   /* Saved with whose it was. */
   gowithme_spans_save(&gowithme_journal_spans, GOWITHME_JOURNALED_FILE);
   gowithme_spans_load(&journaled, GOWITHME_JOURNALED_FILE);
   int64_t a = s0 + 40, b = e0;
   CHECK(journaled.n == 1 && gowithme_spans_left(&journaled, "PPSA38500", "Player", &a, &b) == 0);
   a = s0 + 40; b = e0;
   CHECK(gowithme_spans_left(&journaled, "PPSA38500", "Mira", &a, &b) == b - a && b > a);
   unlink(GOWITHME_SESSION_QUEUE); unlink(GOWITHME_POLLED_FILE); unlink(GOWITHME_JOURNALED_FILE);

   /* An unreadable journal is waited for half an hour, and the first polls
    * after a night switched off do not count as that. A session that may go
    * on is not given up on. */
   titles[0] = "PPSA90505"; PEND(1);
   gowithme_journal_seen.fails = GOWITHME_PENDING_GIVE_UP_POLLS - 1;
   CHECK(gowithme_pending_settle(NULL, NULL, 1, e0 + 9 * 3600) == 0);
   gowithme_journal_seen.fails = GOWITHME_PENDING_GIVE_UP_POLLS;
   CHECK(gowithme_pending_settle(NULL, NULL, 1, e0 + GOWITHME_PENDING_GIVE_UP_SEC - 1) == 0);
   CHECK(gowithme_pending_settle(NULL, "PPSA90505", 1, e0 + GOWITHME_PENDING_GIVE_UP_SEC) == 0);
   CHECK(gowithme_pending_settle(NULL, NULL, 1, e0 + GOWITHME_PENDING_GIVE_UP_SEC) == 1);
   gowithme_journal_seen.fails = 0;

   /* No journal on this console: nothing to wait for. */
   PEND(1);
   CHECK(gowithme_pending_settle(NULL, "PPSA90505", 0, e0 + 10) == 1);
   unlink(GOWITHME_SESSION_QUEUE); unlink(GOWITHME_POLLED_FILE);
   memset(&gowithme_live_spans, 0, sizeof(gowithme_live_spans));
   memset(&gowithme_journal_spans, 0, sizeof(gowithme_journal_spans));
   #undef PEND
 }

 /* Passes that go back over rows read an End again: it is queued once. Where
  * telemetry flows that is most passes, so only the first such pass of a
  * run, or one from a mark with no time, is logged. */
 {
   gowithme_state_t st = {0};
   gowithme_jread_t p = {0};
   char q[4096];
   p.offset_known = 1; p.offsets.n = 2; p.n_found = 1; p.last_row = 31;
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
   unlink(GOWITHME_SESSION_QUEUE);

   /* What the poll sent of a session already: the rest of it goes out, with
    * its share of the time in the foreground, unless little is left. */
   int64_t from = p.found[0].s.start + 86400;
   p.found[0].s.start = from; p.found[0].s.end = from + 4000; p.found[0].s.seconds = 3000;
   snprintf(p.found[0].s.app_session_id, sizeof(p.found[0].s.app_session_id), "63933076400000000");
   gowithme_spans_add(&gowithme_live_spans, "PPSA92007", "Player", from + 5, from + 1000);
   CHECK(gowithme_journal_commit(&st, "Player", &p) == 1);
   q[gowithme_queue_read(GOWITHME_SESSION_QUEUE, q, sizeof(q) - 1)] = 0;
   CHECK(strstr(q, "\"startedAt\":\"2026-12-16T12:16:40Z\",\"endedAt\":\"2026-12-16T13:06:40Z\",\"seconds\":2250") && strstr(q, "63933076400000000"));
   unlink(GOWITHME_SESSION_QUEUE);
   p.found[0].s.start += 86400; p.found[0].s.end += 86400;
   snprintf(p.found[0].s.app_session_id, sizeof(p.found[0].s.app_session_id), "63933162800000000");
   gowithme_spans_add(&gowithme_live_spans, "PPSA92007", "Player", p.found[0].s.start + 8, p.found[0].s.end - 90);
   CHECK(gowithme_journal_commit(&st, "Player", &p) == 0 && strstr(log_last, "already sent from the poll"));

   /* With one reading of its clock the journal dates nothing: the mark stays
    * for the rows to be read again. A database made anew has no old mark. */
   gowithme_state_t before = st;
   p.found[0].s.start += 86400; p.found[0].s.end += 86400; p.last_row = 90;
   snprintf(p.found[0].s.app_session_id, sizeof(p.found[0].s.app_session_id), "63933249200000000");
   p.offsets.n = 1;
   CHECK(gowithme_journal_commit(&st, "Player", &p) == 0 && !gowithme_journal_dated && !memcmp(&before, &st, sizeof(st)));
   p.recreated = 1; snprintf(p.epoch, sizeof(p.epoch), "2026-12-18T09:00:00.00Z");
   CHECK(gowithme_journal_commit(&st, "Player", &p) == 0 && st.journal_last_row == 0 && !strcmp(st.journal_epoch, p.epoch));
   p.recreated = 0; p.offsets.n = 2;
   CHECK(gowithme_journal_commit(&st, "Player", &p) == 1 && gowithme_journal_dated && st.journal_last_row == 90);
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
 CHECK(gowithme_pending_settle(NULL,NULL,1,end+10) == 0);
 CHECK(gowithme_file_size(GOWITHME_PENDING_FILE) == before);
 unlink(GOWITHME_PENDING_FILE); unlink(GOWITHME_STATE_FILE);
 CHECK(chdir("/") == 0); rmdir(dir);
 return gowithme_report("journal IO");
}
