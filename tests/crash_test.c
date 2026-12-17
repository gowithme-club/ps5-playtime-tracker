#include "check.h"
#include "crash.h"
#include "isotime.h"

int main(void)
{
	char line[192], iso[GOWITHME_ISO_LEN];

	/* The hand-made date agrees with gmtime across leap years and eras. */
	static const int64_t times[] = { 0, 951782400, 951868799, 1709164800, 1766000000, 1798761599, 4102444800, 4107542399 };
	for(size_t i = 0; i < sizeof(times) / sizeof(times[0]); i++)
	{
		char *e = gowithme_crash_time(line, line + sizeof(line) - 1, times[i]);
		*e = 0;
		gowithme_iso_from_unix(iso, times[i]);
		CHECK_STR(line, iso);
	}
	for(int64_t t = 946684800; t < 4102444800; t += 86400 * 37 + 3601)
	{
		char *e = gowithme_crash_time(line, line + sizeof(line) - 1, t);
		*e = 0;
		gowithme_iso_from_unix(iso, t);
		if(strcmp(line, iso)) { CHECK_STR(line, iso); break; }
	}

	size_t n = gowithme_crash_line(line, sizeof(line), 1766000000, SIGSEGV, GOWITHME_STEP_TROPHY1, 0x1a2b, 0);
	line[n] = 0;
	CHECK_STR(line, "2025-12-17T19:33:20Z signal 11 (SIGSEGV) in trophy1, at main+0x1a2b, address 0x0\n");
	n = gowithme_crash_line(line, sizeof(line), 1766000000, SIGTERM, GOWITHME_STEP_WAIT, -0x7f00, 0xdeadbeef);
	line[n] = 0;
	CHECK_STR(line, "2025-12-17T19:33:20Z signal 15 (SIGTERM) in wait, at main-0x7f00, address 0xdeadbeef\n");

	/* A line too long for its buffer is cut, still ending in a line break. */
	n = gowithme_crash_line(line, 24, 1766000000, SIGSEGV, 99, 1, 1);
	CHECK(n == 24 && line[23] == '\n');

	return gowithme_report("crash");
}
