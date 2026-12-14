/* The console's play-time counters: rows of app.db into a request body. */

#include "check.h"
#include "playtime.h"

static void sql(sqlite3 *db, const char *text)
{
	char *err = NULL;
	if(sqlite3_exec(db, text, NULL, NULL, &err) != SQLITE_OK)
	{
		fprintf(stderr, "sql: %s\n", err);
		gowithme_failures++;
	}
}

int main(void)
{
	static gowithme_playtime_t rows[8];
	static char body[4096];
	char tables[4][32];
	sqlite3 *db = NULL;
	int uid = 0, n = 0, from = 0;

	CHECK(gowithme_playtime_table_uid("tbl_iconinfo_0317125739", &uid) && (unsigned)uid == 0x12e6f46bu);
	CHECK(!gowithme_playtime_table_uid("tbl_iconinfo_", &uid));
	CHECK(!gowithme_playtime_table_uid("tbl_iconinfo_03171x", &uid));
	CHECK(!gowithme_playtime_table_uid("tbl_concepticoninfo_0317125739", &uid));
	CHECK(!gowithme_playtime_table_uid("tbl_iconinfo_99999999999", &uid));

	CHECK(gowithme_playtime_is_game("PPSA38500") && gowithme_playtime_is_game("CUSA07202"));
	CHECK(!gowithme_playtime_is_game("NPXS40082") && !gowithme_playtime_is_game("PPSA3850") && !gowithme_playtime_is_game("ppsa38500"));

	sqlite3_open(":memory:", &db);
	sql(db, "CREATE TABLE tbl_contentinfo(titleId TEXT PRIMARY KEY, titleName TEXT)");
	sql(db, "CREATE TABLE tbl_iconinfo_0317125739(titleId TEXT PRIMARY KEY, playedTimeOnConsole INT, lastPlayedDateOnConsole DATETIME)");
	sql(db, "CREATE TABLE tbl_iconinfo_0317125740(titleId TEXT PRIMARY KEY, playedTimeOnConsole INT, lastPlayedDateOnConsole DATETIME)");
	sql(db, "CREATE TABLE tbl_concepticoninfo_0317125739(titleId TEXT)");
	sql(db, "INSERT INTO tbl_contentinfo VALUES('PPSA38500','Grand \"Theft\" Auto VI'),('CUSA07202','ACE COMBAT 7'),('NPXS40082','Game Hub')");
	sql(db, "INSERT INTO tbl_iconinfo_0317125739 VALUES"
	        "('PPSA38500',46255,'2026-12-04 22:30:11.636'),"
	        "('CUSA07202',27608,NULL),"
	        "('PPSA99999',120,'2026-11-01 00:00:00.000'),"   /* no name: the id stands in */
	        "('PPSA00001',0,'2026-11-01 00:00:00.000'),"     /* installed, never played */
	        "('PPSA00002',NULL,NULL),"
	        "('NPXS40082',500,'2026-11-01 00:00:00.000')");  /* a system application */
	sql(db, "INSERT INTO tbl_iconinfo_0317125740 VALUES('PPSA38500',300,'2026-12-05 10:00:00.000')");

	CHECK(gowithme_playtime_tables(db, tables, 4) == 2);
	CHECK_STR(tables[0], "tbl_iconinfo_0317125739");
	CHECK_STR(tables[1], "tbl_iconinfo_0317125740");

	CHECK(gowithme_playtime_any(db, tables[0]) && gowithme_playtime_any(db, tables[1]));
	CHECK(!gowithme_playtime_any(db, "tbl_iconinfo_0317125741"));

	/* Two profiles, two accounts. */
	n = gowithme_playtime_read(db, tables[0], "Fire", rows, 0, 8);
	CHECK(n == 3);
	n = gowithme_playtime_read(db, tables[1], "Mira", rows, n, 8);
	CHECK(n == 4);
	CHECK_STR(rows[0].title_id, "CUSA07202");
	CHECK(rows[0].seconds == 27608 && rows[0].last_played == 0);
	CHECK_STR(rows[1].title_id, "PPSA38500");
	CHECK_STR(rows[1].account, "Fire");
	CHECK(rows[1].seconds == 46255 && rows[1].last_played == 1796423411);
	CHECK_STR(rows[2].title, "PPSA99999");
	CHECK_STR(rows[3].account, "Mira");
	CHECK(rows[3].seconds == 300);

	from = 0;
	size_t len = gowithme_playtime_body(body, sizeof(body), rows, 2, &from, -48);
	CHECK(len == strlen(body) && from == 2);
	CHECK_STR(body,
	          "{\"playtimes\":["
	          "{\"account\":\"Fire\",\"titleId\":\"CUSA07202\",\"title\":\"ACE COMBAT 7\",\"platform\":\"ps5-cfw\",\"seconds\":27608},"
	          "{\"account\":\"Fire\",\"titleId\":\"PPSA38500\",\"title\":\"Grand \\\"Theft\\\" Auto VI\",\"platform\":\"ps5-cfw\","
	          "\"seconds\":46255,\"lastPlayedAt\":\"2026-12-04T22:29:23Z\"}]}");
	CHECK(gowithme_playtime_body(body, sizeof(body), rows, 2, &from, 0) == 0);

	/* A body too small for everything takes what fits and says where it stopped. */
	from = 0;
	len = gowithme_playtime_body(body, 1600, rows, 4, &from, 0);
	CHECK(len > 0 && from > 0 && from < 4);
	int first = from;
	len = gowithme_playtime_body(body, 1600, rows, 4, &from, 0);
	CHECK(len > 0 && from > first);

	/* One account for the whole console: the profiles' counters add up. */
	n = gowithme_playtime_read(db, tables[0], "Home", rows, 0, 8);
	n = gowithme_playtime_read(db, tables[1], "Home", rows, n, 8);
	CHECK(n == 3);
	CHECK(rows[1].seconds == 46555 && rows[1].last_played == 1796464800);

	/* Full: what does not fit is left out, what is there still adds up. */
	n = gowithme_playtime_read(db, tables[0], "Fire", rows, 0, 2);
	CHECK(n == 2);

	sqlite3_close(db);
	return gowithme_report("playtime");
}
