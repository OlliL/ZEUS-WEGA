/* drv_lp.c - lp, the printer (src/wega/uts/dev/lp.c): /dev/lp (c 9 3) and /dev/rlp (c 9 67) are channel 3 of the sio. What is written goes
 * to the backend a case gives the device, always at its end (a printer has no beginning), as the driver sends it:
 *   minor bit 0x40 (rlp)   the bytes as they are
 *   else                   a page of lines, columns and an indent (SHOWLPR, SETLPR: struct lparms, default 66, 128, 0): CR before NL, a
 *                          form feed for the NL at the end of the page, blanks for tabs, what is right of the columns left out, until
 *                          the first ESC: from there as it is, to the last close (minor bit 0x20: not)
 *   the last close         ends that raw mode and gives a form feed, when something was written (lp: not at the top of a page)
 * The state (the parameters of the two printers, the places, the processes that have the device open) is the file lp of the run
 * directory: it holds for the later steps, as in the kernel. The other ioctls are those of the channel (tty.3, tty.c). A read: ENODEV. */
#include "wega.h"

typedef struct { int lines, cols, indent, curline, curcol, raw, indflg; } Prt;
typedef struct { Prt p[2]; int lpout, minor; pid_t pids[32]; } Lp;
#define START { .p = { { .lines = 66, .cols = 128 }, { .lines = 66, .cols = 128 } } }

static Lp s = START;
static int lockfd = -1, nopen;	/* the descriptors of this process */
static uint8_t out[8192];
static int nout, outfd;

static void lock(void)
{
	static const Lp first = START;
	char f[1300];
	Lp t;
	if (!run_file("lp", f, sizeof f) || (lockfd = open(f, O_RDWR | O_CREAT | O_CLOEXEC, 0644)) < 0) return;
	flock(lockfd, LOCK_EX);
	s = pread(lockfd, &t, sizeof t, 0) == sizeof t ? t : first;
}

static void unlock(void)
{
	if (lockfd < 0) return;
	if (pwrite(lockfd, &s, sizeof s, 0) < 0) { /* nothing */ }
	close(lockfd);
	lockfd = -1;
}

static int flush(void)
{
	int k = 0, n;
	while (k < nout) {
		if ((n = write(outfd, out + k, nout - k)) > 0) k += n;
		else if (n < 0 && errno != EINTR) { nout = 0; return -errno; }
	}
	nout = 0;
	return 0;
}

static void put(int c)
{
	if (nout == sizeof out) flush();
	out[nout++] = c;
}

static void lpoutput(int c, int dev)
{
	Prt *p = &s.p[dev & 0x80 ? 1 : 0];
	int n;
	if (dev & 0x40) { put(c); return; }
	if (c == 0x80) { p->raw = 0; return; }
	if (p->raw) { put(c); return; }
	if (!(dev & 0x20) && c == 033) p->raw = 1;
	if (c == '\n') {
		lpoutput('\r', dev);
		p->curline++;
		if (p->lines && p->curline >= p->lines) c = '\f';
	}
	if (c == '\f') {
		if (p->curline == 0 && p->curcol == 0) return;
		p->curline = 0;
		put(c);
		c = '\r';
	}
	if (c == '\r') { p->indflg = 0; p->curcol = 0; put(c); return; }
	if (c == '\t') {
		do lpoutput(' ', dev); while (p->curcol & 07);
		return;
	}
	if (c == '\b') {
		if (p->curcol) { p->curcol--; put(c); }
		return;
	}
	if (c == '\n' || c == 07) { put(c); return; }
	if (!p->indflg) {
		p->indflg++;
		for (n = p->indent; n > 0; n--) put(' ');
	}
	p->curcol++;
	if (p->cols == 0 || p->curcol <= p->cols + p->indent) put(c);
}

static int others(void)		/* other processes that have it open; the dead ones go */
{
	int i, n = 0;
	for (i = 0; i < 32; i++) {
		if (!s.pids[i]) continue;
		if (s.pids[i] == getpid() || kill(s.pids[i], 0) < 0) s.pids[i] = 0;
		else n++;
	}
	return n;
}

static void enter(void)
{
	int i;
	for (i = 0; i < 32 && s.pids[i] && s.pids[i] != getpid(); i++) ;
	if (i < 32) s.pids[i] = getpid();
}

static void last(int fd, int dev)	/* the last descriptor of this process goes */
{
	lock();
	if (!others() && s.lpout) {
		outfd = fd;
		if (!(dev & 0x40)) lpoutput(0x80, dev);
		lpoutput('\f', dev);
		flush();
		s.lpout = 0;
	}
	unlock();
}

static int lpfd(void)
{
	int i;
	for (i = 0; i < 256; i++)
		if (devof[i] && devent[devof[i] - 1].type == 'c' && devent[devof[i] - 1].major == 9) return i;
	return -1;
}

void lp_exit(void)	/* an exit closes it */
{
	int fd = nopen ? lpfd() : -1;
	if (fd >= 0) last(fd, devent[devof[fd] - 1].minor);
	nopen = 0;
}

/* a fork: the child has it open too; the parent waits until it is known (sync: a pipe, NULL in the other processes) */
void lp_fork(int when, int *sync)
{
	char c;
	if (when == 0) { if (lpfd() < 0 || pipe(sync) < 0) sync[0] = sync[1] = -1; return; }
	if (sync[0] < 0) return;
	if (when == 1) {	/* the child */
		lock(); enter(); unlock();
		close(sync[0]); close(sync[1]);
	} else {
		close(sync[1]);
		while (read(sync[0], &c, 1) < 0 && errno == EINTR) ;
		close(sync[0]);
	}
}

static int lp_open(int e, int mode)
{
	static int at;
	int fd = backend_open(e, mode);
	if (fd < 0) return fd;
	fcntl(fd, F_SETFL, fcntl(fd, F_GETFL) | O_APPEND);
	if (!at) { atexit(lp_exit); at = 1; }
	lock();
	enter();
	unlock();
	tty_lock(devent[e].minor & 0x1f);
	tty_printer();
	tty_unlock();
	nopen++;
	return fd;
}

static void lp_close(int e, int fd)
{
	int i, n = 0;
	for (i = 0; i < 256; i++)
		if (i != fd && devof[i] && devent[devof[i] - 1].type == 'c' && devent[devof[i] - 1].major == 9) n++;
	if (!n) { last(fd, devent[e].minor); nopen = 0; }
	backend_close(e, fd);
}

static int lp_ioctl(Z8K *c, int e, int fd, unsigned cmd, Ad a)
{
	Prt *p;
	(void)fd;
	if (cmd != ('l' << 8 | 0) && cmd != ('l' << 8 | 1)) return tty_ioctl(c, devent[e].minor & 0x1f, cmd, a);
	lock();
	p = &s.p[devent[e].minor & 0x80 ? 1 : 0];
	if (cmd == ('l' << 8 | 0)) {		/* SHOWLPR */
		gputw(c, a, p->lines); a.off += 2;
		gputw(c, a, p->cols); a.off += 2;
		gputw(c, a, p->indent);
	} else {				/* SETLPR */
		p->lines = (int16_t)gw(c, a); a.off += 2;
		p->cols = (int16_t)gw(c, a); a.off += 2;
		p->indent = (int16_t)gw(c, a);
		if (p->cols <= p->indent) p->indent = 0;
	}
	unlock();
	return 0;
}

static int lp_rw(int e, int fd, int wr, uint8_t *buf, int n)
{
	int i, r;
	if (!wr) return -ENODEV;
	if ((fcntl(fd, F_GETFL) & O_ACCMODE) == O_RDONLY) return -EBADF;
	lock();
	outfd = fd;
	if (n > 0) s.lpout = 1;
	for (i = 0; i < n; i++) lpoutput(buf[i], devent[e].minor);
	r = flush();
	unlock();
	return r < 0 ? r : n;
}

const Driver drv_lp = { "lp", lp_open, lp_close, lp_ioctl, lp_rw };
