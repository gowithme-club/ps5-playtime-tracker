/* Payload Manager's autoload list: finding, adding and removing an entry. */

#include "check.h"
#include "version.h"
#include "autoload.h"

int main(void)
{
	char out[256], list[256];
	int enabled = -1;

	CHECK(gowithme_autoload_has("local/a,!1000,local/gowithme.club", "local/gowithme.club"));
	CHECK(gowithme_autoload_has("local/gowithme.club", "local/gowithme.club"));
	CHECK(!gowithme_autoload_has("local/gowithme.club-old,xlocal/gowithme.club", "local/gowithme.club"));
	CHECK(!gowithme_autoload_has("", "local/gowithme.club"));

	/* Added at the end, after a pause when something runs before it. */
	CHECK(gowithme_autoload_with("!5000,local/kstuff", "local/gowithme.club", out, sizeof(out)));
	CHECK_STR(out, "!5000,local/kstuff,!1000,local/gowithme.club");
	CHECK(gowithme_autoload_with("", "local/gowithme.club", out, sizeof(out)));
	CHECK_STR(out, "local/gowithme.club");
	CHECK(!gowithme_autoload_with("local/kstuff", "local/gowithme.club", out, 20));

	/* Removed with the pause that led to it; other pauses stay. */
	gowithme_autoload_without("!5000,local/kstuff,!1000,local/gowithme.club,!2000,local/radio", "local/gowithme.club", out, sizeof(out));
	CHECK_STR(out, "!5000,local/kstuff,!2000,local/radio");
	gowithme_autoload_without("local/kstuff,local/gowithme.club", "local/gowithme.club", out, sizeof(out));
	CHECK_STR(out, "local/kstuff");
	gowithme_autoload_without("local/gowithme.club,!1000,local/radio", "local/gowithme.club", out, sizeof(out));
	CHECK_STR(out, "!1000,local/radio");
	gowithme_autoload_without("!1000,local/gowithme.club", "local/gowithme.club", out, sizeof(out));
	CHECK_STR(out, "");
	gowithme_autoload_without("local/kstuff,!1000,local/radio", "local/gowithme.club", out, sizeof(out));
	CHECK_STR(out, "local/kstuff,!1000,local/radio");

	CHECK(gowithme_autoload_parse("{\"AUTOLOAD_ENABLED\":true,\"AUTOLOAD_LIST\":\"!5000,local/kstuff\",\"AUTOLOAD_DELAY\":3}",
	                         &enabled, list, sizeof(list)));
	CHECK(enabled == 1);
	CHECK_STR(list, "!5000,local/kstuff");
	CHECK(gowithme_autoload_parse("{\"AUTOLOAD_ENABLED\":false,\"AUTOLOAD_LIST\":\"\"}", &enabled, list, sizeof(list)));
	CHECK(enabled == 0);
	CHECK_STR(list, "");
	CHECK(!gowithme_autoload_parse("{\"error\":\"no\"}", &enabled, list, sizeof(list)));
	/* A list that fills the buffer may have lost its end. */
	CHECK(!gowithme_autoload_parse("{\"AUTOLOAD_LIST\":\"local/a,local/b,local/c,local/d\"}", &enabled, list, 24));

	CHECK(gowithme_autoload_body(out, sizeof(out), "local/kstuff,!1000,local/gowithme.club", 1));
	CHECK_STR(out, "{\"AUTOLOAD_LIST\":\"local/kstuff,!1000,local/gowithme.club\",\"AUTOLOAD_ENABLED\":true}");
	CHECK(gowithme_autoload_body(out, sizeof(out), "", 0));
	CHECK_STR(out, "{\"AUTOLOAD_LIST\":\"\"}");

	CHECK(gowithme_autoload_is_ours("gowithme.club_v1.7.0.elf") && gowithme_autoload_is_ours("gowithme.club.elf"));
	CHECK(!gowithme_autoload_is_ours("gowithme.club_v1.7.0.elf.bak") && !gowithme_autoload_is_ours("kstuff.elf"));

	return gowithme_report("autoload");
}
