/* A deleted game's name from the home screen's cache of tiles. */

#include "check.h"
#include "tilename.h"

#define LIST \
	"{\"created\":\"2026-10-16T20:15:48.821Z\",\"value\":[" \
	"{\"conceptId\":\"0\",\"experienceName\":\"PlayStation Store\",\"fallbackIconPath\":{\"uri\":\"x\",\"resize\":{\"width\":168}}," \
	"\"id\":\"NPXS40047\",\"titleId\":\"NPXS40047\"}," \
	"{\"experienceName\":\"Trails in the \\\"Sky\\\" \\u0031st\",\"iconPath\":{\"uri\":\"/user/app/PPSA28465/icon0.png\"}," \
	"\"id\":\"PPSA28465\",\"linkUri\":\"psgm:play?id=PPSA28465\",\"titleId\":\"PPSA28465\"}," \
	"{\"experienceName\":null,\"id\":\"PPSA00001\",\"titleId\":\"PPSA00001\"}," \
	"{\"id\":\"PPSA00002\",\"titleId\":\"PPSA00002\"}," \
	"{\"experienceName\":\"PPSA00003\",\"id\":\"PPSA00003\",\"titleId\":\"PPSA00003\"}]}"

int main(void)
{
	char name[64];
	sqlite3 *db = NULL;
	sqlite3_stmt *q = NULL;

	CHECK(gowithme_tile_name_in(LIST, "PPSA28465", name, sizeof(name)));
	CHECK_STR(name, "Trails in the \"Sky\" 1st");
	CHECK(gowithme_tile_name_in(LIST, "NPXS40047", name, sizeof(name)));
	CHECK_STR(name, "PlayStation Store");

	/* No such tile; a tile with no name must not take its neighbour's. */
	CHECK(!gowithme_tile_name_in(LIST, "PPSA99999", name, sizeof(name)));
	CHECK(!gowithme_tile_name_in(LIST, "PPSA00001", name, sizeof(name)));
	CHECK(!gowithme_tile_name_in(LIST, "PPSA00002", name, sizeof(name)));
	CHECK(!gowithme_tile_name_in(LIST, "PPSA00003", name, sizeof(name)));

	sqlite3_open(":memory:", &db);
	sqlite3_exec(db, "CREATE TABLE table_key_value (key TEXT PRIMARY KEY NOT NULL, value TEXT NOT NULL)", NULL, NULL, NULL);
	sqlite3_prepare_v2(db, "INSERT INTO table_key_value VALUES(?, ?)", -1, &q, NULL);
	sqlite3_bind_text(q, 1, "@@.rnps-home-ui:query-cache:cached:experiences:317125739:2638", -1, SQLITE_STATIC);
	sqlite3_bind_text(q, 2, "1", -1, SQLITE_STATIC);
	CHECK(sqlite3_step(q) == SQLITE_DONE);
	sqlite3_reset(q);
	sqlite3_bind_text(q, 1, "@@.rnps-home-ui:query-cache:cached:experiences:317125739:2638.0", -1, SQLITE_STATIC);
	sqlite3_bind_text(q, 2, LIST, -1, SQLITE_STATIC);
	CHECK(sqlite3_step(q) == SQLITE_DONE);
	sqlite3_reset(q);
	sqlite3_bind_text(q, 1, "@@.rnps-home-ui:other", -1, SQLITE_STATIC);
	sqlite3_bind_text(q, 2, "{\"experienceName\":\"Elsewhere\",\"titleId\":\"PPSA77777\"}", -1, SQLITE_STATIC);
	CHECK(sqlite3_step(q) == SQLITE_DONE);
	sqlite3_finalize(q);

	CHECK(gowithme_tile_name_db(db, "PPSA28465", name, sizeof(name)));
	CHECK_STR(name, "Trails in the \"Sky\" 1st");
	CHECK(!gowithme_tile_name_db(db, "PPSA77777", name, sizeof(name)));
	sqlite3_close(db);

	/* A database that is not the home screen's. */
	sqlite3_open(":memory:", &db);
	CHECK(!gowithme_tile_name_db(db, "PPSA28465", name, sizeof(name)));
	sqlite3_close(db);

	return gowithme_report("tilename");
}
