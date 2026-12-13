/* Starting with the console: Payload Manager's autoload list.
 *
 * Payload Manager runs the payloads on its list when the console starts.
 * Someone who loaded the tracker from it once wants it there from then on,
 * so the tracker adds itself to the end of the list the first time it runs,
 * says so, and never does it by itself again: removing it in Payload Manager
 * or with the switch on the tile's page holds.
 *
 * The list is Payload Manager's, so it is read and written through its own
 * API on port 8084, the one its page uses:
 *
 *   GET  /get_config   {"AUTOLOAD_ENABLED":true,"AUTOLOAD_LIST":"a,!1000,b",...}
 *   POST /set_config   any of those keys, with the header X-PLDMGR-Request: 1
 *
 * An entry is a payload's slot, the folder it was installed to under
 * /data/pldmgr/payloads ("local/gowithme.club"), or a pause in milliseconds
 * ("!1000"). The tracker's slot is the folder that holds its file, whatever
 * the person named it.
 *
 * Adding by itself needs autoload already on: the master switch is the
 * person's. The page's switch is the person asking, so it turns autoload on
 * as well. Without Payload Manager, or with its API off, nothing is known
 * and the page shows no switch.
 *
 * Editing the list is pure, covered by a host test.
 */

#ifndef GWM_AUTOLOAD_H
#define GWM_AUTOLOAD_H

#include <stdio.h>
#include <string.h>

#include "json.h"

#define GWM_AUTOLOAD_LIST_MAX 2048
#define GWM_AUTOLOAD_SLOT_MAX 128

/* The pause Payload Manager's page puts between two payloads. */
#define GWM_AUTOLOAD_PAUSE "!1000"

/* Whether slot is an entry of the comma-separated list. */
static int gwm_autoload_has(const char *list, const char *slot)
{
	size_t sl = strlen(slot);

	for(const char *p = list; *p;)
	{
		const char *e = strchr(p, ',');
		size_t len = e ? (size_t)(e - p) : strlen(p);
		if(len == sl && !memcmp(p, slot, sl)) return 1;
		if(!e) break;
		p = e + 1;
	}
	return 0;
}

/* The list with slot at its end, after a pause when something runs before
 * it. Returns the length, 0 if it does not fit. */
static size_t gwm_autoload_with(const char *list, const char *slot, char *out, size_t size)
{
	int n = list[0] ? snprintf(out, size, "%s," GWM_AUTOLOAD_PAUSE ",%s", list, slot)
	                : snprintf(out, size, "%s", slot);
	return n < 0 || (size_t)n >= size ? 0 : (size_t)n;
}

/* The list without slot and without the pause that led to it. Returns the
 * length; out is at least as large as the list. */
static size_t gwm_autoload_without(const char *list, const char *slot, char *out, size_t size)
{
	size_t sl = strlen(slot), n = 0, last = 0;
	int last_pause = 0;

	if(!size) return 0;
	out[0] = 0;

	for(const char *p = list; *p;)
	{
		const char *e = strchr(p, ',');
		size_t len = e ? (size_t)(e - p) : strlen(p);

		if(len == sl && !memcmp(p, slot, sl))
		{
			if(last_pause) n = last;
			last_pause = 0;
		}
		else if(len && n + len + 2 <= size)
		{
			last = n;
			if(n) out[n++] = ',';
			memcpy(out + n, p, len);
			n += len;
			last_pause = p[0] == '!';
		}
		out[n] = 0;

		if(!e) break;
		p = e + 1;
	}
	return n;
}

/* Payload Manager's answer to /get_config. Returns 1 if it names the list
 * and the list fits: one cut short would be written back short. */
static int gwm_autoload_parse(const char *json, int *enabled, char *list, size_t size)
{
	*enabled = 0;
	if(!gwm_json_get_str(json, "AUTOLOAD_LIST", list, size)) return 0;
	if(strlen(list) + 8 >= size) return 0;
	gwm_json_get_bool(json, "AUTOLOAD_ENABLED", enabled);
	return 1;
}

/* The body for /set_config: the list, and autoload turned on if enable. */
static size_t gwm_autoload_body(char *out, size_t size, const char *list, int enable)
{
	char *p = out, *end = out + size;

	p = gwm_lit(p, end, "{");
	p = gwm_json_kv(p, end, "AUTOLOAD_LIST", list);
	if(enable) p = gwm_lit(p, end, ",\"AUTOLOAD_ENABLED\":true");
	p = gwm_lit(p, end, "}");
	return p < end ? (size_t)(p - out) : 0;
}

/* Whether a file in a slot's folder is the tracker's. */
static int gwm_autoload_is_ours(const char *name)
{
	size_t len = strlen(name);
	return !strncmp(name, GWM_PRODUCT, sizeof(GWM_PRODUCT) - 1) && len > 4 && !strcmp(name + len - 4, ".elf");
}

#ifndef GWM_HOST_TEST

#include <arpa/inet.h>
#include <dirent.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include "http.h"
#include "log.h"

#define GWM_PLDMGR_PORT     8084
#define GWM_PLDMGR_PAYLOADS "/data/pldmgr/payloads"

/* The file that says the tracker has put itself on the list once. */
#define GWM_AUTOLOAD_FILE GWM_DATA_DIR "/autoload.txt"

/* One request to Payload Manager on this console; body NULL for a GET. The
 * answer's body goes to out. Returns the HTTP status or GWM_HTTP_ERR_*.
 * Apart from http.h on purpose: that one sets the clock by the answer. */
static int gwm_pldmgr_request(const char *path, const char *body, char *out, size_t size)
{
	static char resp[GWM_AUTOLOAD_LIST_MAX + 2048];
	char head[256];
	struct sockaddr_in to;
	struct timeval tv = { 3, 0 };
	size_t body_len = body ? strlen(body) : 0, got = 0;

	int s = socket(AF_INET, SOCK_STREAM, 0);
	if(s < 0) return GWM_HTTP_ERR_SOCKET;

	memset(&to, 0, sizeof(to));
	to.sin_family = AF_INET;
	to.sin_port = htons(GWM_PLDMGR_PORT);
	to.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
	setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
	setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

	if(connect(s, (struct sockaddr *)&to, sizeof(to)) < 0) { close(s); return GWM_HTTP_ERR_CONNECT; }

	int n = snprintf(head, sizeof(head),
	                 "%s %s HTTP/1.1\r\nHost: 127.0.0.1:%d\r\nX-PLDMGR-Request: 1\r\n"
	                 "Content-Type: application/json\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n",
	                 body ? "POST" : "GET", path, GWM_PLDMGR_PORT, body_len);

	if(gwm_send_all(s, head, (size_t)n, 0) < 0 || (body_len && gwm_send_all(s, body, body_len, 0) < 0))
	{
		close(s);
		return GWM_HTTP_ERR_SEND;
	}

	while(got < sizeof(resp) - 1)
	{
		ssize_t r = recv(s, resp + got, sizeof(resp) - 1 - got, 0);
		if(r <= 0) break;
		got += (size_t)r;
	}
	close(s);
	resp[got] = 0;
	if(!got) return GWM_HTTP_ERR_RECV;

	if(out && size)
	{
		const char *b = strstr(resp, "\r\n\r\n");
		snprintf(out, size, "%s", b ? b + 4 : "");
	}
	return gwm_parse_status(resp, got);
}

/* The slot the tracker was installed to: "local/<folder>" or
 * "repo/<folder>". Returns 1 if found. */
static int gwm_autoload_slot(char *out, size_t size)
{
	static const char *kinds[] = { "local", "repo" };

	for(size_t k = 0; k < sizeof(kinds) / sizeof(kinds[0]); k++)
	{
		char dir[256];
		struct dirent *e;

		snprintf(dir, sizeof(dir), "%s/%s", GWM_PLDMGR_PAYLOADS, kinds[k]);
		DIR *d = opendir(dir);
		if(!d) continue;

		while((e = readdir(d)) != NULL)
		{
			char sub[512];
			struct dirent *f;
			int ours = 0;

			if(e->d_name[0] == '.') continue;
			snprintf(sub, sizeof(sub), "%s/%s", dir, e->d_name);
			DIR *sd = opendir(sub);
			if(!sd) continue;
			while(!ours && (f = readdir(sd)) != NULL) ours = gwm_autoload_is_ours(f->d_name);
			closedir(sd);

			if(ours && (size_t)snprintf(out, size, "%s/%s", kinds[k], e->d_name) < size)
			{
				closedir(d);
				return 1;
			}
		}
		closedir(d);
	}
	return 0;
}

/* Where the tracker stands: 1 on the list with autoload on, 0 not, -1 when
 * there is no telling. slot, list and enabled are filled when it is not -1. */
static int gwm_autoload_read(char *slot, char *list, int *enabled)
{
	static char json[GWM_AUTOLOAD_LIST_MAX + 1024];

	if(!gwm_autoload_slot(slot, GWM_AUTOLOAD_SLOT_MAX)) return -1;
	if(gwm_pldmgr_request("/get_config", NULL, json, sizeof(json)) != 200) return -1;
	/* An answer cut by the buffer does not end as JSON does. */
	if(!json[0] || json[strlen(json) - 1] != '}') return -1;
	if(!gwm_autoload_parse(json, enabled, list, GWM_AUTOLOAD_LIST_MAX)) return -1;
	return *enabled && gwm_autoload_has(list, slot);
}

static int gwm_autoload_state(void)
{
	char slot[GWM_AUTOLOAD_SLOT_MAX], list[GWM_AUTOLOAD_LIST_MAX];
	int enabled;

	return gwm_autoload_read(slot, list, &enabled);
}

/* Puts the tracker at the end of the list, turning autoload on, or takes it
 * off the list. Returns the state after, as gwm_autoload_state. */
static int gwm_autoload_set(int on)
{
	static char next[GWM_AUTOLOAD_LIST_MAX + GWM_AUTOLOAD_SLOT_MAX + 16], body[2 * GWM_AUTOLOAD_LIST_MAX];
	char slot[GWM_AUTOLOAD_SLOT_MAX], list[GWM_AUTOLOAD_LIST_MAX];
	int enabled, state = gwm_autoload_read(slot, list, &enabled);

	if(state < 0 || state == !!on) return state;

	if(!on) gwm_autoload_without(list, slot, next, sizeof(next));
	else if(gwm_autoload_has(list, slot)) snprintf(next, sizeof(next), "%s", list);
	else if(!gwm_autoload_with(list, slot, next, sizeof(next))) return state;

	if(!gwm_autoload_body(body, sizeof(body), next, on)) return state;

	int code = gwm_pldmgr_request("/set_config", body, NULL, 0);
	gwm_log("autoload: %s %s -> %d", on ? "added" : "removed", slot, code);
	return gwm_autoload_state();
}

static int gwm_autoload_marked(void)
{
	struct stat st;
	return stat(GWM_AUTOLOAD_FILE, &st) == 0;
}

static void gwm_autoload_mark(void)
{
	FILE *f = fopen(GWM_AUTOLOAD_FILE, "w");
	if(f) fclose(f);
}

/* The first run under Payload Manager with autoload on: joins the list.
 * *state is where the tracker stands after; returns 1 if it has just added
 * itself. */
static int gwm_autoload_first_run(int *state)
{
	char slot[GWM_AUTOLOAD_SLOT_MAX], list[GWM_AUTOLOAD_LIST_MAX];
	int enabled, added = 0;

	*state = gwm_autoload_read(slot, list, &enabled);
	if(*state < 0 || gwm_autoload_marked()) return 0;

	/* Autoload off is the person's choice; ask again at the next start. */
	if(!enabled) return 0;

	if(!*state)
	{
		*state = gwm_autoload_set(1);
		added = *state == 1;
		if(!added) return 0;
	}
	gwm_autoload_mark();
	return added;
}

#endif /* GWM_HOST_TEST */

#endif /* GWM_AUTOLOAD_H */
