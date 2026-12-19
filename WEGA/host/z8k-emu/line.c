/* line.c - a serial line of the sio (tty0, tty2 .. tty7) with a peer at its other end (increment 175, A5): the backend "line:CMD" of a
 * device, with the line discipline of tty.c.
 *
 * The peer is a host program (sh -c CMD, in the directory the step started in): what the guest sends on the line is its stdin, its stdout
 * what the guest receives (models/line.py: a script of a case, or the terminal of a second WEGA). It is started by the first open (DTR) and
 * gets the end of its input when the last process has closed the line (every last close hangs up; the kernel: with HUPCL, which
 * is set unless a program clears it), SIGHUP when a program sets the speed 0. CMD "none": nobody is there.
 *
 * The carrier as siok.c has it: a line is CLOCAL (the carrier is not looked at: without a peer a read waits for ever, what is
 * written is lost) unless its bit of the modem mask is set (the option "modem" of the device, mdmctl(2)); then the peer is the carrier: an
 * open without FNDELAY waits for it, its end is SIGHUP to the process group of the line, a read gives 0 and a write writes nothing. It is
 * seen when a process reads the line (the kernel: when it happens).
 *
 * The controlling terminal: the leader of a process group without one gets the line it opens; /dev/tty is it then. Its end is
 * SIGHUP to the group (exit of sys1.c; not when a signal ends it).
 *
 * In the run directory, N the minor: line.N.open (the guest's descriptors are opens of it, each with a shared lock: who gets the exclusive
 * one is the first), line.N.in and .out (FIFOs, new for every peer), line.N.peer (locked by the peer, its pid), tty.N (tty.c). */
#include "wega.h"

#define NLINE 8

static int fdline[256];		/* per guest fd: 1 + its line */
static int hin[NLINE], hout[NLINE];	/* 1 + the host fds of the line in this process, while it has it open */
static int ctty = -1;		/* the line that is the controlling terminal of this process */
static char startdir[PATH_MAX], emu[PATH_MAX];

void line_start(const char *argv0)
{
	ssize_t n;
	if (!getcwd(startdir, sizeof startdir)) *startdir = 0;
	if ((n = readlink("/proc/self/exe", emu, sizeof emu - 1)) > 0) emu[n] = 0;
	else if (!strchr(argv0, '/') || !realpath(argv0, emu)) snprintf(emu, sizeof emu, "%s", argv0);
}

static const char *lfile(int l, const char *what, char *b, size_t n)
{
	char nm[32];
	snprintf(nm, sizeof nm, "line.%d.%s", l, what);
	return run_file(nm, b, n);
}

static int high(int fd)		/* above the guest's numbers, not for a host program */
{
	int h;
	if (fd < 0) return -1;
	h = fcntl(fd, F_DUPFD_CLOEXEC, 500);
	close(fd);
	return h;
}

static int peer_start(int l, const char *cmd)	/* the FIFOs and the peer; 0 or -errno */
{
	char fi[1300], fo[1300], fp[1300], b[32];
	int lk, i, pin, pout;
	pid_t pid;
	lfile(l, "in", fi, sizeof fi); lfile(l, "out", fo, sizeof fo); lfile(l, "peer", fp, sizeof fp);
	if ((lk = high(open(fp, O_RDWR | O_CREAT, 0644))) < 0) return -EIO;
	for (i = 0; flock(lk, LOCK_EX | LOCK_NB) < 0 && i < 2000; i++) usleep(10000);	/* the one before has ended: its files are written */
	if (ftruncate(lk, 0) < 0) { /* the pid in it is dead */ }
	unlink(fi); unlink(fo);
	if (mkfifo(fi, 0600) < 0 || mkfifo(fo, 0600) < 0) { close(lk); return -EIO; }
	hin[l] = 1 + high(open(fi, O_RDONLY | O_NONBLOCK));
	hout[l] = 1 + high(open(fo, O_RDWR | O_NONBLOCK));
	if (!strcmp(cmd, "none")) { close(lk); return 0; }
	pin = high(open(fo, O_RDONLY | O_NONBLOCK));
	pout = high(open(fi, O_WRONLY));
	if (pin < 0 || pout < 0) { close(lk); return -EIO; }
	fcntl(pin, F_SETFL, 0);
	pid = fork();
	if (pid == 0) {
		sigset_t none;
		if (fork() != 0) _exit(0);	/* a grandchild: the guest's wait never sees it */
		setsid();
		for (i = 1; i < 32; i++) signal(i, SIG_DFL);
		sigemptyset(&none);
		sigprocmask(SIG_SETMASK, &none, NULL);
		alarm(0);
		run_alive_peer();	/* the runner waits for it as for a process of the guest */
		i = snprintf(b, sizeof b, "%ld\n", (long)getpid());
		if (write(lk, b, i) < 0) { /* no SIGHUP for it */ }
		dup2(pin, 0);
		dup2(pout, 1);
		fcntl(lk, F_SETFD, 0);
		for (i = 3; i < 500; i++) close(i);
		if (*startdir && chdir(startdir) < 0) { /* where it is */ }
		setenv("Z8K_EMU", emu, 1);
		setenv("Z8K_ROOT", realroot(), 1);
		execl("/bin/sh", "sh", "-c", cmd, (char *)0);
		_exit(127);
	}
	if (pid > 0) while (waitpid(pid, NULL, 0) < 0 && errno == EINTR) ;
	close(pin); close(pout); close(lk);
	return pid < 0 ? -EAGAIN : 0;
}

/* DTR dropped: the peer is told */
void line_drop(int l)
{
	char fp[1300], b[32];
	int fd = open(lfile(l, "peer", fp, sizeof fp), O_RDWR), n;
	if (fd < 0) return;
	if (flock(fd, LOCK_EX | LOCK_NB) < 0) {	/* it lives; its pid may not be written yet */
		for (n = 0; n < 200; n++) {
			ssize_t k = pread(fd, b, sizeof b - 1, 0);
			if (k > 0) { b[k] = 0; kill(-(pid_t)atol(b), SIGHUP); break; }
			usleep(10000);
		}
	}
	close(fd);
}

/* the peer has ended and all it sent is read. Its lock tells it: poll gives no POLLHUP on a FIFO opened after its last writer has gone */
static int line_gone(int l)
{
	struct pollfd p = { hin[l] - 1, POLLIN, 0 };
	char fp[1300];
	int fd = open(lfile(l, "peer", fp, sizeof fp), O_RDWR), r;
	if (fd < 0) return 1;
	r = flock(fd, LOCK_EX | LOCK_NB) == 0;
	close(fd);
	return r && !(poll(&p, 1, 0) > 0 && (p.revents & POLLIN));
}

static int leader(void) { int g = kc_pgrp(); return g ? g == gpid(getpid()) : getpgrp() == getpid(); }

int line_open(int l, const char *cmd, int mode)	/* the guest's fd or -errno */
{
	char f[1300];
	int fd, k = 0, first;
	if (l < 0 || l >= NLINE || !lfile(l, "open", f, sizeof f)) return -ENXIO;
	if ((fd = open(f, O_RDWR | O_CREAT, 0644)) < 0) return -errno;
	close(fd);
	fd = open(f, (mode & 3) | (mode & 04 ? O_NONBLOCK : 0));
	if (fd < 0) return -errno;
	if (fd >= 256) { close(fd); return -EMFILE; }
	tty_lock(l);
	first = flock(fd, LOCK_EX | LOCK_NB) == 0;
	if (first) {
		if (hin[l]) { close(hin[l] - 1); close(hout[l] - 1); hin[l] = hout[l] = 0; }
		k = peer_start(l, cmd);
		tty_first();
	}
	flock(fd, LOCK_SH);
	if (!k && !hin[l]) {
		hin[l] = 1 + high(open(lfile(l, "in", f, sizeof f), O_RDONLY | O_NONBLOCK));
		hout[l] = 1 + high(open(lfile(l, "out", f, sizeof f), O_RDWR | O_NONBLOCK));
	}
	if (!k && (!hin[l] || !hout[l])) k = -EIO;
	if (!k) {
		fdline[fd] = l + 1;
		tty_carrier(!line_gone(l));
		k = tty_opened(0);
	}
	tty_unlock();
	while (k == 1) {	/* no carrier: FNDELAY does not wait for it */
		if (mode & 04) { k = 0; break; }
		if (poll(NULL, 0, 50) < 0 || sig_any) k = -EINTR;
	}
	if (k == 0 && ctty < 0 && !(console_on() && !kc_pgrp()) && leader()) {
		tty_lock(l);
		if (getpgrp() != getpid()) setpgid(0, 0);
		if (tty_opened(getpgrp()) == 2) ctty = l;
		tty_unlock();
	}
	if (k < 0) { line_close(fd); close(fd); return k; }
	return fd;
}

int line_of(int fd) { return fd >= 0 && fd < 256 ? fdline[fd] - 1 : -1; }	/* -1: no line */

int line_fd(int l, int wr) { return (wr ? hout[l] : hin[l]) - 1; }

int line_ctty(void) { return ctty; }

void line_newpgrp(void) { ctty = -1; }	/* setpgrp */

void line_dup(int from, int to)
{
	if (to >= 0 && to < 256) fdline[to] = from >= 0 && from < 256 ? fdline[from] : 0;
}

void line_close(int fd)
{
	int l = line_of(fd), i;
	if (l < 0) return;
	fdline[fd] = 0;
	for (i = 0; i < 256; i++) if (fdline[i] == l + 1) return;
	if (hin[l]) close(hin[l] - 1);
	if (hout[l]) close(hout[l] - 1);
	hin[l] = hout[l] = 0;
}

void line_exit(void)	/* the leader of the group of the line ends */
{
	if (ctty < 0 || !leader()) return;
	tty_lock(ctty);
	tty_release();
	tty_unlock();
	signal(SIGHUP, SIG_IGN);
	kill(0, SIGHUP);
}

/* a character that has come: 1; -1000 none in ms (-1: no limit); -2000 no carrier; -errno */
int line_key(int l, int ms, uint8_t *ch)
{
	struct timespec a, b;
	int gone = 0;
	clock_gettime(CLOCK_MONOTONIC, &a);
	for (;;) {
		struct pollfd p = { line_fd(l, 0), POLLIN, 0 };
		int left = 100, n;
		if (sig_any) return -EINTR;
		if (ms >= 0) {
			clock_gettime(CLOCK_MONOTONIC, &b);
			left = ms - (int)((b.tv_sec - a.tv_sec) * 1000 + (b.tv_nsec - a.tv_nsec) / 1000000);
			if (left < 0) left = 0;
			if (left > 100) left = 100;
		}
		n = poll(&p, gone ? 0 : 1, left);
		if (n < 0) return -EINTR;
		if (n > 0) {
			n = read(p.fd, ch, 1);
			if (n == 1) return 1;
			if (n < 0 && errno == EINTR) return -EINTR;
			if (n == 0) {
			over:
				gone = 1;
				if (!tty_gone(l)) continue;	/* CLOCAL: nothing comes any more */
				return -2000;
			}
			continue;	/* another process was faster */
		}
		if (!gone && line_gone(l)) goto over;
		if (tty_dropped(l)) return -2000;	/* another process has hung up */
		if (ms >= 0 && left < 100) return -1000;
	}
}

void line_send(int l, const uint8_t *b, int n)
{
	while (n > 0) {
		int k = write(line_fd(l, 1), b, n);
		if (k > 0) { b += k; n -= k; continue; }
		if (k < 0 && errno != EINTR && errno != EAGAIN) return;
		if (line_gone(l)) return;	/* nobody takes it */
		if (errno == EAGAIN) {
			struct pollfd p = { line_fd(l, 1), POLLOUT, 0 };
			poll(&p, 1, 100);
		}
	}
}
