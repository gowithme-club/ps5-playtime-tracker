/* Who is playing: the console user and the name used for account.
 *
 * account is the account key on the server and must match across heartbeat,
 * sessions and trophies, or one person becomes two. Order:
 *
 *   1. account from config.cfg, if set, for every user;
 *   2. the console profile name (sceUserServiceGetUserName);
 *   3. the user id in hex, the name of the user's folder in /user/home.
 *
 * The user service is unreliable from a payload. On 13.40
 * sceUserServiceInitialize never returns in a process started by elfldr,
 * and without Initialize every call returns 0x80960002. So Initialize and
 * the calls run in a separate thread with a timeout: if it hangs, the thread
 * is abandoned, the service is off for this run, and steps 1 and 3 apply.
 *
 * Without the service, the current user is the only folder in /user/home.
 * With several users there is no telling who plays; sessions then go to
 * the first one and the log gets a warning.
 */

#ifndef GOWITHME_USER_H
#define GOWITHME_USER_H

#include <dirent.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "log.h"
#include "session.h"

#define GOWITHME_USER_HOME   "/user/home"
#define GOWITHME_USER_NONE   (-1)
#define GOWITHME_USER_WAIT_S 3

int sceUserServiceInitialize(void *params);
int sceUserServiceGetForegroundUser(int *user_id);
int sceUserServiceGetUserName(int user_id, char *name, size_t size);
/* Four slots, -1 where nobody is signed in. */
int sceUserServiceGetLoginUserIdList(int *list);

/* Whether the service responds; cleared after the first hang. */
static int gowithme_usvc_alive = 1;

typedef struct
{
	pthread_mutex_t lock;
	pthread_cond_t  cond;
	int             done;
	int             user_id;   /* input for the name, output for foreground */
	int             rc;
	char            name[GOWITHME_ACCOUNT_LEN];
	int             want_name; /* 0 foreground, 1 name, 2 everyone signed in */
	int             list[GOWITHME_PLAYERS_MAX];
} gowithme_usvc_call_t;

static void *gowithme_usvc_worker(void *arg)
{
	gowithme_usvc_call_t *c = arg;
	int rc, uid = c->user_id;
	int list[GOWITHME_PLAYERS_MAX] = { -1, -1, -1, -1 };
	char name[GOWITHME_ACCOUNT_LEN] = "";
	static int inited = 0;

	/* Without Initialize the service returns 0x80960002 (not initialized);
	 * measured on 13.40 under Payload Manager. Under elfldr Initialize hung;
	 * here it runs in a thread with a timeout, so a hang is harmless. */
	if(!inited)
	{
		int irc = sceUserServiceInitialize(NULL);
		inited = 1;
		if(irc) gowithme_log("user service: Initialize -> 0x%08x", irc);
	}

	if(c->want_name == 2)  rc = sceUserServiceGetLoginUserIdList(list);
	else if(c->want_name)  rc = sceUserServiceGetUserName(uid, name, sizeof(name));
	else                   rc = sceUserServiceGetForegroundUser(&uid);

	pthread_mutex_lock(&c->lock);
	c->rc = rc;
	c->user_id = uid;
	memcpy(c->list, list, sizeof(list));
	snprintf(c->name, sizeof(c->name), "%s", name);
	c->done = 1;
	pthread_cond_signal(&c->cond);
	pthread_mutex_unlock(&c->lock);
	return NULL;
}

/* One service call with a timeout. The call struct lives on the heap and is
 * left to the abandoned thread on a hang, so it must not be freed then. For
 * want_name 2, name is the list's place (GOWITHME_PLAYERS_MAX ints). */
static int gowithme_usvc_call(int want_name, int *user_id, char *name, size_t size)
{
	if(!gowithme_usvc_alive) return -1;

	gowithme_usvc_call_t *c = calloc(1, sizeof(*c));
	if(!c) return -1;

	pthread_mutex_init(&c->lock, NULL);
	pthread_cond_init(&c->cond, NULL);
	c->want_name = want_name;
	c->user_id = *user_id;

	pthread_t th;
	if(pthread_create(&th, NULL, gowithme_usvc_worker, c) != 0) { free(c); return -1; }
	pthread_detach(th);

	struct timespec until;
	clock_gettime(CLOCK_REALTIME, &until);
	until.tv_sec += GOWITHME_USER_WAIT_S;

	pthread_mutex_lock(&c->lock);
	while(!c->done)
		if(pthread_cond_timedwait(&c->cond, &c->lock, &until) != 0) break;
	int done = c->done, rc = c->rc;
	pthread_mutex_unlock(&c->lock);

	if(!done)
	{
		gowithme_usvc_alive = 0;
		gowithme_log("user service: no answer in %d s, continuing without it", GOWITHME_USER_WAIT_S);
		return -1;
	}

	*user_id = c->user_id;
	if(want_name == 2 && name && size >= sizeof(c->list)) memcpy(name, c->list, sizeof(c->list));
	else if(name) snprintf(name, size, "%s", c->name);
	free(c);

	if(rc != 0)
		gowithme_log("user service: %s -> 0x%08x",
		        want_name == 2 ? "GetLoginUserIdList" : want_name ? "GetUserName" : "GetForegroundUser", rc);
	return rc;
}

/* Users from the /user/home folders (folder name is the id in hex). */
static int gowithme_user_from_home(void)
{
	DIR *d = opendir(GOWITHME_USER_HOME);
	struct dirent *e;
	int found = GOWITHME_USER_NONE, count = 0;

	if(!d) return GOWITHME_USER_NONE;

	while((e = readdir(d)) != NULL)
	{
		char *end = NULL;
		if(e->d_name[0] == '.') continue;
		unsigned long id = strtoul(e->d_name, &end, 16);
		if(!end || *end || !id) continue;
		if(found == GOWITHME_USER_NONE) found = (int)id;
		count++;
	}
	closedir(d);

	if(count > 1)
	{
		static int warned = 0;
		if(!warned++) gowithme_log("%d users in /user/home and no user service: using 0x%08x", count, found);
	}
	return found;
}

static int gowithme_user_foreground(void)
{
	int uid = GOWITHME_USER_NONE;

	if(gowithme_usvc_call(0, &uid, NULL, 0) == 0 && uid != GOWITHME_USER_NONE && uid != 0)
		return uid;

	return gowithme_user_from_home();
}

/* Everyone signed in on the console: the profile on each controller, Remote
 * Play included. Switching users signs the last one out (ConsoleLogout
 * "switchUser" in the journal), so a second profile here is a second player.
 * Returns how many, 0 without the service. */
static int gowithme_user_signed_in_all(int *out)
{
	int list[GOWITHME_PLAYERS_MAX], uid = GOWITHME_USER_NONE, n = 0;

	if(gowithme_usvc_call(2, &uid, (char *)list, sizeof(list)) != 0) return 0;
	for(int i = 0; i < GOWITHME_PLAYERS_MAX; i++)
		if(list[i] != GOWITHME_USER_NONE && list[i] != 0) out[n++] = list[i];
	return n;
}

/* The user signed in on the console as the service says, or GOWITHME_USER_NONE.
 * Unlike gowithme_user_foreground there is no guess from /user/home: the console
 * page names this profile to the person in front of it. */
static int gowithme_user_signed_in(void)
{
	int uid = GOWITHME_USER_NONE;

	if(gowithme_usvc_call(0, &uid, NULL, 0) == 0 && uid != GOWITHME_USER_NONE && uid != 0) return uid;
	return GOWITHME_USER_NONE;
}

/* Name cache: a profile name does not change mid-run, and there is no need
 * to ask the service on every poll. */
#define GOWITHME_USER_CACHE 8

static struct { int uid; char name[GOWITHME_ACCOUNT_LEN]; } gowithme_user_cache[GOWITHME_USER_CACHE];
static int gowithme_user_cached = 0;

/* The user whose name is account, as this run has looked it up, or
 * GOWITHME_USER_NONE. */
static int gowithme_user_id_of(const char *account)
{
	for(int i = 0; i < gowithme_user_cached; i++)
		if(!strcmp(gowithme_user_cache[i].name, account)) return gowithme_user_cache[i].uid;
	return GOWITHME_USER_NONE;
}

/* account for data of user uid. */
static void gowithme_user_account(const char *cfg_account, int uid, char *out, size_t size)
{
	if(cfg_account && cfg_account[0]) { snprintf(out, size, "%s", cfg_account); return; }

	for(int i = 0; i < gowithme_user_cached; i++)
		if(gowithme_user_cache[i].uid == uid) { snprintf(out, size, "%s", gowithme_user_cache[i].name); return; }

	char name[GOWITHME_ACCOUNT_LEN] = "";
	int id = uid;

	if(uid == GOWITHME_USER_NONE || gowithme_usvc_call(1, &id, name, sizeof(name)) != 0 || !name[0])
		snprintf(name, sizeof(name), "%08x", (unsigned)uid);

	/* The fallback is cached too: otherwise every call would wait for the
	 * timeout again, and the name must not change within a run anyway. */
	if(gowithme_user_cached < GOWITHME_USER_CACHE)
	{
		gowithme_user_cache[gowithme_user_cached].uid = uid;
		snprintf(gowithme_user_cache[gowithme_user_cached].name, GOWITHME_ACCOUNT_LEN, "%s", name);
		gowithme_user_cached++;
		gowithme_log("user 0x%08x -> account \"%s\"", (unsigned)uid, name);
	}

	snprintf(out, size, "%s", name);
}

#endif /* GOWITHME_USER_H */
