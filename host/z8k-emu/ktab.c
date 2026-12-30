/* ktab.c - the live process table (increment 162 step 6): every guest process of the run has an entry of the kernel's
 * proc table (_proc) and a user block in the memory of the machine (the machine image, drv_mm.c), so that ps, pstat
 * and adb -k see the processes of the run beside those of the description, as on WEGA.
 *
 * The builder (host/tools/mkmachine.py) writes DIR/kernel: the addresses of the symbols and the offsets of the members
 * the emulator writes (measured with the kernel's compiler: kernel_layout.json), and the clicks of the user blocks of
 * the live processes. Lines: "sym NAME ADDR", "struct NAME SIZE", "member NAME OFF SIZE", "live CLICK CLICKS".
 *
 * A process takes the first free entry (p_stat 0; under an exclusive lock on the image) when it starts and in the child
 * of a fork, writes its command and arguments at exec, and frees the entry at exit (no zombie entries: the parent's wait
 * of the kernel is not modelled). The entry: SRUN (SSLEEP with p_wchan its own entry while it waits), SLOAD, nice 20,
 * the guest's numbers (pid, ppid as the guest sees them, 1 for the first process of a step; the process group: its own for the first process of a step,
 * else its parent's), the effective uid, p_addr the user block (CLICK + entry * CLICKS); the user block: u_comm (the
 * last name of the path exec'd), the console as the controlling terminal with "console", u_start the clock at the
 * start, u_utime the instructions done (HZ 60 ticks of IPS instructions each second: a fixed speed, not the host's
 * clock), u_procp, the ids; the arguments at the end of the image as ps -f looks for them. u_utime is brought up to date
 * at fork, exec, wait and before the process reads /dev/kmem or /dev/mem itself. Without a kernel file: nothing. */
#include "wega.h"

#define IPS 500000L		/* the instructions of a second (a guess of the Z8001's speed at 4 MHz; to confirm) */
#define HZ 60

Z8K *ktab_cpu;
static int kt_on = -1, kt_fd = -1, kt_slot = -1, kt_pgrp, kt_first;
static long s_proc, s_nproc, s_sio, s_info, live_click, live_size;
static int z_proc, z_user, z_tty;
static struct { const char *name; int off, size; } mem[] = {
	{ "p_stat", 0, 0 }, { "p_flag", 0, 0 }, { "p_pri", 0, 0 }, { "p_nice", 0, 0 }, { "p_uid", 0, 0 }, { "p_pgrp", 0, 0 },
	{ "p_pid", 0, 0 }, { "p_ppid", 0, 0 }, { "p_addr", 0, 0 }, { "p_size", 0, 0 }, { "p_wchan", 0, 0 }, { "u_comm", 0, 0 },
	{ "u_ttyd", 0, 0 }, { "u_ttyp", 0, 0 }, { "u_start", 0, 0 }, { "u_utime", 0, 0 }, { "u_procp", 0, 0 }, { "u_uid", 0, 0 },
	{ "u_gid", 0, 0 }, { "u_ruid", 0, 0 }, { "u_rgid", 0, 0 }, { NULL, 0, 0 }
};
enum { K_STAT, K_FLAG, K_PRI, K_NICE, K_UID, K_PGRP, K_PID, K_PPID, K_ADDR, K_SIZE, K_WCHAN, U_COMM, U_TTYD, U_TTYP, U_START,
       U_UTIME, U_PROCP, U_UID, U_GID, U_RUID, U_RGID };

/* the image opened (again): a descriptor above the guest's, not inherited by an exec of the host, and an open file of
   its own: the lock (flock) of a forked child must not be the one it shares with its parent */
static int kt_open(void)
{
	const char *img = run_memory();
	int fd;
	if (kt_fd >= 0) close(kt_fd);
	kt_fd = -1;
	if (!img || (fd = open(img, O_RDWR)) < 0) return -1;
	kt_fd = fcntl(fd, F_DUPFD_CLOEXEC, 500);
	close(fd);
	return kt_fd;
}

static int kt_load(void)
{
	char f[1200], line[200], a[64], b[64];
	FILE *fp;
	int i;
	if (kt_on >= 0) return kt_on;
	kt_on = 0;
	for (i = 0; mem[i].name; i++) mem[i].off = -1;
	if (!run_memory() || !run_file("kernel", f, sizeof f) || !(fp = fopen(f, "r"))) return 0;
	while (fgets(line, sizeof line, fp)) {
		long v, w;
		if (sscanf(line, "sym %63s %li", a, &v) == 2) {
			if (!strcmp(a, "_proc")) s_proc = v;
			else if (!strcmp(a, "_Nproc")) s_nproc = v;
			else if (!strcmp(a, "_sio")) s_sio = v;
			else if (!strcmp(a, "_sysinfo")) s_info = v;
		} else if (sscanf(line, "struct %63s %li", a, &v) == 2) {
			if (!strcmp(a, "proc")) z_proc = v;
			else if (!strcmp(a, "user")) z_user = v;
			else if (!strcmp(a, "tty")) z_tty = v;
		} else if (sscanf(line, "member %63s %li %li", a, &v, &w) == 3) {
			for (i = 0; mem[i].name; i++)
				if (!strcmp(mem[i].name, a)) { mem[i].off = v; mem[i].size = w; }
		} else if (sscanf(line, "live %63s %63s", a, b) == 2) {
			live_click = strtol(a, NULL, 0);
			live_size = strtol(b, NULL, 0);
		}
	}
	fclose(fp);
	for (i = 0; mem[i].name; i++)
		if (mem[i].off < 0) return 0;
	if (!s_proc || !s_nproc || !z_proc || !z_user || !live_size) return 0;
	if (kt_open() < 0) return 0;
	kt_on = 1;
	return 1;
}

/* the file offset of the kernel address ka through the image's MMU table (no limit check: the kernel's own tables) */
static off_t kt_place(long ka)
{
	uint8_t d[4];
	unsigned seg = (ka >> 24) & 0x7f;
	if (seg > 63 || pread(kt_fd, d, 4, 256 + 4 * seg) != 4 || (d[3] & 0004)) return -1;
	return 1024 + ((off_t)(d[0] << 8 | d[1]) << 8) + (ka & 0xffff);
}

static void put(uint8_t *b, int m, unsigned long v)
{
	int i;
	for (i = mem[m].size - 1; i >= 0; i--, v >>= 8) b[mem[m].off + i] = v & 0xff;
}

static long kt_entry(int slot) { return s_proc + (long)slot * z_proc; }
static long kt_addr(int slot) { return live_click + (long)slot * live_size; }

static unsigned long kt_ticks(void) { return ktab_cpu ? (unsigned long)(ktab_cpu->icount * HZ / IPS) : 0; }

static void kt_lock(int on) { if (flock(kt_fd, on ? LOCK_EX : LOCK_UN) < 0) { /* a run without locks: best effort */ } }

/* the entry of this process: proc and user block written whole (stat: SRUN or SSLEEP) */
static void kt_write(int stat, const char *comm, char *const *argv)
{
	uint8_t p[256], *u;
	off_t pe;
	int i;
	if (kt_slot < 0 || z_proc > (int)sizeof p || (pe = kt_place(kt_entry(kt_slot))) < 0) return;
	memset(p, 0, sizeof p);
	put(p, K_STAT, stat);
	put(p, K_FLAG, 1);		/* SLOAD */
	put(p, K_NICE, 20);		/* NZERO */
	put(p, K_UID, um_on ? um_euid : (int)geteuid());
	put(p, K_PGRP, kt_pgrp);
	put(p, K_PID, gpid(getpid()));
	put(p, K_PPID, kt_first ? 1 : gpid(getppid()));	/* the first of a step: started by no guest process, init's */
	put(p, K_ADDR, kt_addr(kt_slot));
	put(p, K_SIZE, live_size);
	if (stat == 1) put(p, K_WCHAN, kt_entry(kt_slot));
	if (pwrite(kt_fd, p, z_proc, pe) != z_proc) return;
	if (!comm) {		/* the state only: the time of the user block */
		uint8_t t[8];
		memset(t, 0, sizeof t);
		for (i = mem[U_UTIME].size - 1; i >= 0; i--) t[i] = (kt_ticks() >> (8 * (mem[U_UTIME].size - 1 - i))) & 0xff;
		if (pwrite(kt_fd, t, mem[U_UTIME].size, 1024 + (kt_addr(kt_slot) << 8) + mem[U_UTIME].off) < 0) { /* nothing */ }
		return;
	}
	if (!(u = calloc(1, live_size << 8))) return;
	snprintf((char *)u + mem[U_COMM].off, mem[U_COMM].size, "%s", comm);
	if (console_on() && s_sio && z_tty) {
		int e = console_ent();
		if (e >= 0) {
			put(u, U_TTYD, devent[e].major << 8 | devent[e].minor);
			put(u, U_TTYP, s_sio + (long)devent[e].minor * z_tty);
		}
	}
	put(u, U_START, (unsigned long)guest_time());
	put(u, U_UTIME, kt_ticks());
	put(u, U_PROCP, kt_entry(kt_slot));
	put(u, U_UID, um_on ? um_euid : (int)geteuid());
	put(u, U_GID, um_on ? um_egid : (int)getegid());
	put(u, U_RUID, um_on ? um_ruid : (int)getuid());
	put(u, U_RGID, um_on ? um_rgid : (int)getgid());
	if (argv && live_size >= 2) {	/* the arguments: a zero word, the words, a NUL and E= at the end of the last block */
		uint8_t *blk = u + (live_size << 8) - 512, body[512];
		int n = 0, at;
		for (i = 0; argv[i] && n < 400; i++) {
			int l = strlen(argv[i]);
			if (n + l + 1 > 400) break;
			memcpy(body + n, argv[i], l + 1);
			n += l + 1;
		}
		memcpy(body + n, "E=", 2);
		n += 2;
		while (n < 16 || n & 3) body[n++] = 'x';
		at = (508 - n) & ~3;
		memcpy(blk + at, body, n);
	}
	if (pwrite(kt_fd, u, live_size << 8, 1024 + (kt_addr(kt_slot) << 8)) < 0) { /* nothing */ }
	free(u);
}

/* DIR/ktab: a byte per entry of the table, 1 for an entry of a live process (not one of the description) */
static void kt_mark(int slot, int on)
{
	char f[1200];
	uint8_t b = on;
	int fd;
	if (!run_file("ktab", f, sizeof f) || (fd = open(f, O_RDWR | O_CREAT, 0644)) < 0) return;
	if (pwrite(fd, &b, 1, slot) != 1) { /* nothing */ }
	close(fd);
}

/* what a reader of the table sees (drv_mm.c): the entries of the description, its own and its ancestors'; the entries of
   the other live processes read as zeros. Those run beside the reader (the stages of a pipe): whether one of them is in
   the table when the reader looks depends on the host's timing, not on the guest (the corpora must not depend on it;
   to confirm by the owner). p0: the file offset of the table, its entry size and count; hide: 1 per entry hidden */
int ktab_view(off_t *p0, int *size, int *count, uint8_t *hide, int max)
{
	char f[1200];
	uint8_t n[2], live[256], *t;
	off_t o;
	int np, i, fd, g, changed;
	unsigned char anc[256];
	if (kt_on <= 0 || (o = kt_place(s_proc)) < 0) return 0;
	if (kt_place(s_nproc) < 0 || pread(kt_fd, n, 2, kt_place(s_nproc)) != 2) return 0;
	np = n[0] << 8 | n[1];
	if (np > max) np = max;
	if (np > 256) np = 256;
	memset(live, 0, sizeof live);
	if (run_file("ktab", f, sizeof f) && (fd = open(f, O_RDONLY)) >= 0) {
		if (read(fd, live, np) < 0) { /* none */ }
		close(fd);
	}
	if (!(t = malloc((size_t)np * z_proc))) return 0;
	if (pread(kt_fd, t, (size_t)np * z_proc, o) != (ssize_t)np * z_proc) { free(t); return 0; }
#define PID(i) (t[(i) * z_proc + mem[K_PID].off] << 8 | t[(i) * z_proc + mem[K_PID].off + 1])
#define PPID(i) (t[(i) * z_proc + mem[K_PPID].off] << 8 | t[(i) * z_proc + mem[K_PPID].off + 1])
	memset(anc, 0, sizeof anc);
	g = gpid(getpid());
	for (i = 0; i < np; i++)
		if (live[i] && PID(i) == g) anc[i] = 1;
	do {	/* the parents of what is marked, up the chain */
		int j;
		changed = 0;
		for (i = 0; i < np; i++)
			if (anc[i])
				for (j = 0; j < np; j++)
					if (live[j] && !anc[j] && PID(j) == PPID(i)) { anc[j] = 1; changed = 1; }
	} while (changed);
#undef PID
#undef PPID
	for (i = 0; i < np; i++) hide[i] = live[i] && !anc[i];
	free(t);
	*p0 = o;
	*size = z_proc;
	*count = np;
	return 1;
}

/* a free entry for this process (the first p_stat 0 below _Nproc), its entry written */
static void kt_take(const char *comm, char *const *argv)
{
	uint8_t n[2], st;
	off_t o;
	int i, np;
	if ((o = kt_place(s_nproc)) < 0 || pread(kt_fd, n, 2, o) != 2) return;
	np = n[0] << 8 | n[1];
	for (i = 0; i < np; i++) {
		if ((o = kt_place(kt_entry(i))) < 0 || pread(kt_fd, &st, 1, o + mem[K_STAT].off) != 1) return;
		if (st == 0) break;
	}
	if (i >= np) return;	/* the table is full: no entry (the kernel's fork fails; here the process runs on) */
	kt_slot = i;
	kt_mark(i, 1);	/* before the entry is written: a reader must not see an entry that is not marked as live yet */
	kt_write(3, comm, argv);
}

static const char *base(const char *p) { const char *q = strrchr(p, '/'); return q ? q + 1 : p; }

static char kt_comm[16];
static char **kt_argv;

/* the first process of a step: its own process group */
static void kt_args(char *const *argv)
{
	int i, n;
	if (kt_argv) { for (i = 0; kt_argv[i]; i++) free(kt_argv[i]); free(kt_argv); }
	for (n = 0; argv && argv[n]; n++) ;
	kt_argv = calloc(n + 1, sizeof *kt_argv);
	for (i = 0; kt_argv && i < n; i++) kt_argv[i] = strdup(argv[i]);
}

void ktab_exit(void);
static void info_flush(void);
static long info[KI_N];
static unsigned long info_ticks;

void ktab_start(const char *path, char *const *argv)
{
	if (!kt_load()) return;
	atexit(ktab_exit);
	kt_pgrp = gpid(getpid());
	kt_first = 1;
	snprintf(kt_comm, sizeof kt_comm, "%s", base(path));
	kt_args(argv);
	kt_lock(1);
	kt_take(kt_comm, kt_argv);
	kt_lock(0);
}

/* the child of a fork: an entry of its own, the parent's command; the process group stays */
void ktab_fork(void)
{
	if (kt_on <= 0) return;
	kt_slot = -1;
	kt_first = 0;
	memset(info, 0, sizeof info);	/* the parent adds them */
	info_ticks = kt_ticks();
	if (kt_open() < 0) { kt_on = 0; return; }
	kt_lock(1);
	kt_take(kt_comm, kt_argv);
	kt_lock(0);
}

void ktab_exec(const char *path, char *const *argv)
{
	if (kt_on <= 0) return;
	snprintf(kt_comm, sizeof kt_comm, "%s", base(path));
	kt_args(argv);
	kt_lock(1);
	kt_write(3, kt_comm, kt_argv);
	kt_lock(0);
}

/* waiting (wait: 1) or running again (0); the time brought up to date */
void ktab_wait(int waiting)
{
	if (kt_on <= 0) return;
	kt_lock(1);
	info_flush();
	kt_write(waiting ? 1 : 3, NULL, NULL);
	kt_lock(0);
}

/* setpgrp: the process leads a group of its own */
void ktab_pgrp(int g) { kt_pgrp = g; ktab_wait(0); }
int ktab_getpgrp(void) { return kt_pgrp ? kt_pgrp : gpid(getpgrp()); }

/* The counters of the kernel (_sysinfo): each process counts its own and adds them to the memory of the machine when it looks there itself,
   waits or ends: a reader (timex) sees those of its children that have ended. Counted: the system calls, the bytes read and
   written, the blocks of files (logical reads and writes; all in the cache: no block reads and writes), the names searched with an
   i-node and a directory block for each part, and the clock ticks of the instructions done as user time. The rest stays as it was. */

void ktab_count(int what, long n) { info[what] += n; }

static void info_flush(void)	/* under the lock */
{
	uint8_t b[4 * KI_N];
	unsigned long t = kt_ticks();
	off_t o;
	int i, any = 0;
	info[KI_USER] += t >= info_ticks ? t - info_ticks : t;
	info_ticks = t;
	for (i = 0; i < KI_N; i++) any |= info[i] != 0;
	if (!any || !s_info || (o = kt_place(s_info)) < 0 || pread(kt_fd, b, sizeof b, o) != sizeof b) return;
	for (i = 0; i < KI_N; i++) {
		uint32_t v = ((uint32_t)b[4 * i] << 24 | b[4 * i + 1] << 16 | b[4 * i + 2] << 8 | b[4 * i + 3]) + (uint32_t)info[i];
		b[4 * i] = v >> 24; b[4 * i + 1] = v >> 16; b[4 * i + 2] = v >> 8; b[4 * i + 3] = v;
	}
	if (pwrite(kt_fd, b, sizeof b, o) < 0) { /* nothing */ }
	memset(info, 0, sizeof info);
}

/* before a read of /dev/kmem or /dev/mem by this process: its own time up to date */
void ktab_sync(void) { ktab_wait(0); }

void ktab_exit(void)
{
	uint8_t z[256];
	off_t pe;
	if (kt_on <= 0 || kt_slot < 0 || (pe = kt_place(kt_entry(kt_slot))) < 0) return;
	memset(z, 0, sizeof z);
	kt_lock(1);
	info_flush();
	if (pwrite(kt_fd, z, z_proc, pe) < 0) { /* nothing */ }
	kt_mark(kt_slot, 0);
	kt_lock(0);
	kt_slot = -1;
}
