/* run.c - the machine of a run (increment 162 step 1): Z8K_MACHINE=DIR, the run directory that every process of a run shares.
 *
 * DIR/machine describes the machine, one line each (a # starts a comment):
 *   user UID GID     the guest runs as this WEGA user (the user model, user.c)
 *   time SECONDS     the clock of the guest stands at SECONDS since 1970
 *   console          fds 0, 1, 2 are the console of the minimal terminal (dev.c)
 *   console keep     the settings of the console belong to the run: DIR/console holds them for every process
 *   pace SLEEP [ALARM]  a pause goes by SLEEP times as fast, another alarm ALARM times (sig.c)
 *   pids             the process numbers are the same in every run: DIR/pids (proc.c; the runner makes it new per step)
 *   mount DEV DIR    the file system of the block device DEV (a name of the machine's /dev) is mounted on the guest
 *                    directory DIR when the machine starts (the device of every file below DIR, st_dev); without a mount
 *                    line the mounts of WEGA (/etc/rc, the names of its /dev): md2 /, md0 /usr, md3 /tmp. The tree of
 *                    such a directory is the host's (ROOT, the guest /tmp), not the bytes of the device.
 *   memory FILE      the memory of the machine: FILE (a path of the host, relative to DIR) in the format of a WEGA crash
 *                    dump (the kernel's MMU table in the first 1024 bytes, the descriptors at 256; the physical memory
 *                    from 1024): /dev/mem and /dev/kmem read and write it (drv_mm.c)
 *   device NAME BACKEND [excl] [console]
 *                    the device of the name NAME of /dev gets the backend (backend.c: image:FILE, host:PATH, proc:CMD,
 *                    console; FILE relative to DIR); excl: one open at a time; console: only with the console
 *   tape DRIVE FILE [size=BYTES]
 *                    a tape in a drive of ZEUS (ct0 .. ct3, mt0 .. mt7; drv_tape.c): a SIMH .tap; size: the bytes of a track
 * The /dev of the machine is that of the system of the root (devtab.wega, devtab.zeus, built in: devtab_gen.c); a device without a backend: ENXIO, except
 * null (always there), the console and /dev/tty (with "console": the minimal terminal) and the disks (drv_md.c).
 * The other files of DIR are the state of the run:
 *   devfs/           the machine's /dev as the guest sees it (dev.c: made by the first process)
 *   mounts, mounts.N the file systems mounted by the guest (mount.c)
 *   owners           the owners of the files (user.c)
 *   console          the console settings (with "console keep")
 *   kill.log         the signals to numbers that no guest process has (the processes of a process table model)
 *   pids/            the process numbers (with "pids"; may be a link to a directory per step, resolved at the start)
 *   alive            every process of the run holds a shared lock (flock) on it for its life time and has written its host
 *                    pid to it: the runner waits for the exclusive lock (the processes a program left running in the
 *                    background, uucp's uucico) before it reads the result; a fork inherits the lock
 * Without Z8K_MACHINE: no user model, the host's clock, no console, the host's /dev, nothing kept between processes. */
#define NRDEV 64
#include "wega.h"

static int loaded, have;
static char rdir[1100];
static int r_user, r_uid, r_gid, r_time, r_console, r_keep, r_tty, r_pids, r_seg0;
static int r_pace[2] = { 1, 1 };
static long r_secs;
static int r_nmount;
static char r_memory[1200];
static char r_mdev[8][64], r_mdir[8][64];
static int r_ndev;
static char r_dname[NRDEV][64], r_dback[NRDEV][1200];

static struct { char a[256]; long x, y; } r_space[8], r_bad[32];
static int r_nspace, r_nbad;
static struct { char prog[64]; int call, nth, err; } r_fail[8];
static int r_nfail;
static int r_board[4];
static struct { char drive[8], file[1200]; long size; } r_tape[12];
static int r_ntape;

static void run_load(void)
{
	const char *e;
	char f[1200], line[1400], k[32], a[1100], b[1100];
	FILE *fp;
	if (loaded) return;
	loaded = 1;
	e = getenv("Z8K_MACHINE");
	if (!e || !*e) return;
	if (e[0] == '/') snprintf(rdir, sizeof rdir, "%s", e);
	else {
		char cwd[1024];
		if (!getcwd(cwd, sizeof cwd)) cwd[0] = 0;
		snprintf(rdir, sizeof rdir, "%s/%s", cwd, e);
	}
	have = 1;
	snprintf(f, sizeof f, "%s/machine", rdir);
	if (!(fp = fopen(f, "r"))) return;	/* a run directory without a description: the defaults */
	while (fgets(line, sizeof line, fp)) {
		char *h = strchr(line, '#');
		int n;
		if (h) *h = 0;
		n = sscanf(line, "%31s %1099s %1099s", k, a, b);
		if (n <= 0) continue;
		if (!strcmp(k, "user") && n == 3) { r_user = 1; r_uid = atoi(a); r_gid = atoi(b); }
		else if (!strcmp(k, "time") && n == 2) { r_time = 1; r_secs = strtol(a, NULL, 0); }
		else if (!strcmp(k, "pace") && n >= 2) {	/* pace SLEEP [ALARM] */
			r_pace[0] = atoi(a);
			r_pace[1] = n == 3 ? atoi(b) : 1;
			if (r_pace[0] < 1) r_pace[0] = 1;
			if (r_pace[1] < 1) r_pace[1] = 1;
		}
		else if (!strcmp(k, "console") && n == 1) r_console = 1;
		else if (!strcmp(k, "console") && n == 2 && !strcmp(a, "keep")) { r_console = 1; r_keep = 1; }
		else if (!strcmp(k, "console") && n == 2 && !strcmp(a, "tty")) { r_console = 1; r_tty = 1; }
		else if (!strcmp(k, "pids") && n == 1) r_pids = 1;
		else if (!strcmp(k, "segment0") && n == 1) r_seg0 = 1;
		else if (!strcmp(k, "memory") && n >= 2) {	/* the rest of the line: a path may hold blanks */
			char *q, *t;
			int off = 0;
			sscanf(line, "%*s %n", &off);
			q = line + off;
			for (t = q + strlen(q); t > q && (t[-1] == '\n' || t[-1] == ' ' || t[-1] == '\t'); ) *--t = 0;
			if (q[0] == '/') snprintf(r_memory, sizeof r_memory, "%.1199s", q);
			else snprintf(r_memory, sizeof r_memory, "%.1000s/%.190s", rdir, q);
		}
		else if (!strcmp(k, "device") && n == 3 && r_ndev < NRDEV) {	/* device NAME BACKEND...: the rest of the line */
			char *q, *t;
			int off = 0;
			sscanf(line, "%*s %*s %n", &off);
			q = line + off;
			for (t = q + strlen(q); t > q && (t[-1] == '\n' || t[-1] == ' ' || t[-1] == '\t'); ) *--t = 0;
			snprintf(r_dname[r_ndev], sizeof r_dname[0], "%.63s", a);
			if (!strncmp(q, "image:", 6) && q[6] != '/')	/* a file of the run directory */
				snprintf(r_dback[r_ndev++], sizeof r_dback[0], "image:%.1000s/%.190s", rdir, q + 6);
			else
				snprintf(r_dback[r_ndev++], sizeof r_dback[0], "%.1199s", q);
		}
		else if (!strcmp(k, "space") && n == 3 && r_nspace < 8) {	/* space DIR BLOCKS [INODES] */
			long y = -1;
			sscanf(line, "%*s %*s %*s %ld", &y);
			snprintf(r_space[r_nspace].a, sizeof r_space[0].a, "%.255s", a);
			r_space[r_nspace].x = atol(b);
			r_space[r_nspace++].y = y;
		}
		else if (!strcmp(k, "bad") && n == 3 && r_nbad < 32) {	/* bad FILE BLOCK [write] */
			char w[16] = "";
			sscanf(line, "%*s %*s %*s %15s", w);
			snprintf(r_bad[r_nbad].a, sizeof r_bad[0].a, "%.255s", a);
			r_bad[r_nbad].x = atol(b);
			r_bad[r_nbad++].y = !strcmp(w, "write");
		}
		else if (!strcmp(k, "tape") && n == 3 && r_ntape < 12) {	/* tape ctN|mtN FILE [size=BYTES] */
			char w[32] = "";
			sscanf(line, "%*s %*s %*s %31s", w);
			snprintf(r_tape[r_ntape].drive, sizeof r_tape[0].drive, "%.7s", a);
			if (b[0] == '/') snprintf(r_tape[r_ntape].file, sizeof r_tape[0].file, "%.1099s", b);
			else snprintf(r_tape[r_ntape].file, sizeof r_tape[0].file, "%.1000s/%.190s", rdir, b);
			r_tape[r_ntape++].size = strncmp(w, "size=", 5) ? 0 : atol(w + 5);
		}
		else if (!strcmp(k, "board") && n >= 2)	/* board SWITCH [FLAGS [DRIVE [SPARE]]] */
			sscanf(line, "%*s %i %i %i %i", &r_board[0], &r_board[1], &r_board[2], &r_board[3]);
		else if (!strcmp(k, "fail") && n == 3 && r_nfail < 8) {	/* fail PROG CALL N [ERRNO] */
			static const struct { const char *s; int call, err; } nm[] = { { "fork", 2, 11 }, { "pipe", 42, 23 }, { "break", 17, 12 } };
			int nth = 0, er = 0, i, call = atoi(b);
			sscanf(line, "%*s %*s %*s %d %d", &nth, &er);
			for (i = 0; i < 3; i++) if (!strcmp(b, nm[i].s)) call = nm[i].call;
			for (i = 0; i < 3; i++) if (!er && call == nm[i].call) er = nm[i].err;
			if (call < 2 || call > 127 || nth < 1 || er < 1) {	/* not sysiret, not exit */
				fprintf(stderr, "z8k: %s: fail PROG CALL N [ERRNO]: %s", f, line);
				exit(126);
			}
			snprintf(r_fail[r_nfail].prog, sizeof r_fail[0].prog, "%.63s", a);
			r_fail[r_nfail].call = call;
			r_fail[r_nfail].nth = nth;
			r_fail[r_nfail++].err = er;
		}
		else if (!strcmp(k, "mount") && n == 3 && r_nmount < 8 && a[0] != '/' && b[0] == '/') {
			snprintf(r_mdev[r_nmount], sizeof r_mdev[0], "%.63s", a);
			snprintf(r_mdir[r_nmount++], sizeof r_mdir[0], "%.63s", b);
		}
		else {
			fprintf(stderr, "z8k: %s: unknown line: %s", f, line);
			exit(126);
		}
	}
	fclose(fp);
}

/* the process is part of the run: the shared lock on DIR/alive (a descriptor above the guest's: 500 and up, not
   inherited by a host program the emulator starts), its pid appended */
static int alive_fd = -1;

/* the pid of this process to DIR/alive (the runner kills what is still running when its time is up) */
void run_alive_pid(void)
{
	char b[32];
	int n;
	if (alive_fd < 0) return;
	n = snprintf(b, sizeof b, "%ld\n", (long)getpid());
	if (write(alive_fd, b, n) != n) { /* only for the runner's last resort */ }
}

/* the peer of a line (line.c), after its fork: the lock stays with the program it starts */
void run_alive_peer(void)
{
	if (alive_fd < 0) return;
	run_alive_pid();
	fcntl(alive_fd, F_SETFD, 0);
}

void run_alive(void)
{
	char f[1200];
	int fd, hi;
	run_load();
	if (!have) return;
	snprintf(f, sizeof f, "%s/alive", rdir);
	if ((fd = open(f, O_WRONLY | O_CREAT | O_APPEND, 0644)) < 0) return;
	hi = fcntl(fd, F_DUPFD_CLOEXEC, 500);
	close(fd);
	if (hi < 0) return;
	if (flock(hi, LOCK_SH) < 0) { close(hi); return; }
	alive_fd = hi;
	run_alive_pid();
}

/* DIR/name of the run (NULL without a run directory) */
const char *run_file(const char *name, char *buf, size_t n)
{
	run_load();
	if (!have) return NULL;
	snprintf(buf, n, "%s/%s", rdir, name);
	return buf;
}

const char *run_tape(const char *drive, long *size)
{
	int i;
	run_load();
	*size = 0;
	for (i = 0; i < r_ntape; i++)
		if (!strcmp(r_tape[i].drive, drive)) { *size = r_tape[i].size; return r_tape[i].file; }
	return NULL;
}

int run_user(int *uid, int *gid)
{
	run_load();
	if (!r_user) return 0;
	*uid = r_uid;
	*gid = r_gid;
	return 1;
}

int run_time(long *secs)
{
	run_load();
	if (!r_time) return 0;
	*secs = r_secs;
	return 1;
}

/* the i-th file system mounted when the machine starts: its device (a name of /dev) and directory; 0 behind the last */
int run_mount(int i, const char **dev, const char **dir)
{
	static const char *const wdev[] = { "md2", "md0", "md3" }, *const wdir[] = { "/", "/usr", "/tmp" };
	run_load();
	if (!r_nmount) {	/* the mounts of WEGA */
		if (i < 0 || i >= 3) return 0;
		*dev = wdev[i];
		*dir = wdir[i];
		return 1;
	}
	if (i < 0 || i >= r_nmount) return 0;
	*dev = r_mdev[i];
	*dir = r_mdir[i];
	return 1;
}

int run_space(int i, const char **dir, long *blocks, long *inodes)
{
	run_load();
	if (i < 0 || i >= r_nspace) return 0;
	*dir = r_space[i].a;
	*blocks = r_space[i].x;
	*inodes = r_space[i].y;
	return 1;
}

int run_bad(int i, const char **file, long *block, int *wr)
{
	run_load();
	if (i < 0 || i >= r_nbad) return 0;
	*file = r_bad[i].a;
	*block = r_bad[i].x;
	*wr = (int)r_bad[i].y;
	return 1;
}

int run_board(int i) { run_load(); return r_board[i]; }	/* the CPU board: 0 its switch, 1 its flags; 2 the type of the disk drives; 3 c_spare1 */

int run_fail(int i, const char **prog, int *call, int *nth, int *err)
{
	run_load();
	if (i < 0 || i >= r_nfail) return 0;
	*prog = r_fail[i].prog;
	*call = r_fail[i].call;
	*nth = r_fail[i].nth;
	*err = r_fail[i].err;
	return 1;
}

/* the memory image of the machine (NULL: none) */
const char *run_memory(void) { run_load(); return r_memory[0] ? r_memory : NULL; }

int run_console(void) { run_load(); return r_console; }
int run_tty(void) { run_load(); return r_tty; }	/* the console with its line discipline (tty.c) */
int run_console_keep(void) { run_load(); return r_keep; }
int run_pids(void) { run_load(); return r_pids; }
int run_segment0(void) { run_load(); return r_seg0; }	/* limit.c */
int run_pace(int alarms) { run_load(); return r_pace[alarms != 0]; }

/* the run has a machine (its /dev is WEGA's, not the host's) */
int run_active(void) { run_load(); return have; }

/* the i-th device line: the name and the backend with its options (excl, console at the end); 0 behind the last */
int run_device(int i, const char **name, const char **back)
{
	run_load();
	if (i < 0 || i >= r_ndev) return 0;
	*name = r_dname[i];
	*back = r_dback[i];
	return 1;
}
