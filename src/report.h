/* A report for support: the tracker's log and the files it keeps, sent when
 * the player asks for it on the Help screen (POST /ingest/v1/report). The
 * server answers with a short code the player quotes to support.
 *
 * The config goes without its token. Each file goes as its newest part, cut
 * at the start of a line. The console names itself as in a pairing request,
 * so a console that is not linked can send one too.
 *
 * Building the body is separate from file I/O and covered by a host test.
 */

#ifndef GWM_REPORT_H
#define GWM_REPORT_H

#include <ctype.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>

#include "json.h"

/* The newest of a file, at most this much. */
#define GWM_REPORT_FILE_MAX (128 * 1024)
#define GWM_REPORT_CODE_MAX 12
/* The server stores the report and raises its alert before it answers. The
 * poll loop waits meanwhile, so the whole request has its own limit. */
#define GWM_REPORT_TIMEOUT_SEC 15
#define GWM_REPORT_TOTAL_SEC   45

/* `text` as a JSON string. Stops early rather than overrun, between
 * characters: what is written is always a whole string. */
static char *gwm_report_text(char *dst, const char *end, const char *text, size_t len)
{
	static const char hex[] = "0123456789abcdef";

	if(end - dst < 2) return dst;
	*dst++ = '"';
	for(size_t i = 0; i < len; i++)
	{
		unsigned char c = (unsigned char)text[i];

		/* Room is checked where a character starts; its other bytes follow. */
		if((c & 0xC0) != 0x80 && end - dst <= 12) break;
		if(c == '"' || c == '\\') { *dst++ = '\\'; *dst++ = (char)c; }
		else if(c == '\n')        { *dst++ = '\\'; *dst++ = 'n'; }
		else if(c == '\t')        { *dst++ = '\\'; *dst++ = 't'; }
		else if(c == '\r' || !c)  continue;
		else if(c < 0x20)
		{
			*dst++ = '\\'; *dst++ = 'u'; *dst++ = '0'; *dst++ = '0';
			*dst++ = hex[c >> 4]; *dst++ = hex[c & 15];
		}
		else *dst++ = (char)c;
	}
	*dst++ = '"';
	return dst;
}

/* One entry of "files"; `first` drops to 0 after the first one. An entry
 * with no room for its name and some text is left out whole. */
static char *gwm_report_file(char *dst, const char *end, int *first, const char *name, const char *text, size_t len)
{
	if(!len || end - dst < (ptrdiff_t)strlen(name) + 64) return dst;
	if(!*first) dst = gwm_lit(dst, end, ",");
	*first = 0;
	dst = gwm_lit(dst, end, "{");
	dst = gwm_json_kv(dst, end, "name", name);
	dst = gwm_lit(dst, end, ",\"text\":");
	dst = gwm_report_text(dst, end, text, len);
	return gwm_lit(dst, end, "}");
}

/* Where a file cut at its head starts: after the first line break. */
static size_t gwm_report_line_start(const char *text, size_t len)
{
	const char *nl = memchr(text, '\n', len);

	return nl ? (size_t)(nl - text) + 1 : 0;
}

/* The config without its token: lines of `in` copied to `out`, in place of
 * the token's one "token = set". Returns the length. */
static size_t gwm_report_config(const char *in, size_t len, char *out, size_t size)
{
	size_t n = 0, i = 0;

	while(i < len)
	{
		size_t e = i;
		while(e < len && in[e] != '\n') e++;

		size_t k = i;
		while(k < e && (in[k] == ' ' || in[k] == '\t')) k++;

		int secret = e - k >= 5 && !strncasecmp(in + k, "token", 5) && (k + 5 == e || !isalnum((unsigned char)in[k + 5]));
		const char *line = secret ? "token = set" : in + i;
		size_t ll = secret ? 11 : e - i;

		if(n + ll + 1 >= size) break;
		memcpy(out + n, line, ll);
		n += ll;
		out[n++] = '\n';
		i = e + 1;
	}
	if(size) out[n < size ? n : size - 1] = 0;
	return n;
}

/* The code of a 200 answer; 0 if there is none. */
static int gwm_report_code(const char *body, char *out, size_t size)
{
	char code[GWM_REPORT_CODE_MAX];

	if(!gwm_json_get_str(body, "code", code, sizeof(code)) || !code[0]) return 0;
	for(const char *p = code; *p; p++) if(!isalnum((unsigned char)*p)) return 0;
	snprintf(out, size, "%s", code);
	return 1;
}

#ifndef GWM_HOST_TEST

#include <stdio.h>
#include <stdlib.h>

#include "autoload.h"
#include "config.h"
#include "console.h"
#include "http.h"
#include "journal.h"
#include "log.h"
#include "notif.h"
#include "queue.h"
#include "recent.h"
#include "record.h"
#include "state.h"
#include "tile.h"
#include "trophy2.h"
#include "upload.h"
#include "version.h"

/* The status file is written by main.c. */
#define GWM_REPORT_STATUS GWM_DATA_DIR "/status.txt"

static const struct { const char *name, *path; } gwm_report_files[] = {
	{ "log.txt", GWM_LOG_FILE },
	{ "log.old.txt", GWM_LOG_OLD_FILE },
	{ "status.txt", GWM_REPORT_STATUS },
	{ "state.txt", GWM_STATE_FILE },
	{ "sessions.jsonl", GWM_SESSION_QUEUE },
	{ "trophies.jsonl", GWM_TROPHY_QUEUE },
	{ "pending.jsonl", GWM_PENDING_FILE },
	{ "polled.txt", GWM_POLLED_FILE },
	{ "recent.txt", GWM_RECENT_FILE },
	{ "trophy2.txt", GWM_T2_SEEN_FILE },
	{ "tile.txt", GWM_TILE_MARK },
	{ "autoload.txt", GWM_AUTOLOAD_FILE },
};
#define GWM_REPORT_FILES (sizeof(gwm_report_files) / sizeof(gwm_report_files[0]))

/* The newest part of a file into `buf`; the length, 0 if there is nothing. */
static size_t gwm_report_read(const char *path, char *buf, size_t size, const char **text)
{
	FILE *f = fopen(path, "rb");
	size_t got = 0, from = 0;

	*text = buf;
	if(!f) return 0;
	if(fseek(f, 0, SEEK_END) == 0)
	{
		long all = ftell(f);
		long at = all > (long)size ? all - (long)size : 0;

		if(fseek(f, at, SEEK_SET) == 0) got = fread(buf, 1, size, f);
		if(at > 0) from = gwm_report_line_start(buf, got);
	}
	fclose(f);
	*text = buf + from;
	return got - from;
}

/* Sends the report with `facts`, a JSON object. Returns the HTTP status or
 * GWM_HTTP_ERR_*; on 200 `code` holds what the player quotes. */
static int gwm_report_send(const gwm_config_t *cfg, const char *facts, char *code, size_t code_size)
{
	size_t size = 64 * 1024;
	char reply[512] = "";
	const char *text;

	code[0] = 0;
	for(size_t i = 0; i < GWM_REPORT_FILES; i++)
	{
		long n = gwm_file_size(gwm_report_files[i].path);
		if(n > 0) size += (size_t)(n > GWM_REPORT_FILE_MAX ? GWM_REPORT_FILE_MAX : n) * 2;
	}

	char *body = malloc(size);
	char *file = malloc(GWM_REPORT_FILE_MAX);
	if(!body || !file) { free(body); free(file); return GWM_HTTP_ERR_SOCKET; }

	char *p = body, *end = body + size - 1;
	int first = 1;

	p = gwm_lit(p, end, "{");
	p = gwm_json_kv(p, end, "clientVersion", GWM_VERSION);
	p = gwm_lit(p, end, ",");
	p = gwm_json_kv(p, end, "platform", GWM_PLATFORM);
	if(gwm_console_name()[0])
	{
		p = gwm_lit(p, end, ",");
		p = gwm_json_kv(p, end, "device", gwm_console_name());
	}
	if(gwm_console_id()[0])
	{
		p = gwm_lit(p, end, ",");
		p = gwm_json_kv(p, end, "consoleId", gwm_console_id());
	}
	p = gwm_lit(p, end, ",\"files\":[");
	for(size_t i = 0; i < GWM_REPORT_FILES; i++)
	{
		/* The estimate above leaves room for every file; one that still
		 * does not fit is cut or left out, never the JSON around it. */
		size_t n = gwm_report_read(gwm_report_files[i].path, file, GWM_REPORT_FILE_MAX, &text);
		p = gwm_report_file(p, end - 1024, &first, gwm_report_files[i].name, text, n);
	}
	{
		static char raw[2048], clean[2048];
		size_t n = gwm_report_read(GWM_CONFIG_FILE, raw, sizeof(raw), &text);
		n = gwm_report_config(text, n, clean, sizeof(clean));
		p = gwm_report_file(p, end - 512, &first, "config.cfg", clean, n);
	}
	p = gwm_lit(p, end, "],\"facts\":");
	p = gwm_lit(p, end, facts && facts[0] ? facts : "{}");
	p = gwm_lit(p, end, "}");
	free(file);

	int status = GWM_HTTP_ERR_SEND;
	if(p < end)
		status = gwm_http_request_in(cfg, "/ingest/v1/report", body, (size_t)(p - body), cfg->valid ? cfg->token : NULL,
		                             reply, sizeof(reply), GWM_REPORT_TIMEOUT_SEC, GWM_REPORT_TOTAL_SEC);
	free(body);

	if(status == 200 && !gwm_report_code(reply, code, code_size)) status = GWM_HTTP_ERR_PARSE;
	gwm_log("report -> %d%s%s", status, code[0] ? ", code " : "", code);
	return status;
}

#endif /* GWM_HOST_TEST */

#endif /* GWM_REPORT_H */
