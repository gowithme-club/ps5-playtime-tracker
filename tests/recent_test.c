#include "check.h"
#include "recent.h"

#define NOW 1791398400 /* 2026-10-07T18:40:00Z */

int main(void)
{
	gowithme_recent_t r;
	memset(&r, 0, sizeof(r));

	/* Newest first, three at most. */
	CHECK(gowithme_recent_add(&r, "Hades", 4800, 1000));
	CHECK(gowithme_recent_add(&r, "ASTRO BOT", 3540, 3000));
	CHECK(gowithme_recent_add(&r, "Returnal", 1920, 2000));
	CHECK(r.count == 3);
	CHECK_STR(r.rows[0].title, "ASTRO BOT");
	CHECK_STR(r.rows[1].title, "Returnal");
	CHECK_STR(r.rows[2].title, "Hades");

	/* An older one has no place; a newer one pushes the oldest out. */
	CHECK(!gowithme_recent_add(&r, "Old", 60, 500));
	CHECK(gowithme_recent_add(&r, "Stray", 600, 2500));
	CHECK(r.count == 3);
	CHECK_STR(r.rows[1].title, "Stray");
	CHECK_STR(r.rows[2].title, "Returnal");

	/* The same session twice, a nameless one, an empty one. */
	CHECK(!gowithme_recent_add(&r, "Stray", 600, 2500));
	CHECK(!gowithme_recent_add(&r, "", 600, 9000));
	CHECK(!gowithme_recent_add(&r, "Zero", 0, 9000));
	CHECK(!gowithme_recent_add(&r, "Undated", 600, 0));

	/* Local co-op: every player's row of one game, seconds apart, is one
	 * line, the longest; the same game an hour later is another. */
	memset(&r, 0, sizeof(r));
	CHECK(gowithme_recent_add(&r, "It Takes Two", 3600, 5000));
	CHECK(!gowithme_recent_add(&r, "It Takes Two", 3590, 5001));
	CHECK(gowithme_recent_add(&r, "It Takes Two", 3650, 4990));
	CHECK(r.count == 1 && r.rows[0].seconds == 3650);
	CHECK(gowithme_recent_add(&r, "It Takes Two", 600, 9000));
	CHECK(r.count == 2);

	/* The key's mark tells two links apart and is not the key. */
	CHECK(gowithme_recent_mark("abc") != gowithme_recent_mark("abd"));
	CHECK(gowithme_recent_mark("abc") == gowithme_recent_mark("abc"));

	/* From the server's answer. */
	memset(&r, 0, sizeof(r));
	CHECK(gowithme_recent_take(&r, "{\"accepted\":2,\"sessions\":["
	      "{\"titleId\":\"PPSA01325\",\"titleName\":\"ASTRO BOT\",\"seconds\":3540,\"totalSeconds\":7200,"
	      "\"endedAt\":\"2026-10-07T18:30:00.000Z\"},"
	      "{\"titleId\":\"CUSA00001\",\"titleName\":\"Hades\",\"seconds\":4800,\"totalSeconds\":0,"
	      "\"endedAt\":\"2026-10-06T20:00:00.000Z\"}]}", NOW));
	CHECK(r.count == 2);
	CHECK_STR(r.rows[0].title, "ASTRO BOT");
	CHECK(r.rows[0].seconds == 3540 && r.rows[0].ended == NOW - 600);
	CHECK_STR(r.rows[1].title, "Hades");
	CHECK(!gowithme_recent_take(&r, "{\"accepted\":0,\"sessions\":[]}", NOW));
	CHECK(!gowithme_recent_take(&r, "{\"error\":\"x\"}", NOW));

	/* A line of the file and back. */
	char line[GOWITHME_TITLE_LEN + 64];
	gowithme_recent_row_t row = { "Tab\there", 90, 1791398400 }, back;
	gowithme_recent_line(&row, line, sizeof(line));
	CHECK_STR(line, "1791398400\t90\tTab here\n");
	CHECK(gowithme_recent_parse_line(line, &back));
	CHECK_STR(back.title, "Tab here");
	CHECK(back.seconds == 90 && back.ended == 1791398400);
	CHECK(!gowithme_recent_parse_line("garbage\n", &back));
	CHECK(!gowithme_recent_parse_line("5\t0\tx\n", &back));
	CHECK(!gowithme_recent_parse_line("5\t7\t\n", &back));

	return gowithme_report("recent");
}
