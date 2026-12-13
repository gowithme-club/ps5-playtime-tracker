/* gowithme.club playtime tracker for a jailbroken PS5.
 *
 * A single-threaded loop every 10 seconds:
 *   - what is running -> session state machine -> closed sessions wait for
 *     the journal;
 *   - new sessions from the telemetry journal -> queue (journal.h); poll
 *     sessions only when the journal never showed them;
 *   - new trophy notifications -> trophy queue;
 *   - changed PS5 trophy files -> full set state into the same queue
 *     (trophy2.h);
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
#include "game.h"
#include "http.h"
#include "instance.h"
#include "journal.h"
#include "log.h"
#include "notif.h"
#include "pair.h"
#include "autoload.h"
#include "playtime.h"
#include "queue.h"
#include "recent.h"
#include "report.h"
#include "session.h"
#include "state.h"
#include "tile.h"
#include "trophy2.h"
#include "upload.h"
#include "user.h"
#include "version.h"
#include "web.h"

#define GWM_STATUS_FILE GWM_DATA_DIR "/status.txt"

#define GWM_POLL_SEC         10
#define GWM_HEARTBEAT_SEC    60
/* With a backlog on its way: session batches in one pass, and how soon the
 * next pass follows. */
#define GWM_BACKLOG_BATCHES  25
#define GWM_BACKLOG_SEC      5
/* The config is reread when the file changes, at most this often. */
#define GWM_CONFIG_CHECK_SEC 30

static gwm_config_t  gwm_cfg;
static gwm_session_t gwm_sess;
/* The other players of the game in gwm_sess, each from when they came in. */
#define GWM_COOP_MAX (GWM_PLAYERS_MAX - 1)
static gwm_session_t gwm_coop[GWM_COOP_MAX];
static gwm_state_t   gwm_state;

static int  gwm_last_code = 0;
static int  gwm_connected_once = 0;
/* The start notification waits for the first exchange with the server, so
 * one notification replaces "started" followed by "connected". */
static int  gwm_announced = 0;
static time_t gwm_cfg_mtime = 0;
static gwm_pair_t gwm_pair;
/* Raw time of the server's last 200, for the console page. */
static int64_t gwm_last_ok = 0;
/* The welcome screen was read, or the console was linked once: the page no
 * longer opens on it (web.h). */
static int gwm_welcome_seen = 0;

/* The profile signed in on the console, which the heartbeat names (record.h),
 * and the one the last answer was about (gwm_profile, upload.h). */
static char gwm_foreground[GWM_ACCOUNT_LEN] = "";
static char gwm_profile_for[GWM_ACCOUNT_LEN] = "";
/* Profiles told once this run that they are nobody's on the site yet. */
#define GWM_REMINDED_MAX 8
static char gwm_reminded[GWM_REMINDED_MAX][GWM_ACCOUNT_LEN];
static int  gwm_reminded_n = 0;

/* Where the tracker stands in Payload Manager's autoload (autoload.h), and
 * whether it has just put itself there and not said so yet. */
static int gwm_autoload = -1;
static int gwm_autoload_news = 0;

static void gwm_welcome_mark(void)
{
	FILE *f = fopen(GWM_WELCOME_FILE, "w");
	if(f) fclose(f);
	gwm_welcome_seen = 1;
}

/* On the PS5 the main thread's name is also the process name (ki_comm),
 * which sets us apart from all the other payload.elf. The .elf suffix is
 * required: Payload Manager treats only processes named *.elf as payloads
 * and hides the rest as system ones. MAXCOMLEN is 19 characters. */
static void gwm_name_self(void)
{
#ifdef SYS_thr_set_name
	syscall(SYS_thr_set_name, -1, GWM_PRODUCT ".elf");
#endif
}

static void gwm_config_refresh(int announce)
{
	struct stat st;
	time_t mtime = (stat(GWM_CONFIG_FILE, &st) == 0) ? st.st_mtime : 0;

	if(!announce && mtime == gwm_cfg_mtime) return;
	gwm_cfg_mtime = mtime;

	gwm_config_load(&gwm_cfg, GWM_CONFIG_FILE);
	gwm_popups = gwm_cfg.popups;
	if(gwm_cfg.valid && !gwm_welcome_seen) gwm_welcome_mark();
	if(gwm_cfg.valid) gwm_recent_owner(gwm_cfg.token);

	gwm_log("config: %s, host=%s:%u, account=%s", gwm_cfg.valid ? "token set" : "no token, pairing by code",
	        gwm_cfg.host, (unsigned)gwm_cfg.port, gwm_cfg.account[0] ? gwm_cfg.account : "(profile)");
}

/* No token: one pairing step (pair.h). The profile reported to the site is
 * whoever is at the console now. */
static void gwm_pair_step(void)
{
	static char profile[GWM_ACCOUNT_LEN] = "";

	if(!profile[0]) gwm_user_account(gwm_cfg.account, gwm_user_foreground(), profile, sizeof(profile));

	if(gwm_pair_tick(&gwm_pair, &gwm_cfg, profile, gwm_tile_shown))
	{
		gwm_config_refresh(1);
		gwm_connected_once = 1;
		if(profile[0]) gwm_toast(GWM_TR(CONSOLE_LINKED_TO), profile);
		else gwm_toast("%s", GWM_TR(CONSOLE_LINKED));
		return;
	}

	/* Without a key, the code notification announces the start. No code
	 * means the server is unreachable, which is worth saying right away. */
	if(gwm_announced) return;
	if(gwm_pair.active) gwm_announced = 1;
	else if(gwm_pair.next_start > gwm_now_raw())
	{
		gwm_announced = 1;
		gwm_alert("%s", GWM_TR(NO_CODE));
	}
}

/* What the console page shows (web.h). */
static void gwm_web_refresh(void)
{
	gwm_web_view_t v;
	int64_t now = gwm_now_raw();

	memset(&v, 0, sizeof(v));
	const char *state;

	if(gwm_cfg.valid)                  state = gwm_profile.unclaimed ? "claim" : "linked";
	else if(gwm_pair.done)             state = "stopped";
	else if(gwm_pair.active)           state = "code";
	else if(gwm_pair.next_start > now) state = "offline";
	else                               state = "connecting";

	snprintf(v.state, sizeof(v.state), "%s", state);
	v.code_left = -1;
	if(!gwm_cfg.valid && gwm_pair.active)
	{
		snprintf(v.code, sizeof(v.code), "%s", gwm_pair.code);
		v.code_left = gwm_pair.code_end > now ? gwm_pair.code_end - now : 0;
	}
	if(gwm_cfg.valid && gwm_profile.unclaimed)
	{
		snprintf(v.code, sizeof(v.code), "%s", gwm_profile.code);
		snprintf(v.profile, sizeof(v.profile), "%s", gwm_profile_for);
	}
	v.sync_ago = gwm_last_ok ? now - gwm_last_ok : -1;
	if(v.sync_ago < -1) v.sync_ago = 0;
	v.queued = gwm_file_size(GWM_SESSION_QUEUE) + gwm_file_size(GWM_TROPHY_QUEUE);
	if(v.queued < 0) v.queued = 0;
	/* A profile shows only while the console is linked: after an unlink the
	 * address names someone the console no longer reports to. */
	if(gwm_cfg.valid) snprintf(v.profile_url, sizeof(v.profile_url), "%s", gwm_profile.url);
	v.rec_seconds = v.rec_games = v.rec_trophies = -1;
	if(gwm_cfg.valid)
	{
		v.rec_seconds = gwm_recorded.seconds;
		v.rec_games = gwm_recorded.games;
		v.rec_trophies = gwm_recorded.trophies;
		_Static_assert(GWM_RECENT_MAX <= GWM_WEB_RECENT_MAX, "the page's view holds every listed session");
		for(int i = 0; i < gwm_recent.count; i++)
		{
			int64_t ago = gwm_now() - gwm_recent.rows[i].ended;

			snprintf(v.recent[i].name, sizeof(v.recent[i].name), "%s", gwm_recent.rows[i].title);
			v.recent[i].seconds = gwm_recent.rows[i].seconds;
			v.recent[i].ago = ago > 0 ? ago : 0;
		}
		v.recent_count = gwm_recent.count;
	}
	/* A journal read for the first time, then its sessions on their way to
	 * the site: more than one batch of them still counts as loading. */
	v.history = gwm_journal_progress(&gwm_state);
	if(v.history < 0 && gwm_cfg.valid && gwm_file_size(GWM_SESSION_QUEUE) > GWM_BATCH_READ) v.history = 99;
	v.welcome = !gwm_cfg.valid && !gwm_welcome_seen;
	if(gwm_version_newer(gwm_latest, GWM_VERSION)) snprintf(v.latest, sizeof(v.latest), "%s", gwm_latest);
	v.popups = gwm_cfg.popups;
	v.autoload_known = gwm_autoload >= 0;
	v.autoload = gwm_autoload == 1;
	gwm_web_publish(&v);
}

/* The page's switch for routine notifications, kept in the config. If the
 * file cannot be written, the choice holds until the payload stops. */
static void gwm_popups_set(int on)
{
	gwm_log("page: routine notifications %s", on ? "on" : "off");
	if(on != gwm_cfg.popups)
	{
		if(gwm_config_save(GWM_CONFIG_FILE, "popups", on ? "true" : "false") == 0) gwm_config_refresh(1);
		else
		{
			gwm_log("config: could not write popups");
			gwm_cfg.popups = gwm_popups = on;
		}
	}
	gwm_web_refresh();
}

/* The page's switch for starting with the console. The choice is the
 * person's from here on: the tracker no longer adds itself. */
static void gwm_autoload_switch(int on)
{
	gwm_log("page: autoload %s", on ? "on" : "off");
	gwm_autoload = gwm_autoload_set(on);
	if(gwm_autoload >= 0) gwm_autoload_mark();
	gwm_autoload_news = 0;
	gwm_web_refresh();
}

static void gwm_write_status(void)
{
	char iso[GWM_ISO_LEN], started[GWM_ISO_LEN];
	FILE *f = fopen(GWM_STATUS_FILE ".tmp", "w");

	if(!f) return;

	gwm_iso_from_unix(iso, gwm_now_raw());
	gwm_iso_from_unix(started, gwm_sess.start);

	fprintf(f, "version = %s\n", GWM_VERSION);
	fprintf(f, "updated = %s\n", iso);
	fprintf(f, "token = %s\n", gwm_cfg.valid ? "yes" : "no");
	fprintf(f, "playing = %s\n", gwm_sess.active ? gwm_sess.title_id : "");
	fprintf(f, "title = %s\n", gwm_sess.active ? gwm_sess.title : "");
	fprintf(f, "account = %s", gwm_sess.active ? gwm_sess.account : "");
	for(int i = 0; i < GWM_COOP_MAX; i++) if(gwm_coop[i].active) fprintf(f, ", %s", gwm_coop[i].account);
	fprintf(f, "\n");
	fprintf(f, "signed_in = %s%s\n", gwm_foreground, gwm_profile.unclaimed ? " (not linked)" : "");
	fprintf(f, "started = %s\n", gwm_sess.active ? started : "");
	fprintf(f, "last_http = %d\n", gwm_last_code);
	fprintf(f, "clock_offset = %lld\n", (long long)gwm_clock_offset);
	fprintf(f, "clock_synced = %d\n", gwm_clock_synced);
	fprintf(f, "queue_sessions = %ld\n", gwm_file_size(GWM_SESSION_QUEUE));
	fprintf(f, "queue_trophies = %ld\n", gwm_file_size(GWM_TROPHY_QUEUE));
	fprintf(f, "notif_last_id = %lld\n", (long long)gwm_state.notif_last_id);
	fprintf(f, "journal_last_row = %lld\n", (long long)gwm_state.journal_last_row);
	fprintf(f, "journal_offset = %lld\n", gwm_journal_offset_known ? (long long)gwm_journal_offset : 0LL);
	fprintf(f, "queue_pending = %ld\n", gwm_file_size(GWM_PENDING_FILE));
	fprintf(f, "trophy2_sets = %d\n", gwm_t2_seen_n < 0 ? 0 : gwm_t2_seen_n);
	fclose(f);

	rename(GWM_STATUS_FILE ".tmp", GWM_STATUS_FILE);
	gwm_web_refresh();
}

#define GWM_SYSTEM_PARAM_LANG 1

int sceSystemServiceParamGetInt(int id, int *value);

/* The language of the notifications (lang.h); the last one stays when the
 * system does not answer. */
static void gwm_lang_detect(void)
{
	static int last = -1;
	int code = -1;

	if(sceSystemServiceParamGetInt(GWM_SYSTEM_PARAM_LANG, &code) != 0) return;
	gwm_lang = gwm_lang_of(code);
	if(code != last) gwm_log("language: %d (%s)", code, gwm_lang_tags[gwm_lang]);
	last = code;
}

/* The profile signed in on the console: the one config.cfg names for every
 * user, or the service's answer. Nothing when the service does not answer:
 * the page must not name the wrong person. */
static void gwm_foreground_detect(void)
{
	char name[GWM_ACCOUNT_LEN] = "";

	if(gwm_cfg.account[0]) snprintf(name, sizeof(name), "%s", gwm_cfg.account);
	else
	{
		int uid = gwm_user_signed_in();
		if(uid != GWM_USER_NONE) gwm_user_account(NULL, uid, name, sizeof(name));
	}
	if(strcmp(name, gwm_foreground)) gwm_log("signed in: %s", name[0] ? name : "(unknown)");
	snprintf(gwm_foreground, sizeof(gwm_foreground), "%s", name);
}

static int gwm_reminded_once(const char *profile)
{
	for(int i = 0; i < gwm_reminded_n; i++)
		if(!strcmp(gwm_reminded[i], profile)) return 0;
	if(gwm_reminded_n < GWM_REMINDED_MAX)
		snprintf(gwm_reminded[gwm_reminded_n++], GWM_ACCOUNT_LEN, "%s", profile);
	return 1;
}

/* What the answer changed for the profile signed in: claimed on the site
 * just now (by the code on the page, or by the owner), or found to be
 * nobody's, which its person hears once a run unless the page is in front
 * of them already. */
static void gwm_profile_news(const gwm_profile_t *before, int same_profile)
{
	if(same_profile && before->unclaimed && !gwm_profile.unclaimed && gwm_profile_for[0])
		gwm_toast(GWM_TR(PROFILE_LINKED), gwm_profile_for);
	if(gwm_profile.unclaimed && gwm_profile_for[0] && gwm_reminded_once(gwm_profile_for) && !gwm_web_open())
		gwm_alert("%s", GWM_TR(LINK_PROFILE));
}

/* A newer release, said once per version: the one said last is kept in
 * GWM_UPDATE_FILE across runs. The tile's footer keeps showing it. */
#define GWM_UPDATE_FILE GWM_DATA_DIR "/update.txt"

static void gwm_update_news(void)
{
	char said[16] = "";
	FILE *f;

	if(!gwm_version_newer(gwm_latest, GWM_VERSION)) return;
	if((f = fopen(GWM_UPDATE_FILE, "r")))
	{
		if(!fgets(said, sizeof(said), f)) said[0] = 0;
		said[strcspn(said, "\n")] = 0;
		fclose(f);
	}
	if(!strcmp(said, gwm_latest)) return;

	gwm_log("update: %s is out, this is %s", gwm_latest, GWM_VERSION);
	gwm_toast(GWM_TR(VERSION_OUT), gwm_latest);
	if((f = fopen(GWM_UPDATE_FILE, "w")))
	{
		fprintf(f, "%s\n", gwm_latest);
		fclose(f);
	}
}

/* One network pass: a heartbeat and, if the server answered, the queues. */
/* A game is in memory, played or not (gwm_poll), and whether this run has
 * sent the play-time counters. */
static int gwm_game_loaded = 0;
static int gwm_playtimes_done = 0;

/* Set by a pass that left more to send, or sent sessions the server has
 * yet to count. */
static int gwm_pass_again = 0;

static void gwm_net_pass(void)
{
	int was_synced = gwm_clock_synced;
	gwm_lang_detect();
	gwm_foreground_detect();

	gwm_profile_t before = gwm_profile;
	int same_profile = !strcmp(gwm_profile_for, gwm_foreground);
	int code = gwm_send_heartbeat(&gwm_cfg, &gwm_sess, gwm_coop, GWM_COOP_MAX, gwm_foreground, gwm_web_open());

	/* The first response brought the clock offset, but this heartbeat went
	 * out without it, with startedAt off by the clock error. If the error is
	 * noticeable, resend right away. */
	if(code == 200 && !was_synced && gwm_clock_synced &&
	   (gwm_clock_offset > 30 || gwm_clock_offset < -30))
		code = gwm_send_heartbeat(&gwm_cfg, &gwm_sess, gwm_coop, GWM_COOP_MAX, gwm_foreground, gwm_web_open());
	if(code == 200) snprintf(gwm_profile_for, sizeof(gwm_profile_for), "%s", gwm_foreground);

	if(code != gwm_last_code) gwm_log("heartbeat -> %d (clock offset %lld s)", code, (long long)gwm_clock_offset);
	gwm_last_code = code;

	/* The server does not know the key: the connection was removed on the
	 * site or the console was linked again. The key is erased; the queues are
	 * left alone. No code follows: removing the console on the site is how
	 * people unlink it, and a code repeating until the next reboot would only
	 * be noise. Loading the payload again pairs it anew. */
	if(code == 401)
	{
		gwm_log("server rejected the key, pairing on the next start");
		gwm_config_save(GWM_CONFIG_FILE, "token", "");
		gwm_config_refresh(1);
		gwm_connected_once = 0;
		gwm_announced = 1;
		gwm_pair.done = 1;
		gwm_recent_forget();
		gwm_alert("%s", GWM_TR(CONSOLE_UNLINKED));
		return;
	}

	if(!gwm_announced)
	{
		gwm_announced = 1;
		gwm_connected_once = (code == 200);
		gwm_toast("%s", code == 200 ? GWM_TR(STARTED) : GWM_TR(STARTED_OFFLINE));
	}

	if(code != 200) return;
	gwm_last_ok = gwm_now_raw();

	if(!gwm_connected_once)
	{
		gwm_connected_once = 1;
		gwm_toast("%s", GWM_TR(CONNECTED));
	}

	/* After "started" or "connected", which say the tracker is there at all. */
	gwm_profile_news(&before, same_profile);
	gwm_update_news();
	if(gwm_autoload_news)
	{
		/* Shown whatever the notifications switch says: it tells of a
		 * change to how the console starts, once. */
		gwm_autoload_news = 0;
		gwm_alert("%s", GWM_TR(AUTOLOAD_ADDED));
	}

	/* Queues go out only once the clock offset is known: otherwise
	 * timestamps would leave raw, and a resend with different ones is a
	 * duplicate. */
	if(!gwm_clock_synced) return;

	/* A backlog (a first run, or weeks without the tracker) goes out batch
	 * after batch, and the next pass comes soon: it brings what the server
	 * now counts, and takes the trophies still waiting. */
	int batches = 0, sent;
	while((sent = gwm_upload_sessions(&gwm_cfg)) == 200 && gwm_file_size(GWM_SESSION_QUEUE) > 0 &&
	      ++batches < GWM_BACKLOG_BATCHES);
	gwm_upload_trophies(&gwm_cfg);
	gwm_pass_again = sent == 200 || gwm_file_size(GWM_TROPHY_QUEUE) > 0;

	/* The console's own counters, once per run, when the journal is read to
	 * its end, every session it gave has gone out and no game is loaded
	 * (playtime.h). */
	if(!gwm_playtimes_done && !gwm_game_loaded && !gwm_sess.active && gwm_journal_seen.next_check &&
	   !gwm_journal_seen.forced && !gwm_journal_seen.fails && gwm_file_size(GWM_SESSION_QUEUE) <= 0 &&
	   gwm_file_size(GWM_PENDING_FILE) <= 0)
		gwm_playtimes_done = gwm_playtime_send(&gwm_cfg);
}

/* Everyone else signed in while a game is played: co-op players, each with
 * a session of their own. The journal names only who started the game, and
 * switching users signs the last one out, so another profile signed in is
 * another player (user.h). One profile for all (config.cfg) has no others. */
static void gwm_coop_update(int64_t now, const char *title_id, const char *title, int *heartbeat_due)
{
	char names[GWM_COOP_MAX][GWM_ACCOUNT_LEN], line[GWM_RECORD_MAX];
	int n = 0, changed;

	if(title_id[0] && gwm_sess.active && !gwm_cfg.account[0])
	{
		int ids[GWM_PLAYERS_MAX], k = gwm_user_signed_in_all(ids);
		for(int i = 0; i < k && n < GWM_COOP_MAX; i++)
		{
			char name[GWM_ACCOUNT_LEN];
			gwm_user_account(NULL, ids[i], name, sizeof(name));
			if(strcmp(name, gwm_sess.account)) snprintf(names[n++], GWM_ACCOUNT_LEN, "%s", name);
		}
	}

	/* Who left, or a game that changed under them. */
	for(int i = 0; i < GWM_COOP_MAX; i++)
	{
		gwm_session_t *c = &gwm_coop[i];
		char account[GWM_ACCOUNT_LEN];
		int stays = 0;

		if(!c->active) continue;
		for(int j = 0; j < n; j++) if(!strcmp(names[j], c->account)) stays = 1;
		snprintf(account, sizeof(account), "%s", c->account);
		size_t len = gwm_session_update(c, now, stays ? title_id : "", title, account, line, sizeof(line), &changed);
		if(len) gwm_pending_add(line, len);
		if(changed)
		{
			if(!c->active) gwm_log("co-op: %s left", account);
			*heartbeat_due = 1;
		}
	}

	/* Who came in. */
	for(int j = 0; j < n; j++)
	{
		int have = 0, slot = -1;
		for(int i = 0; i < GWM_COOP_MAX; i++)
		{
			if(gwm_coop[i].active && !strcmp(gwm_coop[i].account, names[j])) have = 1;
			else if(!gwm_coop[i].active && slot < 0) slot = i;
		}
		if(have || slot < 0) continue;
		gwm_session_update(&gwm_coop[slot], now, title_id, title, names[j], line, sizeof(line), &changed);
		gwm_log("co-op: %s plays %s too", names[j], title_id);
		*heartbeat_due = 1;
	}
}

static void gwm_poll(int *heartbeat_due)
{
	char title_id[GWM_TITLE_ID_LEN], title[GWM_TITLE_LEN] = "", account[GWM_ACCOUNT_LEN] = "";
	char line[GWM_RECORD_MAX];
	int changed = 0;
	int64_t now = gwm_now_raw();
	static char left[GWM_TITLE_ID_LEN] = "";

	int running = gwm_game_detect(title_id);
	gwm_game_loaded = running;

	/* The journal first: it says whether the loaded game is played, and
	 * who started it (journal.h). */
	if(gwm_journal_poll(&gwm_state, gwm_cfg.account, now, running ? title_id : NULL) > 0) *heartbeat_due = 1;

	int users[GWM_PLAYERS_MAX], n_users = 0;
	int played = running ? gwm_journal_playing(title_id, users, &n_users) : -1;
	int playing = running && played != 0;

	/* Left for the home screen, another game or another user: still loaded,
	 * nobody playing it. */
	if(running && !playing && strcmp(left, title_id))
		gwm_log("%s loaded, not played: the journal ended its session", title_id);
	snprintf(left, sizeof(left), "%s", running && !playing ? title_id : "");

	/* Title and owner are looked up only when a session starts: that is an
	 * app.db read and a user service call, not something for every poll. The
	 * owner is who started the game by the journal, else the profile open. */
	if(playing && !(gwm_sess.active && !strcmp(gwm_sess.title_id, title_id)))
	{
		if(!gwm_game_title(title_id, title, sizeof(title)))
			gwm_log("no title for %s", title_id);
		gwm_user_account(gwm_cfg.account, played == 1 && n_users ? users[0] : gwm_user_foreground(),
		                 account, sizeof(account));
	}
	else if(playing)
	{
		snprintf(title, sizeof(title), "%s", gwm_sess.title);
		snprintf(account, sizeof(account), "%s", gwm_sess.account);
	}

	size_t len = gwm_session_update(&gwm_sess, now, playing ? title_id : "", title, account,
	                                line, sizeof(line), &changed);
	if(len) gwm_pending_add(line, len);

	if(changed)
	{
		gwm_log(gwm_sess.active ? "playing %s \"%s\" (%s)" : "no game%s%s%s",
		        gwm_sess.active ? gwm_sess.title_id : "",
		        gwm_sess.active ? gwm_sess.title : "",
		        gwm_sess.active ? gwm_sess.account : "");
		*heartbeat_due = 1;
	}

	gwm_coop_update(now, gwm_sess.active ? gwm_sess.title_id : "", gwm_sess.title, heartbeat_due);

	if(gwm_notif_poll(&gwm_state, gwm_cfg.account) > 0) *heartbeat_due = 1;
	if(gwm_trophy2_poll(gwm_cfg.account, now) > 0) *heartbeat_due = 1;
}

int main(void)
{
	signal(SIGPIPE, SIG_IGN);
	setvbuf(stdout, NULL, _IONBF, 0);

	mkdir(GWM_DATA_DIR, 0777);
	gwm_name_self();

	gwm_log(GWM_PRODUCT_VERSION ", pid %d", (int)getpid());

	if(!gwm_instance_acquire())
	{
		gwm_log("old copy did not exit in %d s, quitting", GWM_TAKEOVER_WAIT_S);
		return 1;
	}

	gwm_recent_load();
	gwm_config_refresh(1);
	gwm_state_load(&gwm_state);
	gwm_session_init(&gwm_sess);
	for(int i = 0; i < GWM_COOP_MAX; i++) gwm_session_init(&gwm_coop[i]);

	gwm_lang_detect();
	struct stat welcome;
	if(stat(GWM_WELCOME_FILE, &welcome) == 0) gwm_welcome_seen = 1;

	gwm_autoload_news = gwm_autoload_first_run(&gwm_autoload);
	if(gwm_autoload >= 0) gwm_log("autoload: %s", gwm_autoload ? "on" : "off");

	gwm_icon_write();
	/* The page's first answer already knows whether to welcome. */
	gwm_web_refresh();
	gwm_web_start();
	gwm_tile_start(GWM_WEB_PORT);

	int64_t next_heartbeat = 0, next_config = 0;
	int heartbeat_due = 1;

	for(;;)
	{
		gwm_poll(&heartbeat_due);

		int64_t now = gwm_now_raw();

		if(now >= next_config)
		{
			gwm_config_refresh(0);
			next_config = now + GWM_CONFIG_CHECK_SEC;
		}

		/* A code on the page: every pass, so a claim on the phone shows
		 * within seconds. */
		if(gwm_cfg.valid && gwm_profile.unclaimed && gwm_web_open()) heartbeat_due = 1;

		if(gwm_cfg.valid && (heartbeat_due || now >= next_heartbeat || now < next_heartbeat - GWM_HEARTBEAT_SEC))
		{
			gwm_pass_again = 0;
			gwm_net_pass();
			heartbeat_due = 0;
			next_heartbeat = gwm_now_raw() + (gwm_pass_again ? GWM_BACKLOG_SEC : GWM_HEARTBEAT_SEC);
		}

		gwm_write_status();

		for(int i = 0; i < GWM_POLL_SEC; i++)
		{
			/* "Show a code" on the console page: a new pairing window after
			 * the last one ran out or the console was unlinked. */
			if(gwm_web_pair_wanted() && !gwm_cfg.valid && gwm_pair.done)
			{
				gwm_log("pairing: new code asked for on the console page");
				memset(&gwm_pair, 0, sizeof(gwm_pair));
			}

			/* The page was just opened: ask the server now who is signed
			 * in, rather than show the last answer for up to a minute. */
			if(gwm_web_opened())
			{
				/* The list may have been changed in Payload Manager. */
				gwm_autoload = gwm_autoload_state();
				gwm_web_refresh();
				if(gwm_cfg.valid)
				{
					heartbeat_due = 1;
					break;
				}
			}

			int popups = gwm_web_popups_wanted();
			if(popups >= 0) gwm_popups_set(popups);

			int autoload = gwm_web_autoload_wanted();
			if(autoload >= 0) gwm_autoload_switch(autoload);

			/* "Send a report" on the Help screen. */
			if(gwm_web_report_wanted())
			{
				char code[GWM_REPORT_CODE_MAX], facts[256], *p = facts, *end = facts + sizeof(facts);

				p = gwm_lit(p, end, "{");
				p = gwm_json_kv(p, end, "firmware", gwm_console_firmware());
				p = gwm_lit(p, end, ",");
				p = gwm_json_kv(p, end, "language", gwm_lang_tags[gwm_lang]);
				p = gwm_lit(p, end, ",");
				p = gwm_json_kv(p, end, "signedIn", gwm_foreground);
				p = gwm_lit(p, end, gwm_cfg.valid ? ",\"linked\":true}" : ",\"linked\":false}");
				gwm_write_status();
				gwm_web_report_done(gwm_report_send(&gwm_cfg, facts, code, sizeof(code)) == 200 ? code : NULL);
			}

			if(gwm_web_welcome_read() && !gwm_welcome_seen)
			{
				gwm_log("page: welcome read");
				gwm_welcome_mark();
				gwm_web_refresh();
			}

			if(!gwm_cfg.valid)
			{
				gwm_pair_step();
				gwm_web_refresh();
			}

			if(gwm_instance_stop_requested())
			{
				/* Close the running session now; the new copy opens its own
				 * on its first poll. Both halves wait for the journal, and if
				 * it is being written, one whole session goes from there. */
				char line[GWM_RECORD_MAX];
				size_t len = gwm_session_close(&gwm_sess, gwm_now_raw(), line, sizeof(line));
				if(len) gwm_pending_add(line, len);
				for(int c = 0; c < GWM_COOP_MAX; c++)
				{
					len = gwm_session_close(&gwm_coop[c], gwm_now_raw(), line, sizeof(line));
					if(len) gwm_pending_add(line, len);
				}

				gwm_log("a new copy asked to take over, exiting");
				return 0;
			}
			sleep(1);
		}
	}
}
