#include <stdlib.h>

#include "check.h"
#include "trophy1.h"

int main(void)
{
	static uint8_t buf[65536];
	gowithme_t2_item_t items[GOWITHME_T2_MAX];
	char iso[GOWITHME_ISO_LEN], title_id[GOWITHME_TITLE_ID_LEN], line[4096];
	int next = 0;

	/* BioShock Infinite from the console (everything but the block table,
	 * the title and the trophy records scrubbed): 81 trophies, #1, #2, #3,
	 * #17 and #41 earned. The file uses the journal clock; an offset of
	 * 258 s gives the system-clock time the same record keeps at +0x28. */
	FILE *f = fopen("tests/fixtures/trptitle_ps4.dat", "rb");
	CHECK(f != NULL);
	size_t n = fread(buf, 1, sizeof(buf), f);
	fclose(f);

	CHECK(gowithme_t1_parse(buf, n, 258, items, GOWITHME_T2_MAX, title_id, sizeof(title_id)) == 5);
	CHECK_STR(title_id, "CUSA03980");
	CHECK(items[0].id == 1);
	gowithme_iso_from_unix(iso, items[0].earned);
	CHECK_STR(iso, "2026-10-17T18:39:58Z");
	CHECK(items[3].id == 17 && items[4].id == 41);
	gowithme_iso_from_unix(iso, items[4].earned);
	CHECK_STR(iso, "2026-10-17T23:13:57Z");

	/* No names or grades in the image: ids and times only. */
	CHECK(gowithme_t2_build_line(line, sizeof(line), "Fire", "NPWR10824_00", "BioShock", NULL, NULL, items, 5, 0, &next) > 0);
	CHECK(next == 5);
	CHECK(strstr(line, "\"setId\":\"NPWR10824_00\",\"title\":\"BioShock\",\"trophies\":[{\"id\":1,\"earnedAt\":\"2026-10-17T18:39:58Z\"},{\"id\":2,") != NULL);
	CHECK(strstr(line, "grade") == NULL);

	/* Room for one: the first is taken. */
	CHECK(gowithme_t1_parse(buf, n, 0, items, 1, title_id, sizeof(title_id)) == 1);

	/* A PS5 file, a truncated file, a broken record, a count past the end. */
	CHECK(gowithme_t1_parse((const uint8_t *)"T2PDxxxx", 8, 0, items, GOWITHME_T2_MAX, title_id, sizeof(title_id)) == -1);
	CHECK(gowithme_t1_parse(buf, 0x3000, 0, items, GOWITHME_T2_MAX, title_id, sizeof(title_id)) == -1);
	CHECK(gowithme_t1_parse(buf, 0x100, 0, items, GOWITHME_T2_MAX, title_id, sizeof(title_id)) == -1);
	buf[0x2ff0 + 2] = 0x07;
	CHECK(gowithme_t1_parse(buf, n, 0, items, GOWITHME_T2_MAX, title_id, sizeof(title_id)) == -1);
	buf[0x2ff0 + 2] = 0x08;
	buf[0x30 + 9 * 0x20 + 14] = 0x03;
	CHECK(gowithme_t1_parse(buf, n, 0, items, GOWITHME_T2_MAX, title_id, sizeof(title_id)) == -1);

	return gowithme_report("trophy1");
}
