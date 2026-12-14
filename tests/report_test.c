#include "check.h"
#include "report.h"

int main(void)
{
	char out[256], *p;
	int first = 1;

	/* A file's text as a JSON string: quotes, breaks and control bytes. */
	p = gowithme_report_text(out, out + sizeof(out), "a\"b\\c\nd\te\r\x01" "f", 12);
	*p = 0;
	CHECK_STR(out, "\"a\\\"b\\\\c\\nd\\te\\u0001f\"");

	/* Cyrillic goes through as it is. */
	p = gowithme_report_text(out, out + sizeof(out), "Трекер", strlen("Трекер"));
	*p = 0;
	CHECK_STR(out, "\"Трекер\"");

	/* No room: the string still closes. */
	p = gowithme_report_text(out, out + 12, "0123456789", 10);
	*p = 0;
	CHECK(out[0] == '"' && p[-1] == '"' && p <= out + 12);

	/* Files are joined by commas; an empty one is left out. */
	p = gowithme_report_file(out, out + sizeof(out), &first, "log.txt", "one\n", 4);
	p = gowithme_report_file(p, out + sizeof(out), &first, "empty.txt", "", 0);
	p = gowithme_report_file(p, out + sizeof(out), &first, "state.txt", "x", 1);
	*p = 0;
	CHECK_STR(out, "{\"name\":\"log.txt\",\"text\":\"one\\n\"},{\"name\":\"state.txt\",\"text\":\"x\"}");

	/* No room: an entry is left out whole, and a text is cut between
	 * characters with its quote in place. */
	char tight[96];
	first = 1;
	p = gowithme_report_file(tight, tight + 40, &first, "log.txt", "one\n", 4);
	CHECK(p == tight && first == 1);
	p = gowithme_report_text(tight, tight + 24, "\xd0\xb8\xd0\xb3\xd1\x80\xd0\xb0 \xd0\xb8\xd0\xb3\xd1\x80\xd0\xb0 \xd0\xb8\xd0\xb3\xd1\x80\xd0\xb0", 26);
	*p = 0;
	CHECK(p <= tight + 24 && tight[0] == '"' && p[-1] == '"');
	for(char *c = tight + 1; c < p - 1; c++)
		if(((unsigned char)*c & 0xE0) == 0xC0) { CHECK(c + 1 < p - 1 && ((unsigned char)c[1] & 0xC0) == 0x80); c++; }

	/* A file cut at its head starts at a whole line. */
	CHECK(gowithme_report_line_start("tail of a line\nnext\n", 20) == 15);
	CHECK(gowithme_report_line_start("no break", 8) == 0);

	/* The config never carries the token. */
	const char *cfg = "token = abc123\n  Token=xyz\naccount = Player\ntokenish = 1\npopups = false";
	size_t n = gowithme_report_config(cfg, strlen(cfg), out, sizeof(out));
	CHECK_STR(out, "token = set\ntoken = set\naccount = Player\ntokenish = 1\npopups = false\n");
	CHECK(n == strlen(out));
	CHECK(!strstr(out, "abc123") && !strstr(out, "xyz"));

	/* The answer's code. */
	CHECK(gowithme_report_code("{\"code\":\"K7MRX\",\"repeated\":false}", out, sizeof(out)));
	CHECK_STR(out, "K7MRX");
	CHECK(!gowithme_report_code("{\"error\":\"too_many\"}", out, sizeof(out)));
	CHECK(!gowithme_report_code("{\"code\":\"<b>\"}", out, sizeof(out)));

	return gowithme_report("report");
}
