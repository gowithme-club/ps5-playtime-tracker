#include "check.h"
#include "config.h"
#include "console.h"
#include "pair.h"

int main(void)
{
	gowithme_pair_t p;
	char token[GOWITHME_TOKEN_MAX], out[1024];

	memset(&p, 0, sizeof(p));
	CHECK(gowithme_pair_parse_start("{\"code\":\"042917\",\"secret\":\"s3cr3t-_x\",\"expiresAt\":\"2026-10-07T18:10:00.000Z\",\"interval\":5}", &p));
	CHECK(p.code_until == 1791396600); /* 2026-10-07T18:10:00Z */
	CHECK_STR(p.code, "042917");
	CHECK_STR(p.secret, "s3cr3t-_x");
	CHECK(p.interval == 5);

	/* No interval, or an absurd one: five seconds. */
	CHECK(gowithme_pair_parse_start("{\"code\":\"123456\",\"secret\":\"a\",\"interval\":9999}", &p) && p.interval == 5);
	CHECK(!gowithme_pair_parse_start("{\"code\":\"12345\",\"secret\":\"a\"}", &p));
	CHECK(!gowithme_pair_parse_start("{\"error\":\"This platform does not pair by code\"}", &p));

	CHECK(gowithme_pair_parse_poll("{\"status\":\"pending\",\"code\":\"123456\"}", "sec", token, sizeof(token)) == 0);
	/* A server without tokens: the key is the console's own secret. */
	CHECK(gowithme_pair_parse_poll("{\"status\":\"paired\",\"deviceId\":\"ps5-cfw-x\"}", "s3cr3t-_x", token, sizeof(token)) == 1);
	CHECK_STR(token, "s3cr3t-_x");
	/* An early server version sent a token: use it. */
	CHECK(gowithme_pair_parse_poll("{\"status\":\"paired\",\"token\":\"tok_ABC-123\",\"deviceId\":\"ps5-cfw-x\"}", "sec", token, sizeof(token)) == 1);
	CHECK_STR(token, "tok_ABC-123");
	CHECK(gowithme_pair_parse_poll("{\"error\":\"Unknown pairing\"}", "sec", token, sizeof(token)) == -1);

	/* Codes are taken for a window that opens with the first one. */
	memset(&p, 0, sizeof(p));
	p.next_start = 100;
	CHECK(gowithme_pair_may_start(&p, 50) == 0);
	CHECK(gowithme_pair_may_start(&p, 100) == 1);
	/* No code yet (server unreachable): retries never run out. */
	CHECK(gowithme_pair_may_start(&p, 100 + 10 * GOWITHME_PAIR_WINDOW_SEC) == 1);
	p.window_end = 1000 + GOWITHME_PAIR_WINDOW_SEC;
	CHECK(gowithme_pair_may_start(&p, 1000 + GOWITHME_PAIR_WINDOW_SEC - 1) == 1);
	CHECK(gowithme_pair_may_start(&p, 1000 + GOWITHME_PAIR_WINDOW_SEC) == -1);
	/* Unlinked on the site: no codes until the next start. */
	memset(&p, 0, sizeof(p));
	p.done = 1;
	CHECK(gowithme_pair_may_start(&p, 0) == -1);

	size_t n = gowithme_pair_start_body(out, sizeof(out), "Player", "PS5-123", "00112233445566778899aabbccddeeff");
	CHECK(n == strlen(out));
	CHECK_STR(out, "{\"platform\":\"ps5-cfw\",\"device\":\"PS5-123\","
	               "\"consoleId\":\"00112233445566778899aabbccddeeff\",\"profile\":\"Player\"}");
	gowithme_pair_start_body(out, sizeof(out), "", "", "");
	CHECK_STR(out, "{\"platform\":\"ps5-cfw\"}");

	/* The token becomes the first line, the old one is dropped, the rest stays. */
	n = gowithme_cfg_with("# my config\ntoken = old\naccount = Player\n  token=older\nhost = 10.0.0.1", "token", "new", out, sizeof(out));
	CHECK(n == strlen(out));
	CHECK_STR(out, "token = new\n# my config\naccount = Player\nhost = 10.0.0.1\n");

	/* An empty config gives one line. And tokens = ... is not a token. */
	gowithme_cfg_with("", "token", "t", out, sizeof(out));
	CHECK_STR(out, "token = t\n");
	gowithme_cfg_with("tokens = 1\n", "token", "t", out, sizeof(out));
	CHECK_STR(out, "token = t\ntokens = 1\n");

	/* The result parses back. */
	gowithme_config_t c;

	/* An empty key (rejected by the server): config without a key, the rest intact. */
	gowithme_cfg_with("token = old\naccount = Player\n", "token", "", out, sizeof(out));
	gowithme_cfg_parse(&c, out);
	CHECK(!c.valid);
	CHECK_STR(c.account, "Player");

	gowithme_cfg_with("account = Player\n", "token", "abc", out, sizeof(out));
	gowithme_cfg_parse(&c, out);
	CHECK(c.valid);
	CHECK_STR(c.token, "abc");
	CHECK_STR(c.account, "Player");

	/* The page's switch: the key goes first, popupsx is another key, the token stays. */
	gowithme_cfg_with("token = abc\npopups = true\npopupsx = 1\n", "popups", "false", out, sizeof(out));
	CHECK_STR(out, "popups = false\ntoken = abc\npopupsx = 1\n");
	gowithme_cfg_parse(&c, out);
	CHECK(c.valid);
	CHECK(!c.popups);

	/* The console name, identifier and firmware go into the heartbeat body; empty ones are not sent. */
	gowithme_build_heartbeat(out, sizeof(out), "2026-10-07T21:35:18Z", "PS5-123", "00112233445566778899aabbccddeeff",
	                    "13.40", "", 0, NULL, 0, "", "");
	CHECK_STR(out, "{\"sentAt\":\"2026-10-07T21:35:18Z\",\"deviceName\":\"PS5-123\","
	               "\"consoleId\":\"00112233445566778899aabbccddeeff\",\"system\":{\"firmware\":\"13.40\"},"
	               "\"current\":[]}");
	gowithme_build_heartbeat(out, sizeof(out), "2026-10-07T21:35:18Z", "", "", "", "", 1, NULL, 0, "", "");
	CHECK_STR(out, "{\"sentAt\":\"2026-10-07T21:35:18Z\",\"current\":[]}");
	/* The open profile, and whether the tile is on screen to show its code. */
	gowithme_build_heartbeat(out, sizeof(out), "2026-10-07T21:35:18Z", "", "", "", "Mira", 0, NULL, 0, "", "");
	CHECK_STR(out, "{\"sentAt\":\"2026-10-07T21:35:18Z\",\"foregroundAccount\":\"Mira\",\"current\":[]}");
	/* Every player of a co-op game, each from when they came in. */
	gowithme_hb_player_t players[2] = { { "Mira", "2026-10-07T21:30:00Z" }, { "Fire", "2026-10-07T21:31:10Z" } };
	gowithme_build_heartbeat(out, sizeof(out), "2026-10-07T21:35:18Z", "", "", "", "Mira", 1, players, 2, "PPSA92006",
	                    "Burnout Revenge");
	CHECK_STR(out, "{\"sentAt\":\"2026-10-07T21:35:18Z\",\"foregroundAccount\":\"Mira\",\"profileCodeWanted\":true,"
	               "\"current\":[{\"account\":\"Mira\",\"titleId\":\"PPSA92006\",\"titleName\":\"Burnout Revenge\","
	               "\"platform\":\"ps5-cfw\",\"startedAt\":\"2026-10-07T21:30:00Z\"},"
	               "{\"account\":\"Fire\",\"titleId\":\"PPSA92006\",\"titleName\":\"Burnout Revenge\","
	               "\"platform\":\"ps5-cfw\",\"startedAt\":\"2026-10-07T21:31:10Z\"}]}");

	/* The firmware as people name it, from the kernel's BCD version word. */
	char fw[GOWITHME_FIRMWARE_LEN];
	CHECK(gowithme_firmware_format(0x13400000u, fw));
	CHECK_STR(fw, "13.40");
	CHECK(gowithme_firmware_format(0x04030000u, fw));
	CHECK_STR(fw, "4.03");
	CHECK(gowithme_firmware_format(0x10010002u, fw));
	CHECK_STR(fw, "10.01");
	CHECK(!gowithme_firmware_format(0, fw));
	CHECK_STR(fw, "");
	CHECK(!gowithme_firmware_format(0x0A000000u, fw));
	CHECK(!gowithme_firmware_format(0x041A0000u, fw));

	/* SHA-256 against the standard vectors: one block, the empty input, two blocks of padding. */
	uint8_t digest[GOWITHME_SHA256_LEN];
	char hex[65];
	const char *vectors[][2] = {
		{ "abc", "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad" },
		{ "", "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855" },
		{ "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq",
		  "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1" },
	};
	for(size_t i = 0; i < sizeof(vectors) / sizeof(vectors[0]); i++)
	{
		gowithme_sha256((const uint8_t *)vectors[i][0], strlen(vectors[i][0]), digest);
		for(int k = 0; k < GOWITHME_SHA256_LEN; k++) snprintf(hex + k * 2, 3, "%02x", digest[k]);
		CHECK_STR(hex, vectors[i][1]);
	}

	/* The console identifier: 32 hex characters of a prefixed hash; no identifier from zeros. */
	uint8_t psid[GOWITHME_OPENPSID_LEN], zeros[GOWITHME_OPENPSID_LEN] = { 0 };
	char id[GOWITHME_CONSOLE_ID_LEN];
	for(int i = 0; i < GOWITHME_OPENPSID_LEN; i++) psid[i] = (uint8_t)i;
	CHECK(gowithme_console_id_hash(psid, id) == 1);
	CHECK_STR(id, "e547e82517de890aa1894d27afe2ed54");
	CHECK(gowithme_console_id_hash(zeros, id) == 0);
	CHECK_STR(id, "");

	return gowithme_report("pair");
}
