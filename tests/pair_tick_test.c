/* A pairing step against a server that takes its time to fail: the clock moves
 * while the request runs, as it does on the console. */

#include "check.h"

#include <stdint.h>

#include "config.h"
#include "console.h"

#undef GOWITHME_HOST_TEST
#define GOWITHME_CLOCK_H
#define GOWITHME_HTTP_H
#define GOWITHME_LOG_H
#define GOWITHME_TR(id) #id

static int64_t clock_now = 1000;
static int request_takes, request_status, requests;
static const char *request_answer = "";

static int64_t gowithme_now_raw(void) { return clock_now; }
static int64_t gowithme_now(void) { return clock_now; }
static void gowithme_log(const char *fmt, ...) { (void)fmt; }
static void gowithme_alert(const char *fmt, ...) { (void)fmt; }
static const char *gowithme_console_name(void) { return "PS5-123"; }
static const char *gowithme_console_id(void) { return ""; }

static int gowithme_http_request(const gowithme_config_t *cfg, const char *path, const char *body, size_t body_len,
                            const char *token, char *out, size_t out_size)
{
	(void)cfg; (void)path; (void)body; (void)body_len; (void)token;
	requests++;
	clock_now += request_takes;
	snprintf(out, out_size, "%s", request_answer);
	return request_status;
}

#include "pair.h"

int main(void)
{
	gowithme_config_t cfg;
	gowithme_pair_t p;

	memset(&cfg, 0, sizeof(cfg));
	memset(&p, 0, sizeof(p));

	/* A request that fails later than the pause between requests is long:
	 * the pause still follows it, and the page says there is no connection. */
	request_takes = GOWITHME_PAIR_RETRY_SEC + 15;
	request_status = -3;
	CHECK(gowithme_pair_tick(&p, &cfg, "", 1) == 0);
	CHECK(requests == 1 && !p.active);
	CHECK(p.next_start == clock_now + GOWITHME_PAIR_RETRY_SEC);
	CHECK(p.failed == -3);
	gowithme_pair_tick(&p, &cfg, "", 1);
	CHECK(requests == 1);

	/* The connection is back: a code with the next request. */
	clock_now = p.next_start;
	request_takes = 1;
	request_status = 200;
	request_answer = "{\"code\":\"123456\",\"secret\":\"s\",\"interval\":5}";
	gowithme_pair_tick(&p, &cfg, "", 1);
	CHECK(requests == 2 && p.active && !p.failed);
	CHECK_STR(p.code, "123456");

	/* Lost while the code is on show: it stays, with a pause after the failure. */
	clock_now = p.next_poll;
	request_takes = 40;
	request_status = -3;
	gowithme_pair_tick(&p, &cfg, "", 1);
	CHECK(requests == 3 && p.active);
	CHECK(p.next_poll == clock_now + 30);

	return gowithme_report("pair_tick");
}
