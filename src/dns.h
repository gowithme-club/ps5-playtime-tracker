/* The server's address when the system's resolver does not find it.
 *
 * After one failed lookup the resolver of a process moves on to the console's
 * secondary DNS server and stays there until the process ends. A console that
 * filters names on itself often has 127.0.0.2 as the secondary, where nothing
 * answers: a tracker started before the filter would never reach the server
 * again. So a failed lookup is followed by a question of our own to the DNS
 * servers in the console's network settings, the primary first. No other
 * server is ever asked: what the console's owner filters stays filtered.
 *
 * libSceNetCtl, which knows those servers, is loaded only then, and its
 * functions are looked up by name: an import some firmware lacks would keep
 * the payload from starting. The calls run in a thread with a timeout, as the
 * user service's do (user.h).
 *
 * Building the question, reading the answer and asking one server are covered
 * by a host test.
 */

#ifndef GOWITHME_DNS_H
#define GOWITHME_DNS_H

#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdint.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#define GOWITHME_DNS_PORT     53
#define GOWITHME_DNS_WAIT_SEC 2
#define GOWITHME_DNS_MAX      512
#define GOWITHME_DNS_HEAD     12

/* A question for the IPv4 address of host. Returns its length, 0 if host is
 * no name. */
static size_t gowithme_dns_question(unsigned char *out, size_t size, const char *host, uint16_t id)
{
	size_t len = strlen(host), at = GOWITHME_DNS_HEAD;

	if(!len || len > 253 || at + len + 2 + 4 > size) return 0;

	memset(out, 0, GOWITHME_DNS_HEAD);
	out[0] = (unsigned char)(id >> 8);
	out[1] = (unsigned char)id;
	out[2] = 1; /* recursion wanted */
	out[5] = 1; /* one question */

	for(const char *p = host; ; )
	{
		size_t label = strcspn(p, ".");
		if(!label || label > 63) return 0;
		out[at++] = (unsigned char)label;
		memcpy(out + at, p, label);
		at += label;
		p += label;
		if(!*p) break;
		p++;
	}
	out[at++] = 0;
	out[at++] = 0; out[at++] = 1; /* type A */
	out[at++] = 0; out[at++] = 1; /* class IN */
	return at;
}

/* Past the name at `at`, 0 if it runs out of the packet. */
static size_t gowithme_dns_skip(const unsigned char *in, size_t len, size_t at)
{
	while(at < len)
	{
		if((in[at] & 0xc0) == 0xc0) return at + 2 <= len ? at + 2 : 0;
		if(!in[at]) return at + 1;
		at += 1 + (size_t)in[at];
	}
	return 0;
}

/* 1 and the address; 0 for a packet that does not answer this question; -1
 * for an answer without an address, 0.0.0.0 of a filter included. */
static int gowithme_dns_answer(const unsigned char *in, size_t len, const unsigned char *question, size_t question_len,
                          struct in_addr *out)
{
	if(len < question_len || memcmp(in, question, 2) || !(in[2] & 0x80)) return 0;
	if(in[3] & 0x0f) return -1;
	if(memcmp(in + GOWITHME_DNS_HEAD, question + GOWITHME_DNS_HEAD, question_len - GOWITHME_DNS_HEAD)) return 0;

	size_t at = question_len;
	for(int left = in[6] << 8 | in[7]; left > 0; left--)
	{
		at = gowithme_dns_skip(in, len, at);
		if(!at || at + 10 > len) return -1;

		int type = in[at] << 8 | in[at + 1], class = in[at + 2] << 8 | in[at + 3];
		size_t size = (size_t)(in[at + 8] << 8 | in[at + 9]);
		at += 10;
		if(at + size > len) return -1;
		if(type == 1 && class == 1 && size == 4)
		{
			memcpy(&out->s_addr, in + at, 4);
			return out->s_addr ? 1 : -1;
		}
		at += size;
	}
	return -1;
}

/* Asks one server. 1 and the address, 0 if it did not give one. */
static int gowithme_dns_ask_server(const char *host, struct in_addr server, uint16_t port, struct in_addr *out)
{
	static uint16_t asked = 0;
	unsigned char question[GOWITHME_DNS_MAX], in[GOWITHME_DNS_MAX];
	struct timeval wait = { GOWITHME_DNS_WAIT_SEC, 0 };
	struct sockaddr_in to;
	int found = 0;

	uint16_t id = (uint16_t)((unsigned)time(NULL) * 40503u + (unsigned)getpid() + ++asked);
	size_t len = gowithme_dns_question(question, sizeof(question), host, id);
	int s = len ? socket(AF_INET, SOCK_DGRAM, 0) : -1;
	if(s < 0) return 0;

	memset(&to, 0, sizeof(to));
	to.sin_family = AF_INET;
	to.sin_port = htons(port);
	to.sin_addr = server;

	/* Connected, so only this server's packets arrive. Without the timeout an
	 * answer that never comes would hold the poll loop. */
	if(setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &wait, sizeof(wait)) == 0 &&
	   connect(s, (struct sockaddr *)&to, sizeof(to)) == 0 && send(s, question, len, 0) == (ssize_t)len)
	{
		/* A few packets that are no answer are passed over. */
		for(int i = 0; i < 4 && !found; i++)
		{
			ssize_t n = recv(s, in, sizeof(in), 0);
			if(n <= 0) break;
			found = gowithme_dns_answer(in, (size_t)n, question, len, out);
		}
	}
	close(s);
	return found == 1;
}

#ifndef GOWITHME_HOST_TEST

#include <pthread.h>

#include <ps5/kernel.h>

#include "log.h"

#define GOWITHME_NETCTL_LIB       "/system/common/lib/libSceNetCtl.sprx"
#define GOWITHME_NETCTL_PRIMARY   17
#define GOWITHME_NETCTL_SECONDARY 18
#define GOWITHME_NETCTL_WAIT_S    3

int sceKernelLoadStartModule(const char *path, size_t args, const void *argp, uint32_t flags, void *opt, int *res);

/* One call at a time, and none after one that hung, so one set of these is
 * enough. */
static pthread_mutex_t gowithme_netctl_lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t gowithme_netctl_cond = PTHREAD_COND_INITIALIZER;
static int gowithme_netctl_done;
static struct in_addr gowithme_netctl_servers[2]; /* 0 where none is set */

static void *gowithme_netctl_worker(void *arg)
{
	(void)arg;
	static int (*init)(void) = NULL;
	static int (*get_info)(int, void *) = NULL;
	static int tried = 0;
	static const int codes[2] = { GOWITHME_NETCTL_PRIMARY, GOWITHME_NETCTL_SECONDARY };
	struct in_addr servers[2] = { { 0 }, { 0 } };

	if(!tried)
	{
		tried = 1;
		int handle = sceKernelLoadStartModule(GOWITHME_NETCTL_LIB, 0, NULL, 0, NULL, NULL);
		if(handle > 0)
		{
			init     = (void *)kernel_dynlib_dlsym(getpid(), (uint32_t)handle, "sceNetCtlInit");
			get_info = (void *)kernel_dynlib_dlsym(getpid(), (uint32_t)handle, "sceNetCtlGetInfo");
		}
		if(init) init();
		if(!get_info) gowithme_log("dns: no network settings on this firmware (module 0x%x)", handle);
	}

	for(int i = 0; get_info && i < 2; i++)
	{
		/* The answer is a union of 256 bytes at most, for DNS a string. */
		char info[512] = "";
		if(get_info(codes[i], info) != 0) continue;
		info[sizeof(info) - 1] = 0;
		if(!inet_aton(info, &servers[i])) servers[i].s_addr = 0;
	}

	pthread_mutex_lock(&gowithme_netctl_lock);
	memcpy(gowithme_netctl_servers, servers, sizeof(servers));
	gowithme_netctl_done = 1;
	pthread_cond_signal(&gowithme_netctl_cond);
	pthread_mutex_unlock(&gowithme_netctl_lock);
	return NULL;
}

/* The console's DNS servers. After a hang the thread is left behind and
 * nothing is asked again. */
static int gowithme_dns_servers(struct in_addr servers[2])
{
	static int alive = 1;
	if(!alive) return 0;

	pthread_t th;
	gowithme_netctl_done = 0;
	if(pthread_create(&th, NULL, gowithme_netctl_worker, NULL) != 0) return 0;
	pthread_detach(th);

	struct timespec until;
	clock_gettime(CLOCK_REALTIME, &until);
	until.tv_sec += GOWITHME_NETCTL_WAIT_S;

	pthread_mutex_lock(&gowithme_netctl_lock);
	while(!gowithme_netctl_done)
		if(pthread_cond_timedwait(&gowithme_netctl_cond, &gowithme_netctl_lock, &until) != 0) break;
	alive = gowithme_netctl_done;
	memcpy(servers, gowithme_netctl_servers, sizeof(gowithme_netctl_servers));
	pthread_mutex_unlock(&gowithme_netctl_lock);

	if(!alive) gowithme_log("dns: the network settings did not answer in %d s, continuing without them", GOWITHME_NETCTL_WAIT_S);
	return alive;
}

/* The address of host from the console's own DNS servers. 1 if found. */
static int gowithme_dns_ask(const char *host, struct in_addr *out)
{
	static int told = -1;
	struct in_addr servers[2] = { { 0 }, { 0 } };
	int found = 0;

	if(!gowithme_dns_servers(servers)) return 0;
	for(int i = 0; i < 2 && !found; i++)
	{
		if(!servers[i].s_addr || (i && servers[1].s_addr == servers[0].s_addr)) continue;
		found = gowithme_dns_ask_server(host, servers[i], GOWITHME_DNS_PORT, out);
	}

	/* Once per change: a console may stay like this for days. */
	if(found != told)
	{
		char first[INET_ADDRSTRLEN] = "-", second[INET_ADDRSTRLEN] = "-";
		if(servers[0].s_addr) inet_ntop(AF_INET, &servers[0], first, sizeof(first));
		if(servers[1].s_addr) inet_ntop(AF_INET, &servers[1], second, sizeof(second));
		gowithme_log("dns: the system found no address for %s; its servers %s and %s, asked directly, %s", host, first, second,
		        found ? "gave it" : "gave none");
		told = found;
	}
	return found;
}

#endif /* GOWITHME_HOST_TEST */

#endif /* GOWITHME_DNS_H */
