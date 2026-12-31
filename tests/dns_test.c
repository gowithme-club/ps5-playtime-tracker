/* The question, the answer and one server on this machine that answers as a
 * test says. */

#include "check.h"

#include <pthread.h>

#include "dns.h"

/* "gowithme.club" asked with id 0x1234, and an answer's tail for it. */
static const unsigned char ADDRESS[] = { 0xc0, 12, 0, 1, 0, 1, 0, 0, 1, 0x2c, 0, 4, 203, 0, 113, 7 };

/* An answer to `question` with `count` records from `tail`. */
static size_t answer(unsigned char *out, const unsigned char *question, size_t len, int flags, int count,
                     const void *tail, size_t tail_len)
{
	memcpy(out, question, len);
	out[2] = (unsigned char)(flags >> 8);
	out[3] = (unsigned char)flags;
	out[7] = (unsigned char)count;
	memcpy(out + len, tail, tail_len);
	return len + tail_len;
}

enum { SERVE_ADDRESS, SERVE_ECHO_FIRST, SERVE_FAILURE, SERVE_ZERO, SERVE_SILENCE };

static int server_fd, server_how;

static void *serve(void *arg)
{
	unsigned char in[512], out[512];
	struct sockaddr_in from;
	socklen_t from_len = sizeof(from);
	(void)arg;

	ssize_t n = recvfrom(server_fd, in, sizeof(in), 0, (struct sockaddr *)&from, &from_len);
	if(n <= 0 || server_how == SERVE_SILENCE) return NULL;

	unsigned char zero[sizeof(ADDRESS)];
	memcpy(zero, ADDRESS, sizeof(zero));
	memset(zero + sizeof(zero) - 4, 0, 4);

	/* A filter that hands the question itself back before the answer. */
	if(server_how == SERVE_ECHO_FIRST) sendto(server_fd, in, (size_t)n, 0, (struct sockaddr *)&from, from_len);
	size_t len = server_how == SERVE_FAILURE ? answer(out, in, (size_t)n, 0x8182, 0, "", 0)
		: answer(out, in, (size_t)n, 0x8180, 1, server_how == SERVE_ZERO ? zero : ADDRESS, sizeof(ADDRESS));
	sendto(server_fd, out, len, 0, (struct sockaddr *)&from, from_len);
	return NULL;
}

static int ask(int how, struct in_addr *out)
{
	struct sockaddr_in at;
	socklen_t at_len = sizeof(at);
	pthread_t th;

	memset(&at, 0, sizeof(at));
	at.sin_family = AF_INET;
	at.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	server_fd = socket(AF_INET, SOCK_DGRAM, 0);
	server_how = how;
	CHECK(bind(server_fd, (struct sockaddr *)&at, sizeof(at)) == 0);
	CHECK(getsockname(server_fd, (struct sockaddr *)&at, &at_len) == 0);
	pthread_create(&th, NULL, serve, NULL);

	int found = gowithme_dns_ask_server("gowithme.club", at.sin_addr, ntohs(at.sin_port), out);
	pthread_join(th, NULL);
	close(server_fd);
	return found;
}

int main(void)
{
	static const unsigned char want[] = "\x12\x34\x01\0\0\1\0\0\0\0\0\0\x08gowithme\x04" "club\0\0\1\0\1";
	unsigned char q[512], in[600];
	char text[INET_ADDRSTRLEN], label[80];
	struct in_addr got = { 0 };

	size_t len = gowithme_dns_question(q, sizeof(q), "gowithme.club", 0x1234);
	CHECK(len == sizeof(want) - 1 && !memcmp(q, want, len));
	CHECK(gowithme_dns_question(q, len, "gowithme.club", 0x1234) == len);
	CHECK(gowithme_dns_question(q, len - 1, "gowithme.club", 0x1234) == 0);
	CHECK(gowithme_dns_question(in, sizeof(in), "", 1) == 0);
	CHECK(gowithme_dns_question(in, sizeof(in), "a..b", 1) == 0);
	CHECK(gowithme_dns_question(in, sizeof(in), "a.", 1) == 0);
	memset(label, 'a', 64);
	label[64] = 0;
	CHECK(gowithme_dns_question(in, sizeof(in), label, 1) == 0);

	size_t n = answer(in, q, len, 0x8180, 1, ADDRESS, sizeof(ADDRESS));
	CHECK(gowithme_dns_answer(in, n, q, len, &got) == 1);
	CHECK_STR(inet_ntop(AF_INET, &got, text, sizeof(text)), "203.0.113.7");
	/* Cut anywhere, it is never read past its end nor taken for an address. */
	for(size_t cut = 0; cut < n; cut++) CHECK(gowithme_dns_answer(in, cut, q, len, &got) != 1);

	/* An alias before the address. */
	unsigned char alias[64] = { 0xc0, 12, 0, 5, 0, 1, 0, 0, 1, 0x2c, 0, 6, 3, 'w', 'w', 'w', 0xc0, 12 };
	memcpy(alias + 18, ADDRESS, sizeof(ADDRESS));
	n = answer(in, q, len, 0x8180, 2, alias, 18 + sizeof(ADDRESS));
	CHECK(gowithme_dns_answer(in, n, q, len, &got) == 1);

	/* Another question's answer, and the question itself coming back. */
	n = answer(in, q, len, 0x8180, 1, ADDRESS, sizeof(ADDRESS));
	in[1] ^= 1;
	CHECK(gowithme_dns_answer(in, n, q, len, &got) == 0);
	CHECK(gowithme_dns_answer(q, len, q, len, &got) == 0);
	n = answer(in, q, len, 0x8180, 1, ADDRESS, sizeof(ADDRESS));
	in[14] ^= 1;
	CHECK(gowithme_dns_answer(in, n, q, len, &got) == 0);

	CHECK(ask(SERVE_ADDRESS, &got) == 1);
	CHECK_STR(inet_ntop(AF_INET, &got, text, sizeof(text)), "203.0.113.7");
	CHECK(ask(SERVE_ECHO_FIRST, &got) == 1);
	CHECK(ask(SERVE_FAILURE, &got) == 0);
	CHECK(ask(SERVE_ZERO, &got) == 0);

	time_t from = time(NULL);
	CHECK(ask(SERVE_SILENCE, &got) == 0);
	CHECK(time(NULL) - from <= GOWITHME_DNS_WAIT_SEC + 1);

	return gowithme_report("dns");
}
