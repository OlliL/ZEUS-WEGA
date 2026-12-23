/* proc.c - process numbers and the children of a process (split from wega.c, increment 162 step 0a) */
#include "wega.h"

static int gpid_host(pid_t pid);
static void pid_file(const char *f, const char *b, int n);

static int gpid_host(pid_t pid) { return pid <= 0 ? (int)pid : (int)((pid - 1) % GPIDMAX) + 1; }

/*
 * "pids" of the machine, the directory pids of the run (the corpus runner gives each step a new, empty one): numbers of the
 * guest's own, the same in every run: the first process of a step is 100, a child's number is made of its parent's number and
 * the count of the parent's forks (pid_child; not a counter all processes share: which one forks first is the host's timing), a
 * number in use is passed over. hPID holds the guest number of a host process, gNUM the host pid of a guest number (kill), log
 * the forks and execs. passwd makes its salt of the pid: without this adduser could not be compared.
 */
const char *piddir(void)
{
	static char d[PATH_MAX];
	static int done, on;
	if (!done) {	/* the machine of the run: "pids"; DIR/pids may be a link to the directory of a step: taken as it is now */
		char l[1100];
		done = 1;
		on = run_pids() && run_file("pids", l, sizeof l) && realpath(l, d) != NULL;
	}
	return on ? d : NULL;
}

/* the host pid of the guest number g in the directory d, when the process still lives; -1 */
static pid_t pid_live(const char *d, int g)
{
	char f[PATH_MAX + 32], b[16];
	int fd;
	ssize_t n;
	snprintf(f, sizeof f, "%s/g%d", d, g);
	if ((fd = open(f, O_RDONLY)) < 0) return -1;
	n = read(fd, b, sizeof b - 1);
	close(fd);
	if (n <= 0) return -1;
	b[n] = 0;
	return kill((pid_t)atol(b), 0) == 0 ? (pid_t)atol(b) : -1;
}

/* a process of an earlier step that runs on (a daemon): the runner names the directories of the steps pids.0, pids.1, ... */
static pid_t pid_earlier(int g)
{
	char d[PATH_MAX];
	const char *dot = strrchr(piddir(), '.');
	pid_t p;
	int k;
	if (!dot || strspn(dot + 1, "0123456789") != strlen(dot + 1) || !dot[1]) return -1;
	for (k = atoi(dot + 1) - 1; k >= 0; k--) {
		snprintf(d, sizeof d, "%.*s.%d", (int)(dot - piddir()), piddir(), k);
		if ((p = pid_live(d, g)) > 0) return p;
	}
	return -1;
}

int my_g, fork_k;	/* the guest number of this process (0: not known yet) and how many times it has forked */

/* The number of a child is made of the parent's number and the count of its forks, not of a counter that all processes share: which
   process forks first is a matter of timing, the path in the tree of forks is not. A number in use (the file DIR/gNUM exists) is
   passed over to the next; collisions of two paths are rare (the numbers go from 100 to GPIDMAX). */
int pid_child(int parent, int k)
{
	char f[1100];
	int fd, g = 100 + (int)(((unsigned)parent * 2654435761u + (unsigned)k * 40503u + 17u) >> 8) % (GPIDMAX - 99);
	for (;;) {
		snprintf(f, sizeof f, "%s/g%d", piddir(), g);
		if ((fd = open(f, O_WRONLY | O_CREAT | O_EXCL, 0600)) >= 0) {
			close(fd);
			if (pid_earlier(g) < 0) return g;
		}
		if (++g > GPIDMAX) g = 100;
	}
}

static void pid_file(const char *f, const char *b, int n)	/* made whole at once (rename): a reader never sees a half written number */
{
	char t[1200];
	int fd;
	snprintf(t, sizeof t, "%s.%ld", f, (long)getpid());
	if ((fd = open(t, O_WRONLY | O_CREAT | O_TRUNC, 0600)) < 0) return;
	if (write(fd, b, n) < 0) {}
	close(fd);
	rename(t, f);
}

void pid_set(pid_t host, int g)
{
	char f[1100], b[16];
	int n;
	snprintf(f, sizeof f, "%s/h%ld", piddir(), (long)host);
	n = snprintf(b, sizeof b, "%d", g);
	pid_file(f, b, n);
	snprintf(f, sizeof f, "%s/g%d", piddir(), g);
	n = snprintf(b, sizeof b, "%ld", (long)host);
	pid_file(f, b, n);
}

void pidlog(const char *fmt, ...)	/* DIR/log: what the guest's processes did, one line each (to see why numbers differ) */
{
	char f[1100], line[300];
	int fd, n;
	va_list ap;
	if (!piddir()) return;
	va_start(ap, fmt);
	n = vsnprintf(line, sizeof line - 2, fmt, ap);
	va_end(ap);
	line[n++] = '\n';
	snprintf(f, sizeof f, "%s/log", piddir());
	if ((fd = open(f, O_WRONLY | O_CREAT | O_APPEND, 0600)) >= 0) { if (write(fd, line, n) < 0) {} close(fd); }
}

int gpid(pid_t pid)
{
	char f[1100], b[16];
	int fd, g;
	ssize_t n;
	if (pid <= 0 || !piddir()) return gpid_host(pid);
	if (pid == getpid() && my_g) return my_g;
	snprintf(f, sizeof f, "%s/h%ld", piddir(), (long)pid);
	if ((fd = open(f, O_RDONLY)) >= 0) {
		n = read(fd, b, sizeof b - 1);
		close(fd);
		if (n > 0) { b[n] = 0; return atoi(b); }
	}
	if (pid == getpid()) {	/* this process, not told of yet: the first one of the step */
		if (!my_g) { my_g = 100; fork_k = 0; }
		pid_set(pid, my_g);
		return my_g;
	}
	/* an unknown process, not forked by the guest (the parent of an orphan is the systemd of the user): a number of its own, but
	   gNUM stays empty: no kill of the guest or of a case (kill -9 of every gNUM) may reach a process of the host */
	g = pid_child(1, (int)(pid & 0xFFFF));
	n = snprintf(b, sizeof b, "%d", g);
	pid_file(f, b, n);
	return g;
}
/*
 * The process groups that setpgrp makes (with "pids"): DIR/rGROUP.NUM for every process of one; the others are in the group the step began
 * with, which is that of the host.
 */
void pid_setgroup(int old, int g)	/* this process is in the group g now, before in old (0: the first one, or none of its own) */
{
	char f[1100];
	int fd;
	if (!piddir()) return;
	if (old) {
		snprintf(f, sizeof f, "%s/r%d.%d", piddir(), old, gpid(getpid()));
		unlink(f);
	}
	snprintf(f, sizeof f, "%s/r%d.%d", piddir(), g, gpid(getpid()));
	if ((fd = open(f, O_WRONLY | O_CREAT, 0600)) >= 0) close(fd);
}

int pid_group(int g, int sig)	/* the host signal sig to the group g: 0 or an errno; -2: no numbers of the guest */
{
	DIR *d;
	struct dirent *de;
	int a, b, n = 0, me = 0;
	pid_t p;
	if (!piddir() || !(d = opendir(piddir()))) return -2;
	while ((de = readdir(d))) {
		if (sscanf(de->d_name, "r%d.%d", &a, &b) != 2 || a != g || (p = pid_live(piddir(), b)) <= 0) continue;
		n++;
		if (p == getpid()) me = 1;	/* itself last */
		else kill(p, sig);
	}
	closedir(d);
	if (me) kill(getpid(), sig);
	if (n) return 0;
	if (g != 100) return ESRCH;
	return kill(0, sig) < 0 ? errno : 0;	/* the group of the step */
}

pid_t kids[NKIDS];	/* the children forked by this process and not yet waited for */
void kidadd(pid_t pid) { for (int i = 0; i < NKIDS; i++) if (kids[i] == 0) { kids[i] = pid; return; } }
void kiddel(pid_t pid) { for (int i = 0; i < NKIDS; i++) if (kids[i] == pid) kids[i] = 0; }
pid_t hostpid(int g)
{
	if (g <= 0) return g;	/* a process group, all processes */
	if (piddir()) {		/* the numbers of pids: the host pid of the guest number, when it still lives */
		pid_t p = pid_live(piddir(), g);
		return p > 0 ? p : pid_earlier(g);
	}
	if (g == gpid(getpid())) return getpid();
	for (int i = 0; i < NKIDS; i++) if (kids[i] && g == gpid(kids[i])) return kids[i];
	/* the parent of an orphan is a process of the host in another session (the systemd of the user): never reached */
	if (g == gpid(getppid()) && getsid(getppid()) == getsid(0)) return getppid();
	{	/* another emulator of this session: the host pids g + k*GPIDMAX (host_exe: the same program, the same session) */
		char self[PATH_MAX], exe[PATH_MAX];
		ssize_t n = host_exe(0, self, sizeof self);
		pid_t sid = getsid(0);
		if (n > 0) {
			for (long h = g; h <= 4194304; h += GPIDMAX) {
				ssize_t m;
				if ((m = host_exe((pid_t)h, exe, sizeof exe)) <= 0) continue;
				if (strcmp(exe, self) == 0 && getsid((pid_t)h) == sid) return (pid_t)h;
			}
		}
	}
	return -1;
}
