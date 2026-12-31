/* gowithme.club playtime tracker for a jailbroken PS5.
 *
 * A single-threaded loop every 10 seconds:
 *   - what is running -> session state machine -> closed sessions wait for
 *     the journal, the open one is kept on disk (open.h);
 *   - new sessions from the telemetry journal -> queue (journal.h); poll
 *     sessions only when the journal never showed them;
 *   - new trophy notifications -> trophy queue;
 *   - changed PS5 trophy files -> full set state into the same queue
 *     (trophy2.h);
 *   - changed PS4 trophy images, while no game is loaded -> the same
 *     (trophy1.h);
 *   - once a minute (and on every change) a heartbeat, then the queues.
 */

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <unistd.h>

#include "clock.h"
#include "config.h"
#include "crash.h"
#include "game.h"
#include "http.h"
#include "instance.h"
#include "journal.h"
#include "log.h"
#include "notif.h"
#include "open.h"
#include "pair.h"
#include "autoload.h"
#include "playtime.h"
#include "queue.h"
#include "recent.h"
#include "report.h"
#include "session.h"
#include "state.h"
#include "tile.h"
#include "trophy1.h"
#include "trophy2.h"
#include "upload.h"
#include "user.h"
#include "version.h"
#include "web.h"

#define GOWITHME_STATUS_FILE GOWITHME_DATA_DIR "/status.txt"

#define GOWITHME_POLL_SEC         10
#define GOWITHME_HEARTBEAT_SEC    60
/* With a backlog on its way: session batches in one pass, and how soon the
 * next pass follows. */
#define GOWITHME_BACKLOG_BATCHES  25
#define GOWITHME_BACKLOG_SEC      5
/* The config is reread when the file changes, at most this often. */
#define GOWITHME_CONFIG_CHECK_SEC 30

static gowithme_config_t  gowithme_cfg;
static gowithme_session_t gowithme_sess;
/* The other players of the game in gowithme_sess, each from when they came in. */
#define GOWITHME_COOP_MAX (GOWITHME_PLAYERS_MAX - 1)
static gowithme_session_t gowithme_coop[GOWITHME_COOP_MAX];
static gowithme_state_t   gowithme_state;

static int  gowithme_last_code = 0;
static int  gowithme_connected_once = 0;
/* The start notification waits for the first exchange with the server, so
 * one notification replaces "started" followed by "connected". */
static int  gowithme_announced = 0;
static time_t gowithme_cfg_mtime = 0;
static gowithme_pair_t gowithme_pair;
/* Raw time of the server's last 200, for the console page. */
static int64_t gowithme_last_ok = 0;
/* The welcome screen was read, or the console was linked once: the page no
 * longer opens on it (web.h). */
static int gowithme_welcome_seen = 0;

/* The profile signed in on the console, which the heartbeat names (record.h),
 * and the one the last answer was about (gowithme_profile, upload.h). */
static char gowithme_foreground[GOWITHME_ACCOUNT_LEN] = "";
static char gowithme_profile_for[GOWITHME_ACCOUNT_LEN] = "";
/* Profiles told once this run that they are nobody's on the site yet. */
#define GOWITHME_REMINDED_MAX 8
static char gowithme_reminded[GOWITHME_REMINDED_MAX][GOWITHME_ACCOUNT_LEN];
static int  gowithme_reminded_n = 0;

/* Where the tracker stands in Payload Manager's autoload (autoload.h), and
 * whether it has just put itself there and not said so yet. */
static int gowithme_autoload = -1;
static int gowithme_autoload_news = 0;

static void gowithme_welcome_mark(void)
{
	FILE *f = fopen(GOWITHME_WELCOME_FILE, "w");
	if(f) fclose(f);
	gowithme_welcome_seen = 1;
}

/* On the PS5 the main thread's name is also the process name (ki_comm),
 * which sets us apart from all the other payload.elf. The .elf suffix is
 * required: Payload Manager treats only processes named *.elf as payloads
 * and hides the rest as system ones. MAXCOMLEN is 19 characters. */
static void gowithme_name_self(void)
{
#ifdef SYS_thr_set_name
	syscall(SYS_thr_set_name, -1, GOWITHME_PRODUCT ".elf");
#endif
}

static void gowithme_config_refresh(int announce)
{
	struct stat st;
	time_t mtime = (stat(GOWITHME_CONFIG_FILE, &st) == 0) ? st.st_mtime : 0;

	if(!announce && mtime == gowithme_cfg_mtime) return;
	gowithme_cfg_mtime = mtime;

	gowithme_config_load(&gowithme_cfg, GOWITHME_CONFIG_FILE);
	gowithme_popups = gowithme_cfg.popups;
	if(gowithme_cfg.valid && !gowithme_welcome_seen) gowithme_welcome_mark();
	if(gowithme_cfg.valid) gowithme_recent_owner(gowithme_cfg.token);

	gowithme_log("config: %s, host=%s:%u, account=%s", gowithme_cfg.valid ? "token set" : "no token, pairing by code",
	        gowithme_cfg.host, (unsigned)gowithme_cfg.port, gowithme_cfg.account[0] ? gowithme_cfg.account : "(profile)");
}

/* Every trophy set goes out again on the next scan: the trophy files say
 * which sets this console sent, not which the server kept. A new link may be
 * to another server or a profile that never got them. */
static void gowithme_trophies_resend(const char *why)
{
	gowithme_log("trophies: sending every set again (%s)", why);
	gowithme_trophy1_forget();
	gowithme_trophy2_forget();
}

/* No token: one pairing step (pair.h). The profile reported to the site is
 * whoever is at the console now. */
static void gowithme_pair_step(void)
{
	static char profile[GOWITHME_ACCOUNT_LEN] = "";

	if(!profile[0]) gowithme_user_account(gowithme_cfg.account, gowithme_user_foreground(), profile, sizeof(profile));

	if(gowithme_pair_tick(&gowithme_pair, &gowithme_cfg, profile, gowithme_tile_shown))
	{
		gowithme_config_refresh(1);
		gowithme_connected_once = 1;
		gowithme_trophies_resend("console linked");
		if(profile[0]) gowithme_toast(GOWITHME_TR(CONSOLE_LINKED_TO), profile);
		else gowithme_toast("%s", GOWITHME_TR(CONSOLE_LINKED));
		return;
	}

	/* Without a key, the code notification announces the start. No code
	 * means the server is unreachable, which is worth saying right away. */
	if(gowithme_announced) return;
	if(gowithme_pair.active) gowithme_announced = 1;
	else if(gowithme_pair.next_start > gowithme_now_raw())
	{
		gowithme_announced = 1;
		gowithme_alert("%s", GOWITHME_TR(NO_CODE));
	}
}

/* The page's loading bar, in percent, or -1 with nothing to load: the
 * journal read for the first time is its first tenth, the rest is a backlog
 * of sessions going up, measured against the longest the queue has been. */
#define GOWITHME_BACKLOG_BYTES (8 * 1024)
static int64_t gowithme_backlog_peak = 0;

static int gowithme_history_progress(void)
{
	int reading = gowithme_journal_progress(&gowithme_state);
	int64_t queued = gowithme_file_size(GOWITHME_SESSION_QUEUE);

	if(queued <= 0) gowithme_backlog_peak = 0;
	else if(queued > gowithme_backlog_peak) gowithme_backlog_peak = queued;

	if(reading >= 0) return reading / 10;
	if(!gowithme_cfg.valid || gowithme_backlog_peak < GOWITHME_BACKLOG_BYTES) return -1;
	return 10 + (int)((gowithme_backlog_peak - queued) * 89 / gowithme_backlog_peak);
}

/* What the console page shows (web.h). */
static void gowithme_web_refresh(void)
{
	gowithme_web_view_t v;
	int64_t now = gowithme_now_raw();

	memset(&v, 0, sizeof(v));
	const char *state;

	if(gowithme_cfg.valid)                  state = gowithme_profile.unclaimed ? "claim" : "linked";
	else if(gowithme_pair.done)             state = "stopped";
	else if(gowithme_pair.active)           state = "code";
	else if(gowithme_pair.next_start > now) state = "offline";
	else                               state = "connecting";

	snprintf(v.state, sizeof(v.state), "%s", state);
	if(!strcmp(state, "offline")) gowithme_http_error(v.error, sizeof(v.error), gowithme_pair.failed);
	v.code_left = -1;
	if(!gowithme_cfg.valid && gowithme_pair.active)
	{
		snprintf(v.code, sizeof(v.code), "%s", gowithme_pair.code);
		v.code_left = gowithme_pair.code_end > now ? gowithme_pair.code_end - now : 0;
	}
	if(gowithme_cfg.valid && gowithme_profile.unclaimed)
	{
		snprintf(v.code, sizeof(v.code), "%s", gowithme_profile.code);
		snprintf(v.profile, sizeof(v.profile), "%s", gowithme_profile_for);
	}
	v.sync_ago = gowithme_last_ok ? now - gowithme_last_ok : -1;
	if(v.sync_ago < -1) v.sync_ago = 0;
	v.queued = gowithme_file_size(GOWITHME_SESSION_QUEUE) + gowithme_file_size(GOWITHME_TROPHY_QUEUE);
	if(v.queued < 0) v.queued = 0;
	/* A profile shows only while the console is linked: after an unlink the
	 * address names someone the console no longer reports to. */
	if(gowithme_cfg.valid) snprintf(v.profile_url, sizeof(v.profile_url), "%s", gowithme_profile.url);
	v.rec_seconds = v.rec_games = v.rec_trophies = -1;
	if(gowithme_cfg.valid)
	{
		v.rec_seconds = gowithme_recorded.seconds;
		v.rec_games = gowithme_recorded.games;
		v.rec_trophies = gowithme_recorded.trophies;
		_Static_assert(GOWITHME_RECENT_MAX <= GOWITHME_WEB_RECENT_MAX, "the page's view holds every listed session");
		for(int i = 0; i < gowithme_recent.count; i++)
		{
			int64_t ago = gowithme_now() - gowithme_recent.rows[i].ended;

			snprintf(v.recent[i].name, sizeof(v.recent[i].name), "%s", gowithme_recent.rows[i].title);
			v.recent[i].seconds = gowithme_recent.rows[i].seconds;
			v.recent[i].ago = ago > 0 ? ago : 0;
		}
		v.recent_count = gowithme_recent.count;
	}
	v.history = gowithme_history_progress();
	v.welcome = !gowithme_cfg.valid && !gowithme_welcome_seen;
	if(gowithme_version_newer(gowithme_latest, GOWITHME_VERSION)) snprintf(v.latest, sizeof(v.latest), "%s", gowithme_latest);
	v.popups = gowithme_cfg.popups;
	v.autoload_known = gowithme_autoload >= 0;
	v.autoload = gowithme_autoload == 1;
	gowithme_web_publish(&v);
}

/* The page's switch for routine notifications, kept in the config. If the
 * file cannot be written, the choice holds until the payload stops. */
static void gowithme_popups_set(int on)
{
	gowithme_log("page: routine notifications %s", on ? "on" : "off");
	if(on != gowithme_cfg.popups)
	{
		if(gowithme_config_save(GOWITHME_CONFIG_FILE, "popups", on ? "true" : "false") == 0) gowithme_config_refresh(1);
		else
		{
			gowithme_log("config: could not write popups");
			gowithme_cfg.popups = gowithme_popups = on;
		}
	}
	gowithme_web_refresh();
}

/* The page's switch for starting with the console. The choice is the
 * person's from here on: the tracker no longer adds itself. */
static void gowithme_autoload_switch(int on)
{
	gowithme_log("page: autoload %s", on ? "on" : "off");
	gowithme_autoload = gowithme_autoload_set(on);
	if(gowithme_autoload >= 0) gowithme_autoload_mark();
	gowithme_autoload_news = 0;
	gowithme_web_refresh();
}

static void gowithme_write_status(void)
{
	char iso[GOWITHME_ISO_LEN], started[GOWITHME_ISO_LEN];
	FILE *f = fopen(GOWITHME_STATUS_FILE ".tmp", "w");

	if(!f) return;

	gowithme_iso_from_unix(iso, gowithme_now_raw());
	gowithme_iso_from_unix(started, gowithme_sess.start);

	fprintf(f, "version = %s\n", GOWITHME_VERSION);
	fprintf(f, "updated = %s\n", iso);
	fprintf(f, "token = %s\n", gowithme_cfg.valid ? "yes" : "no");
	fprintf(f, "playing = %s\n", gowithme_sess.active ? gowithme_sess.title_id : "");
	fprintf(f, "title = %s\n", gowithme_sess.active ? gowithme_sess.title : "");
	fprintf(f, "account = %s", gowithme_sess.active ? gowithme_sess.account : "");
	for(int i = 0; i < GOWITHME_COOP_MAX; i++) if(gowithme_coop[i].active) fprintf(f, ", %s", gowithme_coop[i].account);
	fprintf(f, "\n");
	fprintf(f, "signed_in = %s%s\n", gowithme_foreground, gowithme_profile.unclaimed ? " (not linked)" : "");
	fprintf(f, "started = %s\n", gowithme_sess.active ? started : "");
	fprintf(f, "last_http = %d\n", gowithme_last_code);
	fprintf(f, "clock_offset = %lld\n", (long long)gowithme_clock_offset);
	fprintf(f, "clock_synced = %d\n", gowithme_clock_synced);
	fprintf(f, "queue_sessions = %ld\n", gowithme_file_size(GOWITHME_SESSION_QUEUE));
	fprintf(f, "queue_trophies = %ld\n", gowithme_file_size(GOWITHME_TROPHY_QUEUE));
	fprintf(f, "notif_last_id = %lld\n", (long long)gowithme_state.notif_last_id);
	fprintf(f, "journal_last_row = %lld\n", (long long)gowithme_state.journal_last_row);
	fprintf(f, "journal_last_time = %s\n", gowithme_state.journal_last_time);
	fprintf(f, "journal_max_row = %lld\n", (long long)gowithme_journal_max_row);
	fprintf(f, "journal_rewinds = %d\n", gowithme_journal_rewinds);
	fprintf(f, "journal_offset = %lld\n", gowithme_journal_offset_known ? (long long)gowithme_journal_offset : 0LL);
	fprintf(f, "queue_pending = %ld\n", gowithme_file_size(GOWITHME_PENDING_FILE));
	fprintf(f, "trophy2_sets = %d\n", gowithme_t2_seen_n < 0 ? 0 : gowithme_t2_seen_n);
	fprintf(f, "trophy1_sets = %d\n", gowithme_t1_seen_n < 0 ? 0 : gowithme_t1_seen_n);
	fclose(f);

	rename(GOWITHME_STATUS_FILE ".tmp", GOWITHME_STATUS_FILE);
	gowithme_web_refresh();
}

#define GOWITHME_SYSTEM_PARAM_LANG 1

int sceSystemServiceParamGetInt(int id, int *value);

/* The language of the notifications (lang.h); the last one stays when the
 * system does not answer. */
static void gowithme_lang_detect(void)
{
	static int last = -1;
	int code = -1;

	if(sceSystemServiceParamGetInt(GOWITHME_SYSTEM_PARAM_LANG, &code) != 0) return;
	gowithme_lang = gowithme_lang_of(code);
	if(code != last) gowithme_log("language: %d (%s)", code, gowithme_lang_tags[gowithme_lang]);
	last = code;
}

/* The profile signed in on the console: the one config.cfg names for every
 * user, or the service's answer. Nothing when the service does not answer:
 * the page must not name the wrong person. */
static void gowithme_foreground_detect(void)
{
	char name[GOWITHME_ACCOUNT_LEN] = "";

	if(gowithme_cfg.account[0]) snprintf(name, sizeof(name), "%s", gowithme_cfg.account);
	else
	{
		int uid = gowithme_user_signed_in();
		if(uid != GOWITHME_USER_NONE) gowithme_user_account(NULL, uid, name, sizeof(name));
	}
	if(strcmp(name, gowithme_foreground)) gowithme_log("signed in: %s", name[0] ? name : "(unknown)");
	snprintf(gowithme_foreground, sizeof(gowithme_foreground), "%s", name);
}

static int gowithme_reminded_once(const char *profile)
{
	for(int i = 0; i < gowithme_reminded_n; i++)
		if(!strcmp(gowithme_reminded[i], profile)) return 0;
	if(gowithme_reminded_n < GOWITHME_REMINDED_MAX)
		snprintf(gowithme_reminded[gowithme_reminded_n++], GOWITHME_ACCOUNT_LEN, "%s", profile);
	return 1;
}

/* What the answer changed for the profile signed in: claimed on the site
 * just now (by the code on the page, or by the owner), or found to be
 * nobody's, which its person hears once a run unless the page is in front
 * of them already. */
static void gowithme_profile_news(const gowithme_profile_t *before, int same_profile)
{
	if(same_profile && before->unclaimed && !gowithme_profile.unclaimed && gowithme_profile_for[0])
		gowithme_toast(GOWITHME_TR(PROFILE_LINKED), gowithme_profile_for);
	if(gowithme_profile.unclaimed && gowithme_profile_for[0] && gowithme_reminded_once(gowithme_profile_for) && !gowithme_web_open())
		gowithme_alert("%s", GOWITHME_TR(LINK_PROFILE));
}

/* A newer release, said once per version: the one said last is kept in
 * GOWITHME_UPDATE_FILE across runs. The tile's footer keeps showing it. */
#define GOWITHME_UPDATE_FILE GOWITHME_DATA_DIR "/update.txt"

static void gowithme_update_news(void)
{
	char said[16] = "";
	FILE *f;

	if(!gowithme_version_newer(gowithme_latest, GOWITHME_VERSION)) return;
	if((f = fopen(GOWITHME_UPDATE_FILE, "r")))
	{
		if(!fgets(said, sizeof(said), f)) said[0] = 0;
		said[strcspn(said, "\n")] = 0;
		fclose(f);
	}
	if(!strcmp(said, gowithme_latest)) return;

	gowithme_log("update: %s is out, this is %s", gowithme_latest, GOWITHME_VERSION);
	gowithme_toast(GOWITHME_TR(VERSION_OUT), gowithme_latest);
	if((f = fopen(GOWITHME_UPDATE_FILE, "w")))
	{
		fprintf(f, "%s\n", gowithme_latest);
		fclose(f);
	}
}

/* One network pass: a heartbeat and, if the server answered, the queues. */
/* A game is in memory, played or not (gowithme_poll), and whether this run has
 * sent the play-time counters. */
static int gowithme_game_loaded = 0;
static int gowithme_playtimes_done = 0;

/* Set by a pass that left more to send, or sent sessions the server has
 * yet to count. */
static int gowithme_pass_again = 0;

static void gowithme_net_pass(void)
{
	int was_synced = gowithme_clock_synced;
	gowithme_lang_detect();
	gowithme_foreground_detect();

	gowithme_profile_t before = gowithme_profile;
	int same_profile = !strcmp(gowithme_profile_for, gowithme_foreground);
	int code = gowithme_send_heartbeat(&gowithme_cfg, &gowithme_sess, gowithme_coop, GOWITHME_COOP_MAX, gowithme_foreground, gowithme_web_open());

	/* The first response brought the clock offset, but this heartbeat went
	 * out without it, with startedAt off by the clock error. If the error is
	 * noticeable, resend right away. */
	if(code == 200 && !was_synced && gowithme_clock_synced &&
	   (gowithme_clock_offset > 30 || gowithme_clock_offset < -30))
		code = gowithme_send_heartbeat(&gowithme_cfg, &gowithme_sess, gowithme_coop, GOWITHME_COOP_MAX, gowithme_foreground, gowithme_web_open());
	if(code == 200) snprintf(gowithme_profile_for, sizeof(gowithme_profile_for), "%s", gowithme_foreground);

	if(code != gowithme_last_code) gowithme_log("heartbeat -> %d (clock offset %lld s)", code, (long long)gowithme_clock_offset);
	gowithme_last_code = code;

	/* The server does not know the key: the connection was removed on the
	 * site or the console was linked again. The key is erased; the queues are
	 * left alone. No code follows: removing the console on the site is how
	 * people unlink it, and a code repeating until the next reboot would only
	 * be noise. Loading the payload again pairs it anew. */
	if(code == 401)
	{
		gowithme_log("server rejected the key, pairing on the next start");
		gowithme_config_save(GOWITHME_CONFIG_FILE, "token", "");
		gowithme_config_refresh(1);
		gowithme_connected_once = 0;
		gowithme_announced = 1;
		gowithme_pair.done = 1;
		gowithme_recent_forget();
		gowithme_alert("%s", GOWITHME_TR(CONSOLE_UNLINKED));
		return;
	}

	if(!gowithme_announced)
	{
		gowithme_announced = 1;
		gowithme_connected_once = (code == 200);
		gowithme_toast("%s", code == 200 ? GOWITHME_TR(STARTED) : GOWITHME_TR(STARTED_OFFLINE));
	}

	if(code != 200) return;
	gowithme_last_ok = gowithme_now_raw();

	/* The server keeps asking until a set arrives, which may be several
	 * heartbeats later: one resend per ten minutes. */
	static int64_t resent_at = 0;
	if(gowithme_resync_asked && (resent_at == 0 || gowithme_last_ok - resent_at > 600 || gowithme_last_ok < resent_at))
	{
		resent_at = gowithme_last_ok;
		gowithme_trophies_resend("the server asked");
	}

	if(!gowithme_connected_once)
	{
		gowithme_connected_once = 1;
		gowithme_toast("%s", GOWITHME_TR(CONNECTED));
	}

	/* After "started" or "connected", which say the tracker is there at all. */
	gowithme_profile_news(&before, same_profile);
	gowithme_update_news();
	if(gowithme_autoload_news)
	{
		/* Shown whatever the notifications switch says: it tells of a
		 * change to how the console starts, once. */
		gowithme_autoload_news = 0;
		gowithme_alert("%s", GOWITHME_TR(AUTOLOAD_ADDED));
	}

	/* Queues go out only once the clock offset is known: otherwise
	 * timestamps would leave raw, and a resend with different ones is a
	 * duplicate. */
	if(!gowithme_clock_synced) return;

	/* A backlog (a first run, or weeks without the tracker) goes out batch
	 * after batch, and the next pass comes soon: it brings what the server
	 * now counts, and takes the trophies still waiting. */
	int batches = 0, sent;
	while((sent = gowithme_upload_sessions(&gowithme_cfg)) == 200 && gowithme_file_size(GOWITHME_SESSION_QUEUE) > 0 &&
	      ++batches < GOWITHME_BACKLOG_BATCHES)
		gowithme_web_refresh();   /* the page's bar moves with every batch */
	gowithme_upload_trophies(&gowithme_cfg);
	gowithme_pass_again = sent == 200 || gowithme_file_size(GOWITHME_TROPHY_QUEUE) > 0;

	/* The console's own counters, once per run, when the journal is read to
	 * its end, every session it gave has gone out and no game is loaded
	 * (playtime.h). */
	if(!gowithme_playtimes_done && !gowithme_game_loaded && !gowithme_sess.active && gowithme_journal_seen.next_check &&
	   !gowithme_journal_seen.forced && !gowithme_journal_seen.fails && gowithme_file_size(GOWITHME_SESSION_QUEUE) <= 0 &&
	   gowithme_file_size(GOWITHME_PENDING_FILE) <= 0)
		gowithme_playtimes_done = gowithme_playtime_send(&gowithme_cfg);
}

/* Everyone else signed in while a game is played: co-op players, each with
 * a session of their own. The journal names only who started the game, and
 * switching users signs the last one out, so another profile signed in is
 * another player (user.h). One profile for all (config.cfg) has no others. */
static void gowithme_coop_update(int64_t now, const char *title_id, const char *title, int *heartbeat_due)
{
	char names[GOWITHME_COOP_MAX][GOWITHME_ACCOUNT_LEN], line[GOWITHME_RECORD_MAX];
	int n = 0, changed;

	if(title_id[0] && gowithme_sess.active && !gowithme_cfg.account[0])
	{
		int ids[GOWITHME_PLAYERS_MAX], k = gowithme_user_signed_in_all(ids);
		for(int i = 0; i < k && n < GOWITHME_COOP_MAX; i++)
		{
			char name[GOWITHME_ACCOUNT_LEN];
			gowithme_user_account(NULL, ids[i], name, sizeof(name));
			if(strcmp(name, gowithme_sess.account)) snprintf(names[n++], GOWITHME_ACCOUNT_LEN, "%s", name);
		}
	}

	/* Who left, or a game that changed under them. */
	for(int i = 0; i < GOWITHME_COOP_MAX; i++)
	{
		gowithme_session_t *c = &gowithme_coop[i];
		char account[GOWITHME_ACCOUNT_LEN];
		int stays = 0;

		if(!c->active) continue;
		for(int j = 0; j < n; j++) if(!strcmp(names[j], c->account)) stays = 1;
		snprintf(account, sizeof(account), "%s", c->account);
		size_t len = gowithme_session_update(c, now, stays ? title_id : "", title, account, line, sizeof(line), &changed);
		if(len) gowithme_pending_add(line, len);
		if(changed)
		{
			if(!c->active) gowithme_log("co-op: %s left", account);
			*heartbeat_due = 1;
		}
	}

	/* Who came in. */
	for(int j = 0; j < n; j++)
	{
		int have = 0, slot = -1;
		for(int i = 0; i < GOWITHME_COOP_MAX; i++)
		{
			if(gowithme_coop[i].active && !strcmp(gowithme_coop[i].account, names[j])) have = 1;
			else if(!gowithme_coop[i].active && slot < 0) slot = i;
		}
		if(have || slot < 0) continue;
		gowithme_session_update(&gowithme_coop[slot], now, title_id, title, names[j], line, sizeof(line), &changed);
		gowithme_log("co-op: %s plays %s too", names[j], title_id);
		*heartbeat_due = 1;
	}
}

static void gowithme_poll(int *heartbeat_due)
{
	char title_id[GOWITHME_TITLE_ID_LEN], title[GOWITHME_TITLE_LEN] = "", account[GOWITHME_ACCOUNT_LEN] = "";
	char line[GOWITHME_RECORD_MAX];
	int changed = 0;
	int64_t now = gowithme_now_raw();
	static char left[GOWITHME_TITLE_ID_LEN] = "";

	gowithme_step = GOWITHME_STEP_GAME;
	int running = gowithme_game_detect(title_id);
	gowithme_game_loaded = running;

	/* The journal first: it says whether the loaded game is played, and
	 * who started it (journal.h). */
	gowithme_step = GOWITHME_STEP_JOURNAL;
	if(gowithme_journal_poll(&gowithme_state, gowithme_cfg.account, now, running ? title_id : NULL) > 0) *heartbeat_due = 1;

	gowithme_step = GOWITHME_STEP_SESSION;
	int users[GOWITHME_PLAYERS_MAX], n_users = 0;
	int played = running ? gowithme_journal_playing(title_id, users, &n_users) : -1;
	int playing = running && played != 0;

	/* Left for the home screen, another game or another user: still loaded,
	 * nobody playing it. */
	if(running && !playing && strcmp(left, title_id))
		gowithme_log("%s loaded, not played: the journal ended its session", title_id);
	snprintf(left, sizeof(left), "%s", running && !playing ? title_id : "");

	/* Title and owner are looked up only when a session starts: that is an
	 * app.db read and a user service call, not something for every poll. The
	 * owner is who started the game by the journal, else the profile open. */
	if(playing && !(gowithme_sess.active && !strcmp(gowithme_sess.title_id, title_id)))
	{
		if(!gowithme_game_title(title_id, title, sizeof(title)))
			gowithme_log("no title for %s", title_id);
		gowithme_user_account(gowithme_cfg.account, played == 1 && n_users ? users[0] : gowithme_user_foreground(),
		                 account, sizeof(account));
	}
	else if(playing)
	{
		snprintf(title, sizeof(title), "%s", gowithme_sess.title);
		snprintf(account, sizeof(account), "%s", gowithme_sess.account);
	}

	size_t len = gowithme_session_update(&gowithme_sess, now, playing ? title_id : "", title, account,
	                                line, sizeof(line), &changed);
	if(len) gowithme_pending_add(line, len);

	if(changed)
	{
		gowithme_log(gowithme_sess.active ? "playing %s \"%s\" (%s)" : "no game%s%s%s",
		        gowithme_sess.active ? gowithme_sess.title_id : "",
		        gowithme_sess.active ? gowithme_sess.title : "",
		        gowithme_sess.active ? gowithme_sess.account : "");
		*heartbeat_due = 1;
	}

	gowithme_step = GOWITHME_STEP_COOP;
	gowithme_coop_update(now, gowithme_sess.active ? gowithme_sess.title_id : "", gowithme_sess.title, heartbeat_due);
	gowithme_open_save(&gowithme_sess, gowithme_coop, GOWITHME_COOP_MAX, now);

	gowithme_step = GOWITHME_STEP_NOTIF;
	if(gowithme_notif_poll(&gowithme_state, gowithme_cfg.account) > 0) *heartbeat_due = 1;
	gowithme_step = GOWITHME_STEP_TROPHY2;
	if(gowithme_trophy2_poll(gowithme_cfg.account, now) > 0) *heartbeat_due = 1;
	gowithme_step = GOWITHME_STEP_TROPHY1;
	if(gowithme_trophy1_poll(gowithme_cfg.account, now, running) > 0) *heartbeat_due = 1;
}

int main(void)
{
	signal(SIGPIPE, SIG_IGN);
	gowithme_crash_install();
	setvbuf(stdout, NULL, _IONBF, 0);

	mkdir(GOWITHME_DATA_DIR, 0777);
	gowithme_name_self();

	gowithme_log(GOWITHME_PRODUCT_VERSION ", pid %d", (int)getpid());

	if(!gowithme_instance_acquire())
	{
		gowithme_log("old copy did not exit in %d s, quitting", GOWITHME_TAKEOVER_WAIT_S);
		return 1;
	}

	gowithme_recent_load();
	gowithme_config_refresh(1);
	gowithme_state_load(&gowithme_state);
	gowithme_open_restore();
	gowithme_session_init(&gowithme_sess);
	for(int i = 0; i < GOWITHME_COOP_MAX; i++) gowithme_session_init(&gowithme_coop[i]);

	gowithme_lang_detect();
	struct stat welcome;
	if(stat(GOWITHME_WELCOME_FILE, &welcome) == 0) gowithme_welcome_seen = 1;

	gowithme_autoload_news = gowithme_autoload_first_run(&gowithme_autoload);
	if(gowithme_autoload >= 0) gowithme_log("autoload: %s", gowithme_autoload ? "on" : "off");

	gowithme_icon_write();
	/* The page's first answer already knows whether to welcome. */
	gowithme_web_refresh();
	gowithme_web_start();
	gowithme_tile_start(GOWITHME_WEB_PORT);

	int64_t next_heartbeat = 0, next_config = 0;
	int heartbeat_due = 1;

	for(;;)
	{
		gowithme_poll(&heartbeat_due);

		gowithme_step = GOWITHME_STEP_NET;
		int64_t now = gowithme_now_raw();

		if(now >= next_config)
		{
			gowithme_config_refresh(0);
			next_config = now + GOWITHME_CONFIG_CHECK_SEC;
		}

		/* A code on the page: every pass, so a claim on the phone shows
		 * within seconds. */
		if(gowithme_cfg.valid && gowithme_profile.unclaimed && gowithme_web_open()) heartbeat_due = 1;

		if(gowithme_cfg.valid && (heartbeat_due || now >= next_heartbeat || now < next_heartbeat - GOWITHME_HEARTBEAT_SEC))
		{
			gowithme_pass_again = 0;
			gowithme_net_pass();
			heartbeat_due = 0;
			next_heartbeat = gowithme_now_raw() + (gowithme_pass_again ? GOWITHME_BACKLOG_SEC : GOWITHME_HEARTBEAT_SEC);
		}

		gowithme_step = GOWITHME_STEP_STATUS;
		gowithme_write_status();

		gowithme_step = GOWITHME_STEP_WAIT;
		for(int i = 0; i < GOWITHME_POLL_SEC; i++)
		{
			/* "Show a code" on the console page: a new pairing window after
			 * the last one ran out or the console was unlinked. */
			if(gowithme_web_pair_wanted() && !gowithme_cfg.valid && gowithme_pair.done)
			{
				gowithme_log("pairing: new code asked for on the console page");
				memset(&gowithme_pair, 0, sizeof(gowithme_pair));
			}

			/* The page was just opened: ask the server now who is signed
			 * in, rather than show the last answer for up to a minute. */
			if(gowithme_web_opened())
			{
				/* The list may have been changed in Payload Manager. */
				gowithme_autoload = gowithme_autoload_state();
				gowithme_web_refresh();
				if(gowithme_cfg.valid)
				{
					heartbeat_due = 1;
					break;
				}
			}

			int popups = gowithme_web_popups_wanted();
			if(popups >= 0) gowithme_popups_set(popups);

			int autoload = gowithme_web_autoload_wanted();
			if(autoload >= 0) gowithme_autoload_switch(autoload);

			/* "Send a report" on the Help screen. */
			if(gowithme_web_report_wanted())
			{
				char code[GOWITHME_REPORT_CODE_MAX], facts[256], *p = facts, *end = facts + sizeof(facts);

				p = gowithme_lit(p, end, "{");
				p = gowithme_json_kv(p, end, "firmware", gowithme_console_firmware());
				p = gowithme_lit(p, end, ",");
				p = gowithme_json_kv(p, end, "language", gowithme_lang_tags[gowithme_lang]);
				p = gowithme_lit(p, end, ",");
				p = gowithme_json_kv(p, end, "signedIn", gowithme_foreground);
				p = gowithme_lit(p, end, gowithme_cfg.valid ? ",\"linked\":true}" : ",\"linked\":false}");
				gowithme_step = GOWITHME_STEP_REPORT;
				gowithme_write_status();
				int status = gowithme_report_send(&gowithme_cfg, facts, code, sizeof(code));
				char error[GOWITHME_WEB_ERROR_MAX] = "";
				if(status != 200) gowithme_http_error(error, sizeof(error), status);
				gowithme_web_report_done(code, error);
				gowithme_step = GOWITHME_STEP_WAIT;
			}

			if(gowithme_web_welcome_read() && !gowithme_welcome_seen)
			{
				gowithme_log("page: welcome read");
				gowithme_welcome_mark();
				gowithme_web_refresh();
			}

			if(!gowithme_cfg.valid)
			{
				gowithme_step = GOWITHME_STEP_PAIR;
				gowithme_pair_step();
				gowithme_step = GOWITHME_STEP_WAIT;
				gowithme_web_refresh();
			}

			if(gowithme_instance_stop_requested())
			{
				/* Close the running session now; the new copy opens its own
				 * on its first poll. Both halves wait until the game is left,
				 * and the journal gives one whole session for them. */
				char line[GOWITHME_RECORD_MAX];
				size_t len = gowithme_session_close(&gowithme_sess, gowithme_now_raw(), line, sizeof(line));
				if(len) gowithme_pending_add(line, len);
				for(int c = 0; c < GOWITHME_COOP_MAX; c++)
				{
					len = gowithme_session_close(&gowithme_coop[c], gowithme_now_raw(), line, sizeof(line));
					if(len) gowithme_pending_add(line, len);
				}
				gowithme_open_save(&gowithme_sess, gowithme_coop, GOWITHME_COOP_MAX, gowithme_now_raw());

				gowithme_log("a new copy asked to take over, exiting");
				return 0;
			}
			sleep(1);
		}
	}
}
