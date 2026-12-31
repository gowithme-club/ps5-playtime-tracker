/* A minimal HTTP client.
 *
 * Exactly what the ingest API needs: POST with a JSON body, Authorization,
 * a mandatory Content-Length, HTTP/1.1, Connection: close. Plain HTTP: the
 * PS5 has TLS (libSceSsl), but the server accepts HTTP and the device key is
 * the only secret on the wire.
 *
 * Request building and status parsing are pure, covered by a host test.
 */

#ifndef GOWITHME_HTTP_H
#define GOWITHME_HTTP_H

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "version.h"

/* The server shows this value next to the device. It knows the platform
 * from the token, so this is the bare version. */
#define GOWITHME_CLIENT_ID  GOWITHME_VERSION
#define GOWITHME_USER_AGENT GOWITHME_PRODUCT "-ps5/" GOWITHME_VERSION

#define GOWITHME_HTTP_HEAD_MAX 768
#define GOWITHME_TOKEN_HEADER_MAX 192

/* The poll loop is single-threaded: while it waits on the network, nothing
 * watches the game. Ten seconds is enough even for slow Wi-Fi. */
#define GOWITHME_HTTP_TIMEOUT_SEC 10

/* Negative codes are ours, not the server's. */
#define GOWITHME_HTTP_ERR_SOCKET  (-1)
#define GOWITHME_HTTP_ERR_RESOLVE (-2)
#define GOWITHME_HTTP_ERR_CONNECT (-3)
#define GOWITHME_HTTP_ERR_SEND    (-4)
#define GOWITHME_HTTP_ERR_RECV    (-5)
#define GOWITHME_HTTP_ERR_PARSE   (-6)

static size_t gowithme_build_request(char *out, size_t out_size,
                                const char *path, const char *host,
                                uint16_t port, const char *token,
                                size_t body_len)
{
	char hostport[128];

	/* A non-default port belongs in Host. */
	if(port != 80) snprintf(hostport, sizeof(hostport), "%s:%u", host, (unsigned)port);
	else           snprintf(hostport, sizeof(hostport), "%s", host);

	/* No token means a pairing request (pair.h): the server takes those
	 * without Authorization and would treat an empty Bearer as a bad token. */
	char auth[GOWITHME_TOKEN_HEADER_MAX] = "";
	if(token && token[0]) snprintf(auth, sizeof(auth), "Authorization: Bearer %s\r\n", token);

	int n = snprintf(out, out_size,
	                 "POST %s HTTP/1.1\r\n"
	                 "Host: %s\r\n"
	                 "%s"
	                 "User-Agent: " GOWITHME_USER_AGENT "\r\n"
	                 "X-Client-Version: " GOWITHME_CLIENT_ID "\r\n"
	                 "Content-Type: application/json\r\n"
	                 "Content-Length: %zu\r\n"
	                 "Connection: close\r\n"
	                 "\r\n",
	                 path, hostport, auth, body_len);

	if(n < 0 || (size_t)n >= out_size) return 0;
	return (size_t)n;
}

/* "HTTP/1.1 200 OK" -> 200. */
static int gowithme_parse_status(const char *resp, size_t len)
{
	if(len < 12 || strncmp(resp, "HTTP/", 5) != 0) return GOWITHME_HTTP_ERR_PARSE;

	const char *p = resp, *stop = resp + len;

	while(p < stop && *p != ' ') p++;
	while(p < stop && *p == ' ') p++;

	int code = 0, digits = 0;
	while(p < stop && *p >= '0' && *p <= '9' && digits < 3)
	{
		code = code * 10 + (*p++ - '0');
		digits++;
	}

	return (digits == 3) ? code : GOWITHME_HTTP_ERR_PARSE;
}

/* What the page shows for support (web.h) when a request came to nothing:
 * "net 2" for the errors above, "HTTP 503" for the server's own, "body" for a
 * 200 with something else inside. PS3's installer writes them the same. */
static void gowithme_http_error(char *out, size_t size, int status)
{
	if(status < 0)          snprintf(out, size, "net %d", -status);
	else if(status == 200)  snprintf(out, size, "body");
	else                    snprintf(out, size, "HTTP %d", status);
}

#ifndef GOWITHME_HOST_TEST

#include <netdb.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <unistd.h>

#include "clock.h"
#include "config.h"
#include "dns.h"

/* Where the server is: 0, or -1 if nobody knows. */
static int gowithme_http_address(const gowithme_config_t *cfg, struct sockaddr_in *to)
{
	struct addrinfo hints, *res = NULL;
	char port[8];

	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	snprintf(port, sizeof(port), "%u", (unsigned)cfg->port);

	memset(to, 0, sizeof(*to));
	if(getaddrinfo(cfg->host, port, &hints, &res) == 0 && res)
	{
		memcpy(to, res->ai_addr, sizeof(*to));
		freeaddrinfo(res);
		return 0;
	}

	to->sin_family = AF_INET;
	to->sin_port = htons(cfg->port);
	return gowithme_dns_ask(cfg->host, &to->sin_addr) ? 0 : -1;
}

/* `until` is the raw time the whole request must be over by; 0 for none. */
static int gowithme_send_all(int s, const char *buf, size_t len, int64_t until)
{
	while(len)
	{
		if(until && gowithme_now_raw() > until) return -1;
		/* In pieces, so a slow link is noticed between them. */
		ssize_t n = send(s, buf, len > 16384 ? 16384 : len, 0);
		if(n <= 0) return -1;
		buf += n;
		len -= (size_t)n;
	}
	return 0;
}

/* Sends the body and returns the HTTP status or GOWITHME_HTTP_ERR_*. If out is
 * given, the response body goes there (cut to the buffer size). Headers are
 * always read in full, since Date comes from them. timeout_sec is for one
 * socket call, total_sec for the whole request (0: no such limit). */
static int gowithme_http_request_in(const gowithme_config_t *cfg, const char *path,
                               const char *body, size_t body_len,
                               const char *token, char *out, size_t out_size, int timeout_sec, int total_sec)
{
	struct sockaddr_in to;
	int64_t until = total_sec ? gowithme_now_raw() + total_sec : 0;
	char head[GOWITHME_HTTP_HEAD_MAX];
	char resp[8192];

	if(gowithme_http_address(cfg, &to) != 0) return GOWITHME_HTTP_ERR_RESOLVE;

	int s = socket(AF_INET, SOCK_STREAM, 0);
	if(s < 0) return GOWITHME_HTTP_ERR_SOCKET;

	struct timeval tv = { timeout_sec, 0 };
	setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
	setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
	/* On FreeBSD SO_SNDTIMEO does not limit connect(). The PS5 accepts this
	 * option but still holds an address that never answers for 75 seconds. */
	setsockopt(s, IPPROTO_TCP, TCP_KEEPINIT, &timeout_sec, sizeof(timeout_sec));

	if(connect(s, (struct sockaddr *)&to, sizeof(to)) < 0) { close(s); return GOWITHME_HTTP_ERR_CONNECT; }

	size_t head_len = gowithme_build_request(head, sizeof(head), path, cfg->host,
	                                    cfg->port, token, body_len);

	if(!head_len || gowithme_send_all(s, head, head_len, until) < 0 ||
	   (body_len && gowithme_send_all(s, body, body_len, until) < 0))
	{
		close(s);
		return GOWITHME_HTTP_ERR_SEND;
	}

	/* With Connection: close the server closes the connection itself, so the
	 * body is read to the end of the stream. Without out, only the headers. */
	size_t got = 0;
	while(got < sizeof(resp) - 1)
	{
		ssize_t n = recv(s, resp + got, sizeof(resp) - 1 - got, 0);
		if(n <= 0) break;
		got += (size_t)n;
		resp[got] = 0;
		if(until && gowithme_now_raw() > until) break;
		if(!out && strstr(resp, "\r\n\r\n")) break;
	}
	close(s);

	if(!got) return GOWITHME_HTTP_ERR_RECV;
	resp[got] = 0;

	if(out && out_size)
	{
		const char *b = strstr(resp, "\r\n\r\n");
		snprintf(out, out_size, "%s", b ? b + 4 : "");
	}

	gowithme_clock_sync(resp, got, gowithme_now_raw());
	return gowithme_parse_status(resp, got);
}

static int gowithme_http_request(const gowithme_config_t *cfg, const char *path,
                            const char *body, size_t body_len,
                            const char *token, char *out, size_t out_size)
{
	return gowithme_http_request_in(cfg, path, body, body_len, token, out, out_size, GOWITHME_HTTP_TIMEOUT_SEC, 0);
}

static int gowithme_http_post(const gowithme_config_t *cfg, const char *path,
                         const char *body, size_t body_len)
{
	return gowithme_http_request(cfg, path, body, body_len, cfg->token, NULL, 0);
}

#endif /* GOWITHME_HOST_TEST */

#endif /* GOWITHME_HTTP_H */
