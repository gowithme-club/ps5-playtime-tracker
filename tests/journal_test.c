#include "check.h"
#include "journal.h"

static char *slurp(const char *path)
{
	FILE *f = fopen(path, "rb");
	if(!f) return NULL;
	static char buf[65536];
	size_t n = fread(buf, 1, sizeof(buf) - 1, f);
	fclose(f);
	buf[n] = 0;
	return buf;
}

int main(void)
{
	gowithme_jsess_t s;
	int64_t t;
	char iso[GOWITHME_ISO_LEN];

	CHECK(gowithme_journal_time("2026-10-07T21:42:01.00Z", &t));
	gowithme_iso_from_unix(iso, t);
	CHECK_STR(iso, "2026-10-07T21:42:01Z");
	CHECK(!gowithme_journal_time("2026-10-07", &t));

	/* appSessionId is the start time: this session's Start row was written at
	 * 21:38:53, the id is a fraction of a second behind created_date. */
	CHECK(gowithme_journal_session_start("63927005932000000", &t));
	gowithme_iso_from_unix(iso, t);
	CHECK_STR(iso, "2026-10-07T21:38:52Z");
	CHECK(!gowithme_journal_session_start("0", &t));
	CHECK(!gowithme_journal_session_start("6392700593200000x", &t));

	/* A real ApplicationSessionEnd row from the console: P.T., 184 s. */
	char *log = slurp("tests/fixtures/journal_end_ps4.json");
	CHECK(log != NULL);
	CHECK(gowithme_journal_parse_end(log, "2026-10-07T21:42:01.00Z", &s));
	CHECK_STR(s.title_id, "CUSA01127");
	CHECK_STR(s.app_session_id, "63927005932000000");
	CHECK(s.seconds == 184);
	CHECK(s.end - s.start == 189);

	/* fgTime next to totalFgTime does not confuse the parser. */
	CHECK(gowithme_journal_parse_end("{\"appCategoryType\":\"ps5_game\",\"appTitleId\":\"PPSA01234\","
	                            "\"appSessionId\":\"63927005932000000\",\"fgTime\":5,\"totalFgTime\":60}",
	                            "2026-10-07T21:42:01.00Z", &s));
	CHECK(s.seconds == 60);

	/* Without appSessionId the start is the end minus foreground time. */
	CHECK(gowithme_journal_parse_end("{\"appCategoryType\":\"ps4_game\",\"appTitleId\":\"CUSA03980\",\"totalFgTime\":65}",
	                            "2026-10-07T17:05:02.00Z", &s));
	CHECK(s.end - s.start == 65);

	/* System apps, dialogs, garbage: not games. */
	CHECK(!gowithme_journal_parse_end("{\"appCategoryType\":\"ps5_common_dialog\",\"appTitleId\":\"NPXS40123\",\"totalFgTime\":3}",
	                             "2026-10-07T17:05:02.00Z", &s));
	CHECK(!gowithme_journal_parse_end("{\"appCategoryType\":\"ps4_game\",\"appTitleId\":\"NPXS40123\",\"totalFgTime\":3}",
	                             "2026-10-07T17:05:02.00Z", &s));
	CHECK(!gowithme_journal_parse_end("{\"appCategoryType\":\"ps4_game\",\"appTitleId\":\"CUSA0398\",\"totalFgTime\":3}",
	                             "2026-10-07T17:05:02.00Z", &s));
	CHECK(!gowithme_journal_parse_end("{\"appCategoryType\":\"ps4_game\",\"appTitleId\":\"CUSA03980\"}",
	                             "2026-10-07T17:05:02.00Z", &s));

	/* What the listed sessions leave of a stretch of time, and the longest
	 * piece of it. */
	gowithme_spans_t l, idle;
	int64_t from, to;
	memset(&l, 0, sizeof(l));
	memset(&idle, 0, sizeof(idle));
	#define LEFT(id, who, a, b) (from = (a), to = (b), gowithme_spans_left(&l, id, who, &from, &to))
	CHECK(LEFT("CUSA01127", "Fire", 900, 1300) == 400 && from == 900 && to == 1300);
	gowithme_spans_add(&l, "CUSA01127", "Fire", 1000, 1200);
	CHECK(LEFT("CUSA01127", "Fire", 1039, 1189) == 0 && from == to);
	CHECK(LEFT("CUSA01127", "Fire", 900, 1350) == 250 && from == 1200 && to == 1350);
	CHECK(LEFT("CUSA01127", "Fire", 1200, 1300) == 100);              /* neighbours */
	CHECK(LEFT("CUSA01127", "", 1039, 1189) == 0);                    /* a line from before profiles */
	CHECK(LEFT("CUSA01127", "Mira", 1039, 1189) == 150);              /* the other player of a co-op game */
	CHECK(LEFT("CUSA03980", "Fire", 1039, 1189) == 150);
	gowithme_spans_add(&l, "CUSA01127", "", 7000, 7100);
	CHECK(LEFT("CUSA01127", "Mira", 7010, 7090) == 0);
	gowithme_spans_add(&l, "CUSA01127", "Fire", 1150, 1250);               /* sessions that overlap count once */
	CHECK(LEFT("CUSA01127", "Fire", 900, 1350) == 200 && from == 900 && to == 1000);

	/* Piece by piece, less the time the game was not being played. */
	gowithme_spans_add(&idle, "CUSA01127", "", 1250, 1300);
	from = 900;
	CHECK(gowithme_spans_gap(&l, &idle, "CUSA01127", "Fire", &from, &to, 1350) && from == 900 && to == 1000);
	from = to;
	CHECK(gowithme_spans_gap(&l, &idle, "CUSA01127", "Fire", &from, &to, 1350) && from == 1300 && to == 1350);
	from = to;
	CHECK(!gowithme_spans_gap(&l, &idle, "CUSA01127", "Fire", &from, &to, 1350));

	/* Seconds at the edges are the two sides seeing one moment differently;
	 * most of a short session is not. */
	CHECK(gowithme_spans_trifle(0, 5400) && gowithme_spans_trifle(GOWITHME_JOURNAL_SLACK_SEC - 1, 5400));
	CHECK(!gowithme_spans_trifle(GOWITHME_JOURNAL_SLACK_SEC, 5400) && !gowithme_spans_trifle(20, 40));

	for(int i = 0; i < GOWITHME_SPANS; i++) gowithme_spans_add(&l, "CUSA03980", "Fire", 10000 + i, 10001 + i);
	CHECK(LEFT("CUSA01127", "Fire", 1039, 1189) == 150);
	CHECK(l.n == GOWITHME_SPANS);

	/* The profiles a row names: user columns, then the header's hex ids,
	 * each once; -1 and the system's small ids are nobody. Rows from the
	 * console (Mira 0x12e6f46c started Burnout; Fire signed in later). */
	int users[GOWITHME_PLAYERS_MAX];
	int64_t cols[4] = { 317125740, -1, -1, -1 };
	CHECK(gowithme_journal_users(cols, "{\"localUserIds\":[\"12e6f46c\"],\"numberOfAccounts\":1}", users) == 1);
	CHECK(users[0] == 317125740);
	int64_t pair[4] = { 317125740, -1, -1, -1 };
	CHECK(gowithme_journal_users(pair, "{\"localUserIds\":[\"12e6f46c\",\"12e6f46b\"]}", users) == 2);
	CHECK(users[1] == 317125739);
	int64_t none[4] = { -1, 254, 0, -1 };
	CHECK(gowithme_journal_users(none, NULL, users) == 0);

	/* Played or left: Wind Waker started, suspended when Fire switched to
	 * Mira, never resumed; an older End does not close a newer session. */
	gowithme_jfg_t jf;
	memset(&jf, 0, sizeof(jf));
	int n_users;
	CHECK(gowithme_jfg_playing(&jf, "PPSA99306", users, &n_users) == -1);
	int fire[1] = { 317125739 };
	gowithme_jfg_start(&jf, "PPSA99306", "63931310000000000", fire, 1, 0);
	CHECK(gowithme_jfg_playing(&jf, "PPSA99306", users, &n_users) == 1 && n_users == 1 && users[0] == 317125739);
	gowithme_jfg_end(&jf, "PPSA99306", "63931309999000000");
	CHECK(gowithme_jfg_playing(&jf, "PPSA99306", users, &n_users) == 1);
	gowithme_jfg_end(&jf, "PPSA99306", "63931310000000000");
	CHECK(gowithme_jfg_playing(&jf, "PPSA99306", users, &n_users) == 0 && n_users == 0);

	/* A pass that goes back reads rows again: neither the Start of the
	 * session that ended nor an older one, whose End may be deleted by now,
	 * says the game is played. The next session does. */
	gowithme_jfg_start(&jf, "PPSA99306", "63931310000000000", fire, 1, 1);
	CHECK(gowithme_jfg_playing(&jf, "PPSA99306", users, &n_users) == 0);
	gowithme_jfg_start(&jf, "PPSA99306", "63931309999000000", fire, 1, 1);
	CHECK(gowithme_jfg_playing(&jf, "PPSA99306", users, &n_users) == 0);
	gowithme_jfg_start(&jf, "PPSA99306", "63931311000000000", fire, 1, 1);
	CHECK(gowithme_jfg_playing(&jf, "PPSA99306", users, &n_users) == 1);

	/* A new row with an older id: the journal's clock was set back. */
	gowithme_jfg_start(&jf, "PPSA99306", "63931305000000000", fire, 1, 0);
	gowithme_jfg_end(&jf, "PPSA99306", "63931305000000000");
	CHECK(gowithme_jfg_playing(&jf, "PPSA99306", users, &n_users) == 0);

	/* A later session ended, its Start never read: the one known is over. */
	gowithme_jfg_start(&jf, "PPSA99306", "63931312000000000", fire, 1, 0);
	gowithme_jfg_end(&jf, "PPSA99306", "63931313000000000");
	CHECK(gowithme_jfg_playing(&jf, "PPSA99306", users, &n_users) == 0);
	for(int i = 0; i < GOWITHME_JFG_TITLES + 2; i++)
	{
		char id[16];
		snprintf(id, sizeof(id), "PPSA%05d", i);
		gowithme_jfg_end(&jf, id, "");
	}
	CHECK(jf.n == GOWITHME_JFG_TITLES);

	/* The offset is the largest recent reading: only a file change without a
	 * new timestamp makes it low. Readings from the console. */
	gowithme_offsets_t o;
	memset(&o, 0, sizeof(o));
	CHECK(gowithme_offsets_add(&o, 254) == 254);
	CHECK(gowithme_offsets_add(&o, 203) == 254);
	CHECK(gowithme_offsets_add(&o, 255) == 255);
	for(int i = 0; i < GOWITHME_JOURNAL_OFFSETS; i++) gowithme_offsets_add(&o, 100);
	CHECK(gowithme_offsets_add(&o, 100) == 100);

	/* A deleted tail does not mean a recreated database; only a new
	 * generation resets the mark. */
	CHECK(gowithme_journal_cursor(395658, "2026-10-10", "2026-10-10") == 395658);
	CHECK(gowithme_journal_cursor(395658, "", "2026-10-10") == 395658);
	CHECK(gowithme_journal_cursor(395658, "2026-10-10", "2026-10-28") == 0);

	/* One reading, however often it is repeated, is not enough to date by:
	 * the second has to come from a newer row. */
	memset(&o, 0, sizeof(o));
	CHECK(gowithme_offsets_sample(&o, 1000, 742) == 258);
	for(int i = 1; i < 30; i++) CHECK(gowithme_offsets_sample(&o, 1000, 742 + i * 10) == 258);
	CHECK(o.n == 1 && !gowithme_offsets_sure(&o));
	CHECK(gowithme_offsets_sample(&o, 1300, 1043) == 258);
	CHECK(gowithme_offsets_sure(&o));

	/* A queue line back to its game and bounds. */
	char line[GOWITHME_RECORD_MAX], title_id[GOWITHME_TITLE_ID_LEN], account[GOWITHME_ACCOUNT_LEN];
	int64_t a, b;
	gowithme_build_session(line, sizeof(line), "Player", "CUSA01127", "P.T.", "2026-10-07T21:35:18Z", "2026-10-07T21:37:48Z", 150);
	CHECK(gowithme_session_line_span(line, title_id, sizeof(title_id), account, sizeof(account), &a, &b));
	CHECK_STR(title_id, "CUSA01127");
	CHECK_STR(account, "Player");
	CHECK(b - a == 150);
	CHECK(!gowithme_session_line_span("{\"titleId\":\"CUSA01127\"}", title_id, sizeof(title_id), account, sizeof(account), &a, &b));

	/* The same P.T. seen by a payload launched mid-game and by the journal,
	 * whose clock is 253 s off: one session. */
	CHECK(gowithme_journal_parse_end(log, "2026-10-07T21:42:01.00Z", &s));
	memset(&l, 0, sizeof(l));
	gowithme_spans_add(&l, s.title_id, "Player", s.start - 253, s.end - 253);
	CHECK(gowithme_spans_trifle(LEFT("CUSA01127", "Player", a, b), b - a));

	/* One raw appSessionId gives one sourceSessionId whatever the offset. */
	CHECK(gowithme_journal_parse_end(log, "2026-10-07T21:42:01.00Z", &s));
	char record[GOWITHME_RECORD_MAX], source[128];
	gowithme_journal_record(record, sizeof(record), "Player", &s, 123, "P.T.",
	                   "2026-10-07T21:35:18Z", "2026-10-07T21:37:48Z");
	CHECK(gowithme_json_get_str(record, "sourceSessionId", source, sizeof(source)));
	CHECK_STR(source, "ps5-journal:0000007b:CUSA01127:63927005932000000");

	/* An invalid raw id must not break a regular fallback session. */
	snprintf(s.app_session_id, sizeof(s.app_session_id), "%s", "invalid");
	gowithme_journal_record(record, sizeof(record), "Player", &s, 123, "P.T.",
	                   "2026-10-07T21:35:18Z", "2026-10-07T21:37:48Z");
	CHECK(!gowithme_json_get_str(record, "sourceSessionId", source, sizeof(source)));

	return gowithme_report("journal");
}
