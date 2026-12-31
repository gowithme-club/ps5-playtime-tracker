/* A request when the system's resolver finds nothing: the console's own DNS
 * servers are asked, and their address is the one connected to. */

#include "check.h"

#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <pthread.h>
#include <stdint.h>
#include <sys/socket.h>
#include <unistd.h>

#include "config.h"

#undef GOWITHME_HOST_TEST
#define GOWITHME_CLOCK_H
#define GOWITHME_DNS_H
#ifndef TCP_KEEPINIT
#define TCP_KEEPINIT TCP_KEEPALIVE
#endif

static int system_finds, dns_finds, dns_asked;

static int64_t gowithme_now_raw(void) { return 1000; }
static void gowithme_clock_sync(const char *resp, size_t len, int64_t now) { (void)resp; (void)len; (void)now; }

static int gowithme_dns_ask(const char *host, struct in_addr *out)
{
	CHECK_STR(host, "gowithme.club");
	dns_asked++;
	if(dns_finds) out->s_addr = htonl(INADDR_LOOPBACK);
	return dns_finds;
}

static int fake_getaddrinfo(const char *host, const char *port, const struct addrinfo *hints, struct addrinfo **res)
{
	(void)host;
	return system_finds ? getaddrinfo("127.0.0.1", port, hints, res) : EAI_FAIL;
}
#define getaddrinfo fake_getaddrinfo

#include "http.h"

static int server_fd;

static void *serve(void *arg)
{
	char in[2048];
	(void)arg;
	for(int i = 0; i < 2; i++)
	{
		int s = accept(server_fd, NULL, NULL);
		if(s < 0) return NULL;
		if(recv(s, in, sizeof(in), 0) > 0) send(s, "HTTP/1.1 200 OK\r\n\r\nhello", 24, 0);
		close(s);
	}
	return NULL;
}

int main(void)
{
	gowithme_config_t cfg;
	struct sockaddr_in at;
	socklen_t at_len = sizeof(at);
	char empty[] = "", out[64] = "";
	pthread_t th;

	memset(&at, 0, sizeof(at));
	at.sin_family = AF_INET;
	at.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	server_fd = socket(AF_INET, SOCK_STREAM, 0);
	CHECK(bind(server_fd, (struct sockaddr *)&at, sizeof(at)) == 0 && listen(server_fd, 2) == 0);
	CHECK(getsockname(server_fd, (struct sockaddr *)&at, &at_len) == 0);
	pthread_create(&th, NULL, serve, NULL);

	gowithme_cfg_parse(&cfg, empty);
	cfg.port = ntohs(at.sin_port);

	/* The system finds it: nobody else is asked. */
	system_finds = 1;
	CHECK(gowithme_http_request(&cfg, "/x", "{}", 2, NULL, out, sizeof(out)) == 200);
	CHECK(dns_asked == 0);
	CHECK_STR(out, "hello");

	system_finds = 0;
	dns_finds = 1;
	out[0] = 0;
	CHECK(gowithme_http_request(&cfg, "/x", "{}", 2, NULL, out, sizeof(out)) == 200);
	CHECK(dns_asked == 1);
	CHECK_STR(out, "hello");
	pthread_join(th, NULL);
	close(server_fd);

	dns_finds = 0;
	CHECK(gowithme_http_request(&cfg, "/x", "{}", 2, NULL, out, sizeof(out)) == GOWITHME_HTTP_ERR_RESOLVE);
	CHECK(dns_asked == 2);

	/* Found, but nobody is there any more. */
	dns_finds = 1;
	CHECK(gowithme_http_request(&cfg, "/x", "{}", 2, NULL, out, sizeof(out)) == GOWITHME_HTTP_ERR_CONNECT);

	return gowithme_report("http_dns");
}
