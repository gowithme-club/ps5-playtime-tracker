/* The name of a title that app.db no longer knows.
 *
 * Deleting a game deletes its row in app.db, yet the journal still holds its
 * sessions, and a session needs a title. The home screen keeps its own cache
 * of the tiles it has shown, per profile, in
 * /system_data/priv/home/<user id in hex>/nobackup/rnps/NPXS40002/asi_sqlite.db:
 * table_key_value holds JSON lists under keys with
 * "query-cache:cached:experiences:", one object per tile, with "titleId" and
 * "experienceName", the name under the tile. A deleted game stays in the
 * lists cached while it was installed.
 *
 * Finding the name in a list and in a database is pure, covered by a host
 * test.
 */

#ifndef GOWITHME_TILENAME_H
#define GOWITHME_TILENAME_H

#include <stdio.h>
#include <string.h>

#include "sqlite3.h"

#include "json.h"

/* The name of title_id's tile in one cached list. Within a tile's object the
 * name comes before the id, so the name is the last one before the id with
 * no other tile's id in between. Returns 1 if found. */
static int gowithme_tile_name_in(const char *json, const char *title_id, char *out, size_t size)
{
	static const char name_key[] = "\"experienceName\"", id_key[] = "\"titleId\":\"";
	char needle[40];
	const char *id, *name = NULL, *p = json;

	snprintf(needle, sizeof(needle), "%s%s\"", id_key, title_id);
	if(!(id = strstr(json, needle))) return 0;

	while((p = strstr(p, name_key)) != NULL && p < id) { name = p; p++; }
	if(!name) return 0;

	p = strstr(name, id_key);
	if(p != id) return 0;

	/* A tile without a name falls back to its id in the caller. */
	return gowithme_json_get_str(name, "experienceName", out, size) && out[0] && strcmp(out, title_id);
}

/* The same over every cached list of one profile's home screen, the newest
 * first. */
static int gowithme_tile_name_db(sqlite3 *db, const char *title_id, char *out, size_t size)
{
	sqlite3_stmt *q = NULL;
	int found = 0;

	if(sqlite3_prepare_v2(db, "SELECT value FROM table_key_value "
	                          "WHERE key LIKE '%query-cache:cached:experiences:%' ORDER BY rowid DESC",
	                      -1, &q, NULL) != SQLITE_OK) return 0;

	while(!found && sqlite3_step(q) == SQLITE_ROW)
	{
		const char *value = (const char *)sqlite3_column_text(q, 0);
		if(value) found = gowithme_tile_name_in(value, title_id, out, size);
	}

	sqlite3_finalize(q);
	return found;
}

#ifndef GOWITHME_HOST_TEST

#include <dirent.h>

#include "db.h"

#define GOWITHME_TILE_HOME  "/system_data/priv/home"
#define GOWITHME_TILE_CACHE "nobackup/rnps/NPXS40002/asi_sqlite.db"

/* Every profile's home screen is asked: the game may have been deleted by
 * another profile than the one that played it. */
static int gowithme_tile_name(const char *title_id, char *out, size_t size)
{
	DIR *d = opendir(GOWITHME_TILE_HOME);
	struct dirent *e;
	int found = 0;

	out[0] = 0;
	if(!d) return 0;

	while(!found && (e = readdir(d)) != NULL)
	{
		char path[256];
		sqlite3 *db;

		if(e->d_name[0] == '.') continue;
		snprintf(path, sizeof(path), "%s/%s/%s", GOWITHME_TILE_HOME, e->d_name, GOWITHME_TILE_CACHE);
		if(!(db = gowithme_db_open_copy(path))) continue;
		found = gowithme_tile_name_db(db, title_id, out, size);
		sqlite3_close(db);
	}

	closedir(d);
	return found;
}

#endif /* GOWITHME_HOST_TEST */

#endif /* GOWITHME_TILENAME_H */
