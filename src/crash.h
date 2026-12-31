/* A line in the log when the payload dies of a fault: the signal, the step
 * of the poll loop it was in, and where, as an offset from main (llvm-nm on
 * the release's ELF turns it back into a function). A payload killed outright
 * (SIGKILL) leaves no line, and that says something too.
 *
 * The handler calls nothing but open, write and close, and builds the line
 * by hand: the fault may have struck inside malloc or stdio. Then the fault
 * takes its course, as it did before there was a handler.
 *
 * Building the line is pure and covered by a host test.
 */
#ifndef GOWITHME_CRASH_H
#define GOWITHME_CRASH_H

#include <signal.h>
#include <stddef.h>
#include <stdint.h>

/* What the loop is doing; main.c sets it as it goes. The page shows the name
 * when the loop is stuck there (web.h). */
enum
{
	GOWITHME_STEP_START, GOWITHME_STEP_GAME, GOWITHME_STEP_JOURNAL, GOWITHME_STEP_SESSION, GOWITHME_STEP_COOP,
	GOWITHME_STEP_NOTIF, GOWITHME_STEP_TROPHY2, GOWITHME_STEP_TROPHY1, GOWITHME_STEP_NET, GOWITHME_STEP_STATUS,
	GOWITHME_STEP_WAIT, GOWITHME_STEP_REPORT, GOWITHME_STEP_PAIR, GOWITHME_STEPS
};

static const char *const gowithme_step_names[GOWITHME_STEPS] = {
	"start", "game", "journal", "session", "coop", "notif", "trophy2", "trophy1", "net", "status", "wait", "report", "pair",
};

static volatile sig_atomic_t gowithme_step = GOWITHME_STEP_START;

static char *gowithme_crash_str(char *p, char *end, const char *s)
{
	while(*s && p < end) *p++ = *s++;
	return p;
}

/* At least `width` digits. */
static char *gowithme_crash_dec(char *p, char *end, uint64_t v, int width)
{
	char d[24];
	int n = 0;

	do { d[n++] = (char)('0' + v % 10); v /= 10; } while(v && n < (int)sizeof(d));
	while(n < width && n < (int)sizeof(d)) d[n++] = '0';
	while(n && p < end) *p++ = d[--n];
	return p;
}

static char *gowithme_crash_hex(char *p, char *end, uint64_t v)
{
	static const char hex[] = "0123456789abcdef";
	char d[16];
	int n = 0;

	do { d[n++] = hex[v & 15]; v >>= 4; } while(v);
	p = gowithme_crash_str(p, end, "0x");
	while(n && p < end) *p++ = d[--n];
	return p;
}

/* "2026-12-17T10:00:00Z" from Unix time, without gmtime: days to a civil
 * date as in Howard Hinnant's chrono notes. */
static char *gowithme_crash_time(char *p, char *end, int64_t t)
{
	int64_t days = t / 86400, sec = t % 86400;
	if(sec < 0) { sec += 86400; days--; }
	days += 719468;

	int64_t era = (days >= 0 ? days : days - 146096) / 146097;
	int64_t doe = days - era * 146097;
	int64_t yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
	int64_t doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
	int64_t mp = (5 * doy + 2) / 153;
	int64_t day = doy - (153 * mp + 2) / 5 + 1;
	int64_t month = mp < 10 ? mp + 3 : mp - 9;
	int64_t year = yoe + era * 400 + (month <= 2);

	p = gowithme_crash_dec(p, end, (uint64_t)year, 4);
	p = gowithme_crash_str(p, end, "-");
	p = gowithme_crash_dec(p, end, (uint64_t)month, 2);
	p = gowithme_crash_str(p, end, "-");
	p = gowithme_crash_dec(p, end, (uint64_t)day, 2);
	p = gowithme_crash_str(p, end, "T");
	p = gowithme_crash_dec(p, end, (uint64_t)(sec / 3600), 2);
	p = gowithme_crash_str(p, end, ":");
	p = gowithme_crash_dec(p, end, (uint64_t)(sec / 60 % 60), 2);
	p = gowithme_crash_str(p, end, ":");
	p = gowithme_crash_dec(p, end, (uint64_t)(sec % 60), 2);
	return gowithme_crash_str(p, end, "Z");
}

static const char *gowithme_crash_signal_name(int sig)
{
	switch(sig)
	{
	case SIGSEGV: return "SIGSEGV";
	case SIGBUS:  return "SIGBUS";
	case SIGILL:  return "SIGILL";
	case SIGFPE:  return "SIGFPE";
	case SIGABRT: return "SIGABRT";
	case SIGSYS:  return "SIGSYS";
	case SIGTERM: return "SIGTERM";
	default:      return "?";
	}
}

/* The log line, ending in a line break; its length. `from_main` is the
 * faulting instruction's address minus main's, `addr` the address the fault
 * was about. */
static size_t gowithme_crash_line(char *out, size_t size, int64_t now, int sig, int step, int64_t from_main, uint64_t addr)
{
	char *p = out, *end = out + size - 1;

	if(!size) return 0;
	p = gowithme_crash_time(p, end, now);
	p = gowithme_crash_str(p, end, " signal ");
	p = gowithme_crash_dec(p, end, (uint64_t)(sig < 0 ? 0 : sig), 1);
	p = gowithme_crash_str(p, end, " (");
	p = gowithme_crash_str(p, end, gowithme_crash_signal_name(sig));
	p = gowithme_crash_str(p, end, ") in ");
	p = gowithme_crash_str(p, end, step >= 0 && step < GOWITHME_STEPS ? gowithme_step_names[step] : "?");
	p = gowithme_crash_str(p, end, from_main < 0 ? ", at main-" : ", at main+");
	p = gowithme_crash_hex(p, end, from_main < 0 ? 0 - (uint64_t)from_main : (uint64_t)from_main);
	p = gowithme_crash_str(p, end, ", address ");
	p = gowithme_crash_hex(p, end, addr);
	*p++ = '\n';
	return (size_t)(p - out);
}

#ifndef GOWITHME_HOST_TEST
#include <fcntl.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/ucontext.h>
#include "log.h"

int main(void);

static void gowithme_crash_handler(int sig, siginfo_t *info, void *ctx)
{
	char line[192];
	uint64_t pc = ctx ? (uint64_t)((ucontext_t *)ctx)->uc_mcontext.mc_rip : 0;
	size_t n = gowithme_crash_line(line, sizeof(line), (int64_t)time(NULL), sig, gowithme_step,
	                          (int64_t)(pc - (uint64_t)(uintptr_t)&main),
	                          info ? (uint64_t)(uintptr_t)info->si_addr : 0);
	int fd = open(GOWITHME_LOG_FILE, O_WRONLY | O_APPEND | O_CREAT, 0666);

	if(fd >= 0)
	{
		if(write(fd, line, n) < 0) {}
		close(fd);
	}
	/* The handler is gone now (SA_RESETHAND): a fault strikes again on
	 * return and ends the process as it would have; a request to stop is
	 * not repeated, so it is done here. */
	if(sig == SIGTERM) _exit(1);
}

static void gowithme_crash_install(void)
{
	static const int sigs[] = { SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGABRT, SIGSYS, SIGTERM };
	struct sigaction sa;

	memset(&sa, 0, sizeof(sa));
	sa.sa_sigaction = gowithme_crash_handler;
	sa.sa_flags = SA_SIGINFO | SA_RESETHAND;
	for(size_t i = 0; i < sizeof(sigs) / sizeof(sigs[0]); i++) sigaction(sigs[i], &sa, NULL);
}
#endif /* GOWITHME_HOST_TEST */

#endif /* GOWITHME_CRASH_H */
