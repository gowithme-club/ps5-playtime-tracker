/* PS4 game trophies from the trophy images, including those earned while
 * the payload was not running.
 *
 * A PS4 set keeps its state in an encrypted PFS image whose key is sealed
 * for this console:
 *
 *   /user/home/<uid_hex>/trophy/data/<NPWR>/trophy.img   2 MiB
 *   /user/home/<uid_hex>/trophy/data/<NPWR>/sealedkey    96 bytes, "pfsSKKey"
 *
 * The system mounts an image only while it works with it, so the payload
 * mounts one itself, the way the save backup payloads do: it unseals the key
 * through /dev/pfsmgr and mounts a private copy of the image with
 * sceFsMountTrophyData. The original is only ever read. Inside are
 * TRPTITLE.DAT (the state) and TRPTRANS.DAT.
 *
 * TRPTITLE.DAT is big-endian and plain: no hash chunks, unlike the PS5 file
 * (trophy2.h). Magic 8D 1F 8D 08, block count at +0x08, from 0x30 the same
 * table of 0x20-byte block entries: type, record size, ?, record count,
 * offset (8 bytes). Block 0x800 has one record per trophy, laid out like the
 * PS5 one: id (+0x10), flags (+0x14, low bit set when earned), earned time
 * (+0x20, microseconds since 0001-01-01 on the journal clock; +0x28 is the
 * same moment on the system clock). Block 0x200 lists the titles that use
 * the set, the id ("CUSA03980_00") at +0x10 of a record.
 *
 * The pfsmgr ioctl and the mount need the authid of the system's save tool,
 * held only for the duration of one set. The mount functions are looked up
 * at run time: a firmware without them loses this source, not the payload.
 * Nothing is mounted while a game is loaded: its set is being written, and
 * its trophies arrive as notifications meanwhile (notif.h).
 *
 * The image has no names or grades (TROPHY.TRP keeps them encrypted), so a
 * set goes out as ids and times, and the server names the trophies by the
 * set. It goes as its full state, like a PS5 set, and the server drops what
 * a notification already delivered.
 *
 * Parsing is pure, covered by a host test (tests/fixtures/trptitle_ps4.dat).
 */

#ifndef GOWITHME_TROPHY1_H
#define GOWITHME_TROPHY1_H

#include "trophy2.h"

#define GOWITHME_T1_TITLES 0x200

static uint64_t gowithme_t1_be(const uint8_t *p, int bytes)
{
	uint64_t v = 0;
	for(int i = 0; i < bytes; i++) v = (v << 8) | p[i];
	return v;
}

/* Earned trophies into items, like gowithme_t2_parse. title_id gets the first
 * title that uses the set ("CUSA03980"), or stays empty. Returns the count,
 * or -1 if the file does not look like a PS4 TRPTITLE.DAT. */
static int gowithme_t1_parse(const uint8_t *d, size_t n, int64_t offset, gowithme_t2_item_t *items, int max,
                        char *title_id, size_t title_size)
{
	static const uint8_t magic[4] = { 0x8d, 0x1f, 0x8d, 0x08 };
	int got = -1;

	if(title_size) title_id[0] = 0;
	if(n < 0x30 || memcmp(d, magic, 4)) return -1;

	uint64_t blocks = gowithme_t1_be(d + 0x08, 4);
	if(blocks > 64 || 0x30 + blocks * 0x20 > n) return -1;

	for(uint64_t b = 0; b < blocks; b++)
	{
		const uint8_t *e = d + 0x30 + b * 0x20;
		uint64_t type = gowithme_t1_be(e, 4), size = gowithme_t1_be(e + 4, 4);
		uint64_t count = gowithme_t1_be(e + 12, 4), base = gowithme_t1_be(e + 16, 8);
		uint64_t step = 0x10 + size;

		if(type != GOWITHME_T1_TITLES && type != GOWITHME_T2_TROPHY) continue;
		if(size < 0x20 || count > GOWITHME_T2_MAX || base > n || count * step > n - base) return -1;

		if(type == GOWITHME_T1_TITLES)
		{
			const uint8_t *r = d + base + 0x10;
			size_t len = 0;
			/* Letters and digits up to the underscore. */
			while(count && len < 9 && len + 1 < title_size &&
			      ((r[len] >= 'A' && r[len] <= 'Z') || (r[len] >= '0' && r[len] <= '9')))
			{
				title_id[len] = (char)r[len];
				len++;
			}
			if(title_size) title_id[len == 9 ? len : 0] = 0;
			continue;
		}

		got = 0;
		for(uint64_t i = 0; i < count; i++)
		{
			const uint8_t *r = d + base + i * step;
			if(gowithme_t1_be(r, 4) != GOWITHME_T2_TROPHY) return -1;

			uint64_t id = gowithme_t1_be(r + 0x10, 4), flags = gowithme_t1_be(r + 0x14, 4), ticks = gowithme_t1_be(r + 0x20, 8);
			if(!(flags & 1) || ticks / 1000000 <= GOWITHME_JOURNAL_EPOCH || got >= max) continue;

			items[got].id = (int)id;
			items[got].earned = (int64_t)(ticks / 1000000) - GOWITHME_JOURNAL_EPOCH - offset;
			got++;
		}
	}
	return got;
}

#ifndef GOWITHME_HOST_TEST

#include <errno.h>
#include <sys/ioctl.h>
#include <ps5/kernel.h>

#include "game.h"

#define GOWITHME_T1_SEEN_FILE GOWITHME_DATA_DIR "/trophy1.txt"
#define GOWITHME_T1_IMAGE     GOWITHME_DATA_DIR "/trophy1.img"
#define GOWITHME_T1_MOUNT     GOWITHME_DATA_DIR "/trophy1.mnt"
#define GOWITHME_T1_FS_LIB    "/system/priv/lib/libSceFsInternalForVsh.sprx"
#define GOWITHME_T1_PFSMGR    "/dev/pfsmgr"

#define GOWITHME_T1_UNSEAL       0xc0845302UL
#define GOWITHME_T1_AUTHID       0x4800000000000010ULL   /* the system's save tool */
#define GOWITHME_T1_SEALED_LEN   0x60
#define GOWITHME_T1_KEY_LEN      0x20
#define GOWITHME_T1_IMAGE_MAX    (16 * 1024 * 1024)

/* Images are mounted one at a time, and the first run finds the whole
 * history: a few per scan. */
#define GOWITHME_T1_PER_SCAN 3
#define GOWITHME_T1_SETS     512

typedef struct { uint8_t reserved; char *budgetid; uint8_t pad[64]; } gowithme_t1_mount_opt_t;
typedef struct { uint8_t dummy; uint8_t pad[64]; } gowithme_t1_umount_opt_t;

int sceKernelLoadStartModule(const char *path, size_t args, const void *argp, uint32_t flags, void *opt, int *res);

static int (*gowithme_t1_mount_init)(gowithme_t1_mount_opt_t *);
static int (*gowithme_t1_mount)(gowithme_t1_mount_opt_t *, const char *, const char *, uint8_t *);
static int (*gowithme_t1_umount_init)(gowithme_t1_umount_opt_t *);
static int (*gowithme_t1_umount)(gowithme_t1_umount_opt_t *, const char *, int, int);

/* 0 not tried yet, 1 ready, -1 this firmware has no way in. */
static int gowithme_t1_ready = 0;

static gowithme_t2_seen_t gowithme_t1_seen[GOWITHME_T1_SETS];
static int gowithme_t1_seen_n = -1;
static int64_t gowithme_t1_next_scan = 0;

static void gowithme_t1_unmount(int handle)
{
	gowithme_t1_umount_opt_t opt;

	memset(&opt, 0, sizeof(opt));
	gowithme_t1_umount_init(&opt);
	if(gowithme_t1_umount(&opt, GOWITHME_T1_MOUNT, handle, 0) >= 0) return;

	memset(&opt, 0, sizeof(opt));
	gowithme_t1_umount_init(&opt);
	if(gowithme_t1_umount(&opt, GOWITHME_T1_MOUNT, handle, 1) < 0)
		gowithme_log("PS4 trophies: the image copy stays mounted");
}

static int gowithme_t1_setup(void)
{
	pid_t pid = getpid();
	int handle = sceKernelLoadStartModule(GOWITHME_T1_FS_LIB, 0, NULL, 0, NULL, NULL);

	if(handle > 0)
	{
		gowithme_t1_mount_init  = (void *)kernel_dynlib_dlsym(pid, (uint32_t)handle, "sceFsInitMountTrophyDataOpt");
		gowithme_t1_mount       = (void *)kernel_dynlib_dlsym(pid, (uint32_t)handle, "sceFsMountTrophyData");
		gowithme_t1_umount_init = (void *)kernel_dynlib_dlsym(pid, (uint32_t)handle, "sceFsInitUmountTrophyDataOpt");
		gowithme_t1_umount      = (void *)kernel_dynlib_dlsym(pid, (uint32_t)handle, "sceFsUmountTrophyData");
	}
	if(!gowithme_t1_mount_init || !gowithme_t1_mount || !gowithme_t1_umount_init || !gowithme_t1_umount || access(GOWITHME_T1_PFSMGR, F_OK) != 0)
	{
		gowithme_log("PS4 trophies: this firmware cannot mount trophy images (module 0x%x)", handle);
		return -1;
	}

	/* What a copy killed in the middle of a set left behind. */
	if(rmdir(GOWITHME_T1_MOUNT) != 0 && errno != ENOENT) gowithme_t1_unmount(0);
	rmdir(GOWITHME_T1_MOUNT);
	unlink(GOWITHME_T1_IMAGE);
	return 1;
}

static void gowithme_t1_seen_load(void)
{
	char line[128];
	FILE *f = fopen(GOWITHME_T1_SEEN_FILE, "r");

	gowithme_t1_seen_n = 0;
	if(!f) return;

	while(gowithme_t1_seen_n < GOWITHME_T1_SETS && fgets(line, sizeof(line), f))
	{
		gowithme_t2_seen_t *s = &gowithme_t1_seen[gowithme_t1_seen_n];
		long long mtime, size;
		if(sscanf(line, "%x %15s %lld %lld", &s->uid, s->set_id, &mtime, &size) != 4) continue;
		s->mtime = mtime;
		s->size = size;
		gowithme_t1_seen_n++;
	}
	fclose(f);
}

static void gowithme_t1_seen_save(void)
{
	const char *tmp = GOWITHME_T1_SEEN_FILE ".tmp";
	FILE *f = fopen(tmp, "w");

	if(!f) return;
	for(int i = 0; i < gowithme_t1_seen_n; i++)
		fprintf(f, "%08x %s %lld %lld\n", gowithme_t1_seen[i].uid, gowithme_t1_seen[i].set_id,
		        (long long)gowithme_t1_seen[i].mtime, (long long)gowithme_t1_seen[i].size);
	int failed = fflush(f) != 0 || ferror(f);
	fsync(fileno(f));
	fclose(f);

	if(failed) unlink(tmp);
	else rename(tmp, GOWITHME_T1_SEEN_FILE);
}

/* Forget which sets went out, as gowithme_trophy2_forget does. */
static void gowithme_trophy1_forget(void)
{
	gowithme_t1_seen_n = 0;
	gowithme_t1_next_scan = 0;
	unlink(GOWITHME_T1_SEEN_FILE);
}

static gowithme_t2_seen_t *gowithme_t1_seen_get(unsigned uid, const char *set_id)
{
	for(int i = 0; i < gowithme_t1_seen_n; i++)
		if(gowithme_t1_seen[i].uid == uid && !strcmp(gowithme_t1_seen[i].set_id, set_id)) return &gowithme_t1_seen[i];
	return NULL;
}

/* A private copy of the image. 1 if it is whole. */
static int gowithme_t1_copy(const char *image)
{
	static char buf[65536];
	int in = open(image, O_RDONLY), out, ok = 1;
	ssize_t got;

	if(in < 0) return 0;
	out = open(GOWITHME_T1_IMAGE, O_WRONLY | O_CREAT | O_TRUNC, 0600);
	if(out < 0) { close(in); return 0; }

	while((got = read(in, buf, sizeof(buf))) > 0)
		if(write(out, buf, (size_t)got) != got) { ok = 0; break; }
	if(got < 0) ok = 0;

	close(in);
	close(out);
	return ok;
}

/* TRPTITLE.DAT of one set, read from a mounted copy of its image. The
 * caller frees the buffer. NULL with *again set when the image changed
 * under the copy and is worth another try. */
static uint8_t *gowithme_t1_read_set(const char *dir, const struct stat *before, size_t *len, int *again)
{
	char path[256];
	uint8_t *sealed = calloc(1, 0x200), key[GOWITHME_T1_KEY_LEN], *state = NULL;
	uint8_t caps[16] = { 0 }, raised[16];
	struct stat st;
	pid_t pid = getpid();
	int fd, unsealed = 0;

	*again = 0;
	if(!sealed) return NULL;

	snprintf(path, sizeof(path), "%s/sealedkey", dir);
	fd = open(path, O_RDONLY);
	if(fd < 0 || read(fd, sealed, GOWITHME_T1_SEALED_LEN) != GOWITHME_T1_SEALED_LEN || memcmp(sealed, "pfsSKKey", 8))
	{
		if(fd >= 0) close(fd);
		free(sealed);
		return NULL;
	}
	close(fd);

	snprintf(path, sizeof(path), "%s/trophy.img", dir);
	if(!gowithme_t1_copy(path) || stat(path, &st) != 0 ||
	   st.st_mtime != before->st_mtime || st.st_size != before->st_size)
	{
		unlink(GOWITHME_T1_IMAGE);
		free(sealed);
		*again = 1;
		return NULL;
	}

	uint64_t authid = kernel_get_ucred_authid(pid);
	int have_caps = kernel_get_ucred_caps(pid, caps) == 0;
	memcpy(raised, caps, sizeof(raised));
	raised[7] |= 0x40;
	if(have_caps) kernel_set_ucred_caps(pid, raised);
	kernel_set_ucred_authid(pid, GOWITHME_T1_AUTHID);

	fd = open(GOWITHME_T1_PFSMGR, O_RDWR);
	if(fd >= 0)
	{
		uint32_t status = 1;
		if(ioctl(fd, GOWITHME_T1_UNSEAL, sealed) >= 0)
			memcpy(&status, sealed + GOWITHME_T1_SEALED_LEN + GOWITHME_T1_KEY_LEN, sizeof(status));
		close(fd);
		if(!status)
		{
			memcpy(key, sealed + GOWITHME_T1_SEALED_LEN, GOWITHME_T1_KEY_LEN);
			unsealed = 1;
		}
	}
	memset(sealed, 0, 0x200);
	free(sealed);

	if(unsealed)
	{
		gowithme_t1_mount_opt_t opt;
		int handle;

		mkdir(GOWITHME_T1_MOUNT, 0700);
		memset(&opt, 0, sizeof(opt));
		gowithme_t1_mount_init(&opt);
		opt.budgetid = "system";
		handle = gowithme_t1_mount(&opt, GOWITHME_T1_IMAGE, GOWITHME_T1_MOUNT, key);
		memset(key, 0, sizeof(key));

		if(handle >= 0)
		{
			state = gowithme_t2_read(GOWITHME_T1_MOUNT "/TRPTITLE.DAT", GOWITHME_T2_FILE_MAX, len);
			gowithme_t1_unmount(handle);
		}
		rmdir(GOWITHME_T1_MOUNT);
	}

	if(have_caps) kernel_set_ucred_caps(pid, caps);
	kernel_set_ucred_authid(pid, authid);
	unlink(GOWITHME_T1_IMAGE);
	return state;
}

/* One set: read, parse and queue. 1 when done (queued, nothing earned, or
 * unreadable for good), 0 to retry later. */
static int gowithme_t1_queue_set(unsigned uid, const char *set_id, const char *dir, const struct stat *before,
                            const char *cfg_account, int *queued)
{
	char title_id[GOWITHME_TITLE_ID_LEN] = "", title[GOWITHME_TITLE_LEN] = "", account[GOWITHME_ACCOUNT_LEN];
	size_t len = 0;
	int again = 0, ok = 1, lines = 0;
	uint8_t *d = gowithme_t1_read_set(dir, before, &len, &again);

	if(!d)
	{
		if(!again) gowithme_log("PS4 trophies %s: image not read", set_id);
		return !again;
	}

	int n = gowithme_t1_parse(d, len, gowithme_journal_offset, gowithme_t2_items, GOWITHME_T2_MAX, title_id, sizeof(title_id));
	free(d);

	if(n < 0) { gowithme_log("PS4 trophies %s: file not parsed", set_id); return 1; }
	if(n == 0) return 1;

	if(title_id[0]) gowithme_game_title(title_id, title, sizeof(title));
	gowithme_user_account(cfg_account, (int)uid, account, sizeof(account));

	for(int start = 0, next = 0; start < n; start = next)
	{
		size_t l = gowithme_t2_build_line(gowithme_t2_line, sizeof(gowithme_t2_line) - 1, account, set_id, title,
		                             NULL, NULL, gowithme_t2_items, n, start, &next);
		if(!l) { next = start + 1; continue; }

		gowithme_t2_line[l++] = '\n';
		if(gowithme_queue_append(GOWITHME_TROPHY_QUEUE, gowithme_t2_line, l) != 0)
		{
			gowithme_log("PS4 trophies %s: queue refused", set_id);
			ok = 0;
			break;
		}
		lines++;
	}

	if(ok)
	{
		gowithme_log("PS4 trophies %s %s \"%s\": %d earned, %d lines queued", set_id, title_id, title, n, lines);
		(*queued)++;
	}
	return ok;
}

/* Called on every poll, works once per GOWITHME_T2_SCAN_SEC and only while no
 * game is loaded. Returns the number of sets queued. */
static int gowithme_trophy1_poll(const char *cfg_account, int64_t now, int game_loaded)
{
	char dir[200], path[256];
	struct stat st;
	int queued = 0, tried = 0, dirty = 0, more = 0;

	if(gowithme_t1_ready < 0 || game_loaded) return 0;
	if(now < gowithme_t1_next_scan && now > gowithme_t1_next_scan - 2 * GOWITHME_T2_SCAN_SEC) return 0;
	gowithme_t1_next_scan = now + GOWITHME_T2_SCAN_SEC;

	/* Trophy times are on the journal clock: wait for its offset if there is a journal. */
	if(!gowithme_journal_offset_known && stat(GOWITHME_JOURNAL_DB, &st) == 0) return 0;

	if(gowithme_t1_seen_n < 0) gowithme_t1_seen_load();

	DIR *home = opendir(GOWITHME_USER_HOME);
	if(!home) return 0;

	struct dirent *u;
	while(!more && (u = readdir(home)) != NULL)
	{
		char *e = NULL;
		unsigned long uid = strtoul(u->d_name, &e, 16);
		if(u->d_name[0] == '.' || !e || *e || !uid) continue;

		snprintf(path, sizeof(path), GOWITHME_USER_HOME "/%s/trophy/data", u->d_name);
		DIR *sets = opendir(path);
		if(!sets) continue;

		struct dirent *s;
		while((s = readdir(sets)) != NULL)
		{
			if(!gowithme_set_id_valid(s->d_name)) continue;

			snprintf(dir, sizeof(dir), GOWITHME_USER_HOME "/%s/trophy/data/%s", u->d_name, s->d_name);
			snprintf(path, sizeof(path), "%s/trophy.img", dir);
			if(stat(path, &st) != 0 || st.st_size <= 0 || st.st_size > GOWITHME_T1_IMAGE_MAX) continue;

			gowithme_t2_seen_t *seen = gowithme_t1_seen_get((unsigned)uid, s->d_name);
			if(seen && seen->mtime == (int64_t)st.st_mtime && seen->size == (int64_t)st.st_size) continue;
			if((int64_t)st.st_mtime > now - GOWITHME_T2_SETTLE_SEC && (int64_t)st.st_mtime < now + GOWITHME_T2_SCAN_SEC)
			{
				gowithme_t1_next_scan = now + GOWITHME_T2_SETTLE_SEC;
				continue;
			}

			if(tried++ >= GOWITHME_T1_PER_SCAN) { more = 1; break; }

			if(!gowithme_t1_ready && (gowithme_t1_ready = gowithme_t1_setup()) < 0) break;

			if(!seen)
			{
				if(gowithme_t1_seen_n >= GOWITHME_T1_SETS) continue;
				seen = &gowithme_t1_seen[gowithme_t1_seen_n++];
				memset(seen, 0, sizeof(*seen));
				seen->uid = (unsigned)uid;
				snprintf(seen->set_id, sizeof(seen->set_id), "%s", s->d_name);
				seen->mtime = -1;
			}

			if(gowithme_t1_queue_set((unsigned)uid, s->d_name, dir, &st, cfg_account, &queued))
			{
				seen->mtime = (int64_t)st.st_mtime;
				seen->size = (int64_t)st.st_size;
				dirty = 1;
			}
		}
		closedir(sets);
		if(gowithme_t1_ready < 0) break;
	}
	closedir(home);

	if(dirty) gowithme_t1_seen_save();
	/* Not everything fit in this scan: run the next one on the next poll. */
	if(more) gowithme_t1_next_scan = now;

	return queued;
}

#endif /* GOWITHME_HOST_TEST */

#endif /* GOWITHME_TROPHY1_H */
