#include "check.h"
#include "tile.h"
#include "web.h"

int main(void)
{
	char method[8], path[64], query[64], host[64], out[GWM_WEB_STATE_MAX];

	/* The console's browser asking for the page. */
	const char *req = "GET /state?lang=en HTTP/1.1\r\nhost: 127.0.0.1:7531\r\nAccept: */*\r\n\r\n";
	CHECK(gwm_web_parse(req, strlen(req), method, sizeof(method), path, sizeof(path), query, sizeof(query), host, sizeof(host)));
	CHECK_STR(method, "GET");
	CHECK_STR(path, "/state");
	CHECK_STR(query, "lang=en");
	CHECK_STR(host, "127.0.0.1:7531");

	/* Not all of the head yet. */
	const char *part = "POST /pair HTTP/1.1\r\nHost: localhost\r\n";
	CHECK(!gwm_web_parse(part, strlen(part), method, sizeof(method), path, sizeof(path), query, sizeof(query), host, sizeof(host)));

	CHECK_STR(gwm_web_lang("lang=en"), "en");
	CHECK_STR(gwm_web_lang("t=1&lang=en"), "en");
	CHECK_STR(gwm_web_lang("lang=ru"), "ru");
	CHECK_STR(gwm_web_lang("lang=english"), "ru");
	CHECK_STR(gwm_web_lang(""), "ru");

	/* The footer's switch. */
	CHECK(gwm_web_on("on=1") == 1);
	CHECK(gwm_web_on("t=5&on=0") == 0);
	CHECK(gwm_web_on("on=2") == -1);
	CHECK(gwm_web_on("on=10") == -1);
	CHECK(gwm_web_on("won=1") == -1);
	CHECK(gwm_web_on("") == -1);

	/* The site's language is in the address. */
	gwm_web_localize("https://gowithme.club/player/fire", "en", out, sizeof(out));
	CHECK_STR(out, "https://gowithme.club/en/player/fire");
	gwm_web_localize("https://gowithme.club/player/fire", "ru", out, sizeof(out));
	CHECK_STR(out, "https://gowithme.club/player/fire");

	CHECK(gwm_web_host_ok("127.0.0.1:7531"));
	CHECK(gwm_web_host_ok("localhost"));
	CHECK(gwm_web_host_ok("LOCALHOST:7531"));
	/* A name that only resolves to 127.0.0.1 (DNS rebinding) is someone else's page. */
	CHECK(!gwm_web_host_ok("127.0.0.1.attacker.example:7531"));
	CHECK(!gwm_web_host_ok("attacker.example:7531"));
	CHECK(!gwm_web_host_ok(""));

	/* Not linked: the code and its QR code. */
	gwm_web_view_t v = { .state = "code", .code = "042917", .code_left = -1, .profile = "", .sync_ago = -1, .queued = 0, .profile_url = "", .rec_seconds = -1, .rec_games = -1, .rec_trophies = -1, .welcome = 0, .popups = 0 };
	size_t n = gwm_web_state_json(out, sizeof(out), &v, "ru");
	CHECK(n == strlen(out));
	CHECK(!strncmp(out, "{\"version\":\"" GWM_VERSION "\",\"state\":\"code\",\"code\":\"042917\",\"qr\":[\"1111111", 46 + strlen(GWM_VERSION)));
	CHECK(strstr(out, "],\"syncAgo\":-1,\"queued\":0,\"popups\":false}") != NULL);

	/* The rows are square: as many rows as modules in each. */
	const char *row = strstr(out, "\"qr\":[\"") + 7;
	size_t width = (size_t)(strchr(row, '"') - row);
	int rows = 0;
	for(const char *p = row - 1; (p = strchr(p, '"')) && p < strchr(row, ']'); p = strchr(p + 1, '"') + 1) rows++;
	CHECK(width >= 21 && width % 4 == 1);
	CHECK((size_t)rows == width);

	/* Linked: no code; the profile address in the page's language, escaped as
	 * JSON, and its QR code. */
	gwm_web_view_t linked = { .state = "linked", .code = "", .code_left = -1, .profile = "", .sync_ago = 75, .queued = 512, .profile_url = "https://gowithme.club/player/a\"b", .rec_seconds = -1, .rec_games = -1, .rec_trophies = -1, .welcome = 0, .popups = 1 };
	gwm_web_state_json(out, sizeof(out), &linked, "en");
	CHECK(!strncmp(out, "{\"version\":\"" GWM_VERSION "\",\"state\":\"linked\",\"syncAgo\":75,\"queued\":512,"
	                    "\"profileUrl\":\"https://gowithme.club/en/player/a\\\"b\",\"profileQr\":[\"1111111",
	                    82 + strlen(GWM_VERSION)));
	const char *tail = "\"],\"popups\":true}";
	CHECK(!strcmp(out + strlen(out) - strlen(tail), tail));

	/* No profile yet: neither field. */
	gwm_web_view_t bare = { .state = "linked", .code = "", .code_left = -1, .profile = "", .sync_ago = -1, .queued = 0, .profile_url = "", .rec_seconds = -1, .rec_games = -1, .rec_trophies = -1, .welcome = 0, .popups = 0 };
	gwm_web_state_json(out, sizeof(out), &bare, "ru");
	CHECK_STR(out, "{\"version\":\"" GWM_VERSION "\",\"state\":\"linked\",\"syncAgo\":-1,\"queued\":0,\"popups\":false}");

	/* The autoload switch is there only when Payload Manager answered. */
	bare.autoload_known = 1;
	gwm_web_state_json(out, sizeof(out), &bare, "ru");
	CHECK(strstr(out, "\"popups\":false,\"autoload\":false}") != NULL);
	bare.autoload = 1;
	gwm_web_state_json(out, sizeof(out), &bare, "ru");
	CHECK(strstr(out, "\"popups\":false,\"autoload\":true}") != NULL);
	bare.autoload_known = bare.autoload = 0;

	/* What the console recorded, once the server has counted it. */
	bare.rec_seconds = 261240; bare.rec_games = 42; bare.rec_trophies = 318;
	gwm_web_state_json(out, sizeof(out), &bare, "ru");
	CHECK_STR(out, "{\"version\":\"" GWM_VERSION "\",\"state\":\"linked\",\"syncAgo\":-1,\"queued\":0,"
	               "\"recorded\":{\"seconds\":261240,\"games\":42,\"trophies\":318},\"popups\":false}");

	/* Someone else at a linked console: their profile's name and the code
	 * that claims it, with the same QR code as pairing; no profile of anyone. */
	gwm_web_view_t claim = { .state = "claim", .code = "042137", .code_left = -1, .profile = "Mira", .sync_ago = 12, .queued = 0, .profile_url = "", .rec_seconds = 0, .rec_games = 0, .rec_trophies = 0, .welcome = 0, .popups = 0 };
	gwm_web_state_json(out, sizeof(out), &claim, "ru");
	CHECK(!strncmp(out, "{\"version\":\"" GWM_VERSION "\",\"state\":\"claim\",\"profile\":\"Mira\","
	                    "\"code\":\"042137\",\"qr\":[\"1111111", 64 + strlen(GWM_VERSION)));
	CHECK(strstr(out, "profileUrl") == NULL);
	/* Before the code arrives: the name alone. */
	claim.code[0] = 0;
	gwm_web_state_json(out, sizeof(out), &claim, "ru");
	CHECK_STR(out, "{\"version\":\"" GWM_VERSION "\",\"state\":\"claim\",\"profile\":\"Mira\",\"syncAgo\":12,"
	               "\"queued\":0,\"recorded\":{\"seconds\":0,\"games\":0,\"trophies\":0},\"popups\":false}");

	/* A newer payload is out: the header says so. */
	snprintf(bare.latest, sizeof(bare.latest), "%s", "1.3.1");
	bare.rec_seconds = -1;
	gwm_web_state_json(out, sizeof(out), &bare, "ru");
	CHECK_STR(out, "{\"version\":\"" GWM_VERSION "\",\"state\":\"linked\",\"syncAgo\":-1,\"queued\":0,\"latest\":\"1.3.1\",\"popups\":false}");

	/* How long the pairing code on show still lives. */
	v.code_left = 581;
	gwm_web_state_json(out, sizeof(out), &v, "ru");
	CHECK(strstr(out, "\"],\"codeLeft\":581,\"syncAgo\":-1") != NULL);

	/* The last sessions the site received, newest first. */
	bare.latest[0] = 0;
	snprintf(bare.recent[0].name, sizeof(bare.recent[0].name), "%s", "ASTRO BOT");
	bare.recent[0].seconds = 3540; bare.recent[0].ago = 600;
	snprintf(bare.recent[1].name, sizeof(bare.recent[1].name), "%s", "Say \"hi\"");
	bare.recent[1].seconds = 90; bare.recent[1].ago = 90000;
	bare.recent_count = 2;
	gwm_web_state_json(out, sizeof(out), &bare, "ru");
	CHECK_STR(out, "{\"version\":\"" GWM_VERSION "\",\"state\":\"linked\",\"syncAgo\":-1,\"queued\":0,"
	               "\"recent\":[{\"name\":\"ASTRO BOT\",\"seconds\":3540,\"ago\":600},"
	               "{\"name\":\"Say \\\"hi\\\"\",\"seconds\":90,\"ago\":90000}],\"popups\":false}");

	/* The Help screen's three QR codes. */
	n = gwm_web_help_json(out, sizeof(out));
	CHECK(n == strlen(out) && n > 0);
	CHECK(!strncmp(out, "{\"telegram\":[\"1111111", 21));
	CHECK(strstr(out, "\"],\"discord\":[\"1111111") != NULL);
	CHECK(strstr(out, "\"],\"github\":[\"1111111") != NULL);
	CHECK(!strcmp(out + n - 3, "\"]}"));

	/* The welcome screen, until it is read. */
	gwm_web_view_t welcome = { .state = "connecting", .code = "", .code_left = -1, .profile = "", .sync_ago = -1, .queued = 0, .profile_url = "", .rec_seconds = -1, .rec_games = -1, .rec_trophies = -1, .welcome = 1, .popups = 0 };
	gwm_web_state_json(out, sizeof(out), &welcome, "en");
	CHECK_STR(out, "{\"version\":\"" GWM_VERSION "\",\"state\":\"connecting\",\"syncAgo\":-1,\"queued\":0,\"welcome\":true,\"popups\":false}");

	/* The tile. */
	gwm_tile_param(out, sizeof(out), 7531);
	CHECK_STR(out, "{\"titleId\":\"GWMC00001\",\"applicationCategoryType\":65536,"
	               "\"deeplinkUri\":\"http://127.0.0.1:7531/\","
	               "\"localizedParameters\":{\"defaultLanguage\":\"en-US\",\"en-US\":{\"titleName\":\"gowithme.club\"}}}\n");
	CHECK(gwm_tile_param(out, 16, 7531) == 0);

	CHECK(gwm_tile_plan(0, 0, 0) == GWM_TILE_REGISTER);   /* first start */
	CHECK(gwm_tile_plan(0, 0, 1) == GWM_TILE_DELETED);    /* the person deleted it */
	CHECK(gwm_tile_plan(1, 1, 1) == GWM_TILE_KEEP);
	CHECK(gwm_tile_plan(1, 0, 1) == GWM_TILE_REGISTER);   /* new icon or port */
	CHECK(gwm_tile_plan(1, 1, 0) == GWM_TILE_REGISTER);   /* files written, register failed */

	/* Background blocks: a header; A three times; B and C as they are; then
	 * three blocks copied from three back. */
	unsigned char packed[GWM_TILE_PIC_HEAD + 20 + 36 + 8], wide[GWM_TILE_PIC_HEAD + 8 * 16];
	memset(packed, 'h', GWM_TILE_PIC_HEAD);
	unsigned char *p = packed + GWM_TILE_PIC_HEAD;
	p[0] = 3; p[1] = 0; p[2] = 0; p[3] = 0x80; memset(p + 4, 'A', 16); p += 20;
	p[0] = 2; p[1] = 0; p[2] = 0; p[3] = 0; memset(p + 4, 'B', 16); memset(p + 20, 'C', 16); p += 36;
	p[0] = 3; p[1] = 0; p[2] = 0; p[3] = 0x40; p[4] = 3; p[5] = 0; p[6] = 0; p[7] = 0;
	CHECK(gwm_tile_unpack(packed, sizeof(packed), wide, sizeof(wide)) == sizeof(wide));
	const char *blocks = "AAABCABC";
	for(int i = 0; i < 8; i++) CHECK(wide[GWM_TILE_PIC_HEAD + i * 16] == blocks[i] && wide[GWM_TILE_PIC_HEAD + i * 16 + 15] == blocks[i]);
	CHECK(wide[0] == 'h' && wide[GWM_TILE_PIC_HEAD - 1] == 'h');
	CHECK(gwm_tile_unpack(packed, sizeof(packed) - 1, wide, sizeof(wide)) == 0);  /* cut short */
	CHECK(gwm_tile_unpack(packed, sizeof(packed), wide, sizeof(wide) - 16) == 0); /* does not fit */
	p[4] = 6;                                                                     /* before the start */
	CHECK(gwm_tile_unpack(packed, sizeof(packed), wide, sizeof(wide)) == 0);

	/* The background in assets/ unpacks to a whole BC7 DDS. */
	static unsigned char file[256 * 1024], dds[GWM_TILE_PIC_SIZE];
	FILE *f = fopen("assets/pic0.dds.rle", "rb");
	size_t got = f ? fread(file, 1, sizeof(file), f) : 0;
	if(f) fclose(f);
	CHECK(got > GWM_TILE_PIC_HEAD && got < sizeof(file));
	CHECK(gwm_tile_unpack(file, got, dds, sizeof(dds)) == GWM_TILE_PIC_SIZE);
	CHECK(!memcmp(dds, "DDS ", 4) && !memcmp(dds + 84, "DX10", 4) && dds[128] == 98);

	return gwm_report("web+tile");
}
