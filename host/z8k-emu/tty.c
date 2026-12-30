/* tty.c - the line discipline of the console ("console tty" of the machine; increment 175, A2), as src/wega/uts/dev/tty.c (canon, ttread,
 * ttwrite, ttiocom) and tt0.c (ttin, ttxput) have it: canonical input with erase, kill and end of file, RAW and CBREAK reads with
 * VMIN and VTIME, echo, interrupt and quit from the keyboard, the output modes (NL to CR NL, tabs to blanks, ...).
 *
 * What differs from the kernel, so that a case gives the same output in every run:
 *  - a character typed is taken when a program reads, one at a time, not when it arrives: the echo stands where the program reads, and an
 *    interrupt character is seen by a program that reads, sleeps or waits for a child (tty_watch; signal: of the runner sends one at any time);
 *  - a read without ICANON gets VMIN characters (with 0: one, if there is one in VTIME), not all that were typed ahead;
 *  - no delays (the fill characters of OFILL are there), no stop and start of the output (^S, ^Q are taken out of the input).
 * At the end of the typed text (the runner has closed it) a read gives 0, the end of the file; a real terminal would wait.
 *
 * The lines with a peer (line.c) have the same discipline; their state is in tty.N (N the minor), and with a carrier that is gone
 * a read gives 0 and a write writes nothing.
 *
 * The state (the modes, the queues, the column) lies in the file tty of the run directory, for every process and later step; it is
 * locked only while it is changed, not while a read waits. */
#include <fcntl.h>
#include <poll.h>
#include <sys/file.h>
#include "wega.h"

enum { VINTR, VQUIT, VERASE, VKILL, VEOF, VEOL };	/* VMIN is VEOF, VTIME is VEOL */
#define CSTART 021
#define CSTOP 023
/* iflag */
#define I_IGNBRK 01
#define I_INPCK 020
#define I_ISTRIP 040
#define I_INLCR 0100
#define I_IGNCR 0200
#define I_ICRNL 0400
#define I_IUCLC 01000
#define I_IXON 02000
#define I_IXOFF 010000
/* oflag */
#define O_OPOST 01
#define O_OLCUC 02
#define O_ONLCR 04
#define O_OCRNL 010
#define O_ONOCR 020
#define O_ONLRET 040
#define O_OFILL 0100
#define O_OFDEL 0200
#define O_NLDLY 0400
#define O_CRDLY 03000
#define O_TABDLY 014000
#define O_BSDLY 020000
#define O_VTDLY 040000
#define O_FFDLY 0100000
/* cflag */
#define C_CBAUD 017
#define C_CS8 060
#define C_CSTOPB 0100
#define C_CREAD 0200
#define C_PARENB 0400
#define C_PARODD 01000
#define C_HUPCL 02000
#define C_CLOCAL 04000
/* lflag */
#define L_ISIG 01
#define L_ICANON 02
#define L_XCASE 04
#define L_ECHO 010
#define L_ECHOE 020
#define L_ECHOK 040
#define L_ECHONL 0100
#define L_NOFLSH 0200
#define L_ISPCI 020000

#define HOG 256

typedef struct {
	int magic;
	unsigned iflag, oflag, cflag, lflag, line;
	uint8_t cc[8];
	int col, esc, nraw, ncan, excl;
	int carr, pgrp;		/* a line: the carrier, the process group (of the host) */
	uint8_t raw[HOG + 1], can[HOG + 1];
	int reader, npend;	/* the console: the process that waits for a key (of the host), the keys tty_watch has taken before */
	uint8_t pend[HOG];
} Tty;

static Tty t;
static int lockfd = -1;
static int cur = -1;		/* the terminal t is of: a line, -1 the console */
static uint8_t out[8192];
static int nout;

static void ttinit(void)	/* ttinit, then the open of the sio */
{
	static const uint8_t cc[8] = { 0177, 034, 010, 030, 004, 0, 0, 0 };
	memset(&t, 0, sizeof t);
	t.magic = 0x747479;
	t.iflag = I_IXON | I_ICRNL | I_ISTRIP | I_IGNBRK;
	t.oflag = O_TABDLY | O_ONLCR | O_OPOST;
	t.cflag = ((C_HUPCL | (0xFF & ~2)) & ~C_CBAUD) | 015 | C_CLOCAL;
	t.lflag = 0xFF & ~(L_NOFLSH | L_XCASE);
	memcpy(t.cc, cc, 8);
}

static void lock(int l)
{
	char f[1300], nm[16];
	snprintf(nm, sizeof nm, l < 0 ? "tty" : "tty.%d", l);
	if (!t.magic || l != cur) ttinit();
	cur = l;
	if (!run_file(nm, f, sizeof f) || (lockfd = open(f, O_RDWR | O_CREAT | O_CLOEXEC, 0644)) < 0) return;
	flock(lockfd, LOCK_EX);
	if (pread(lockfd, &t, sizeof t, 0) != sizeof t || t.magic != 0x747479) ttinit();
}

/* the other end of the terminal line may be gone (models/line.py: the first WEGA has closed the line): what is written is lost then, there
   is no SIGPIPE as on a pipe */
static ssize_t con_write(const uint8_t *b, size_t n)
{
	struct sigaction ig, old;
	ssize_t k;
	int e;
	memset(&ig, 0, sizeof ig);
	ig.sa_handler = SIG_IGN;
	sigaction(SIGPIPE, &ig, &old);
	k = write(con_fd(1), b, n);
	e = errno;
	sigaction(SIGPIPE, &old, NULL);
	errno = e;
	return k;
}

static void unlock(void)	/* the echo out, the state back */
{
	int k = 0, n;
	if (cur >= 0) {		/* a line: the state first, a peer that does not read yet holds nobody else up */
		if (lockfd >= 0) {
			if (pwrite(lockfd, &t, sizeof t, 0) < 0) { /* nothing */ }
			close(lockfd);
			lockfd = -1;
		}
		n = nout;
		nout = 0;
		if (n) line_send(cur, out, n);
		return;
	}
	while (k < nout && ((n = con_write(out + k, nout - k)) > 0 || errno == EINTR)) if (n > 0) k += n;
	nout = 0;
	if (lockfd < 0) return;
	if (pwrite(lockfd, &t, sizeof t, 0) < 0) { /* nothing */ }
	close(lockfd);
	lockfd = -1;
}

static void oput(int c)
{
	if (nout == sizeof out && cur < 0) {
		int k = 0, n;
		while (k < nout && ((n = con_write(out + k, nout - k)) > 0 || errno == EINTR)) if (n > 0) k += n;
		nout = 0;
	}
	out[nout++] = c;
}

static void xput(int c)		/* ttxput */
{
	unsigned flg = t.oflag;
	int cs, d = 0;
	if (!(flg & O_OPOST) || c >= 0200) { oput(c); return; }
	if (t.lflag & L_XCASE) {
		static const char tab[] = "({)}!|^~'`\\\\";
		int i;
		for (i = 0; tab[i]; i += 2)
			if (c == tab[i + 1]) {
				t.lflag &= ~L_XCASE; xput('\\'); t.lflag |= L_XCASE;
				c = tab[i];
				break;
			}
		if (c >= 'A' && c <= 'Z') { t.lflag &= ~L_XCASE; xput('\\'); t.lflag |= L_XCASE; }
	}
	if ((flg & O_OLCUC) && c >= 'a' && c <= 'z') c -= 32;
	cs = c;
	switch (c) {
	default:
		if (c >= ' ' && c < 0177) t.col = (t.col + 1) & 0xFF;
		break;
	case '\b':
		if (flg & O_BSDLY) d = 2;
		if (t.col) t.col--;
		break;
	case '\n':
		if (flg & O_ONLRET) goto cr;
		if (flg & O_ONLCR) {
			if (!((flg & O_ONOCR) && t.col == 0)) oput('\r');
			goto cr;
		}
	nl:
		if (flg & O_NLDLY) d = 5;
		break;
	case '\t':
		d = 8 - (t.col & 7);
		t.col = (t.col + d) & 0xFF;
		switch (flg & O_TABDLY) {
		case 0: d = 0; break;
		case 04000: if (d < 5) d = 0; break;
		case 010000: d = 2; break;
		default: while (d--) oput(' '); return;
		}
		break;
	case '\f':
		if (flg & O_VTDLY) d = 0177;
		break;
	case '\r':
		if (flg & O_OCRNL) { cs = '\n'; goto nl; }
		if ((flg & O_ONOCR) && t.col == 0) return;
	cr:
		switch (flg & O_CRDLY) {
		case 01000: if (t.col) d = (t.col >> 4) + 3 > 6 ? (t.col >> 4) + 3 : 6; break;
		case 02000: d = 5; break;
		case 03000: d = 9; break;
		}
		t.col = 0;
		break;
	}
	oput(cs);
	if (d && d < 32 && (flg & O_OFILL)) {
		oput(flg & O_OFDEL ? 0177 : 0);
		if (d > 3) oput(flg & O_OFDEL ? 0177 : 0);
	}
}

static void xputs(const char *s) { while (*s) xput(*s++); }

static void flush_in(void) { t.nraw = t.ncan = 0; }

enum { IN_MORE, IN_DELIM, IN_SIG };

static int ttin(int c, int *sig)	/* a character from the keyboard: into the raw queue, with its echo */
{
	unsigned flg = t.iflag;
	int r = IN_MORE;
	c &= flg & I_ISTRIP ? 0177 : 0377;
	if ((flg & I_IXON) && (c == CSTART || c == CSTOP)) return IN_MORE;
	if (c == '\n' && (flg & I_INLCR)) c = '\r';
	else if (c == '\r') {
		if (flg & I_IGNCR) return IN_MORE;
		if (flg & I_ICRNL) c = '\n';
	}
	if ((flg & I_IUCLC) && c >= 'A' && c <= 'Z') c += 32;
	if (t.nraw >= HOG) { flush_in(); return IN_MORE; }	/* TTYHOG: the input is lost */
	t.raw[t.nraw++] = c;
	flg = t.lflag;
	if (!flg) return IN_MORE;
	if ((flg & L_ISIG) && (c == t.cc[VINTR] || c == t.cc[VQUIT])) {
		*sig = c == t.cc[VINTR] ? 2 : 3;
		if (flg & L_NOFLSH) t.nraw--; else flush_in();
		if ((flg & L_ECHO) && (flg & L_ISPCI)) xputs(*sig == 2 ? "(intr)" : "(quit)\n");
		return IN_SIG;
	}
	if (flg & L_ICANON) {
		if (c == '\n') {
			if (flg & L_ECHONL) flg |= L_ECHO;
			r = IN_DELIM;
		} else if (t.cc[VEOL] && c == t.cc[VEOL])
			r = IN_DELIM;
		if (!t.esc) {
			if (c == '\\') t.esc = 1;
			if (c == t.cc[VERASE] && (flg & L_ECHOE)) {
				if (flg & L_ECHO) xput('\b');
				flg |= L_ECHO;
				xput(' ');
				c = '\b';
			} else if (c == t.cc[VKILL] && (flg & L_ECHOK)) {
				if ((flg & L_ECHO) && (flg & L_ISPCI)) xputs("XXX");
				xput(c);
				flg |= L_ECHO;
				c = '\n';
			} else if (c == t.cc[VEOF]) {
				if ((flg & L_ECHO) && (flg & L_ISPCI)) xputs("(eof)\n");
				flg &= ~L_ECHO;
				r = IN_DELIM;
			}
		} else if (c != '\\' || (flg & L_XCASE))
			t.esc = 0;
	}
	if (flg & L_ECHO) xput(c);
	return r;
}

static int mapcase(int c)	/* maptab */
{
	switch (c) {
	case '!': return '|';
	case '\'': return '`';
	case '(': return '{';
	case ')': return '}';
	case '^': return '~';
	}
	return c >= 'a' && c <= 'z' ? c - 32 : 0;
}

static void canon(void)		/* a line of the raw queue into the canonical one */
{
	uint8_t b[HOG + 1];
	int i = 0, n = 0, nc = 0, c;
	while (i < t.nraw) {
		c = t.raw[i++];
		if (!nc) {
			if (c == '\\') nc = 1;
			else if (c == t.cc[VERASE]) { if (n) n--; continue; }
			else if (c == t.cc[VKILL]) { n = 0; continue; }
			else if (c == t.cc[VEOF]) break;
		} else {
			nc = 0;
			if (c == t.cc[VERASE] || c == t.cc[VKILL] || c == t.cc[VEOF]) n--;
			else if (t.lflag & L_XCASE) {
				if (c < 0200 && mapcase(c)) { n--; c = mapcase(c); }
				else if (c == '\\') continue;
			} else if (c == '\\') nc = 1;
		}
		b[n++] = c;
		if (c == '\n' || (t.cc[VEOL] && c == t.cc[VEOL])) break;
	}
	memcpy(t.can, b, n);
	t.ncan = n;
	memmove(t.raw, t.raw + i, t.nraw - i);
	t.nraw -= i;
}

static int con_wait(int ms, uint8_t *ch)
{
	struct pollfd p = { con_fd(0), POLLIN, 0 };
	int n;
	if (ms >= 0) {
		n = poll(&p, 1, ms);
		if (n < 0) return -EINTR;
		if (n == 0) return -1000;
	}
	n = read(con_fd(0), ch, 1);
	return n < 0 ? -errno : n;
}

static int con_pend(uint8_t *ch)
{
	if (!t.npend) return 0;
	*ch = t.pend[0];
	memmove(t.pend, t.pend + 1, --t.npend);
	return 1;
}

static int con_key(int ms, uint8_t *ch)
{
	int n;
	for (;;) {
		lock(-1);
		n = con_pend(ch);
		t.reader = n ? 0 : getpid();
		unlock();
		if (n) return 1;
		n = con_wait(ms < 0 ? 200 : ms, ch);	/* again now and then: another reader may have ended, and tty_watch taken a key */
		if (n == -1000 && ms < 0) { if (sig_any) return -EINTR; continue; }
		lock(-1);
		if (t.reader == getpid()) t.reader = 0;
		unlock();
		return n;
	}
}

/* ms at most of a process that sleeps or waits for a child: the keyboard is looked at, as the interrupt of the kernel does, so that the interrupt
   and the quit character are a signal although nobody reads; all else stays for the reader as it was typed (its echo comes when it is read).
   Not for an input that is a file (typed ahead). */
void tty_watch(int ms)
{
	static int off = -1;
	struct pollfd p = { con_fd(0), POLLIN, 0 };
	struct stat st;
	uint8_t ch;
	int sig = 0, c, n = 0;
	if (off < 0) off = !run_tty() || !console_on() || fstat(p.fd, &st) < 0 || S_ISREG(st.st_mode);
	if (off) { poll(NULL, 0, ms); return; }
	if (poll(&p, 1, ms) <= 0) return;
	lock(-1);
	if (!t.reader || kill(t.reader, 0) < 0)
		while (!sig && t.npend < HOG && poll(&p, 1, 0) > 0) {
			if ((n = read(p.fd, &ch, 1)) <= 0) { if (n == 0) off = 1; break; }
			c = ch & (t.iflag & I_ISTRIP ? 0177 : 0377);
			if ((t.lflag & L_ISIG) && (c == t.cc[VINTR] || c == t.cc[VQUIT])) {
				sig = c == t.cc[VINTR] ? 2 : 3;
				if (!(t.lflag & L_NOFLSH)) { t.npend = 0; flush_in(); }
			} else
				t.pend[t.npend++] = ch;
		}
	unlock();
	if (sig) kill(0, sig_host(sig));
	else if (n <= 0 && !off) poll(NULL, 0, 5);	/* a reader is there, or the queue is full */
}

static int key(int l, int ms, uint8_t *ch)	/* 1: a character; 0: the end of the text; -1000: none in ms; -2000: no carrier; -errno */
{
	if (l >= 0) return line_key(l, ms, ch);
	return con_key(ms, ch);
}

/* the kernel of the root (ZEUS: /zeus and no /wega). canon of ZEUS 3.21 (/zeus, 02007c3c) sleeps with VMIN 0 and VTIME 0 until a key comes, that of WEGA (dev/tty.c)
   returns at once (issue #615) */
int kernel_zeus(void)
{
	static int z = -1;
	char p[1200];
	if (z < 0) {
		snprintf(p, sizeof p, "%s/zeus", root ? root : "");
		z = access(p, F_OK) == 0;
		snprintf(p, sizeof p, "%s/wega", root ? root : "");
		if (z && access(p, F_OK) == 0) z = 0;
	}
	return z;
}

/* the kernel proper of 3.21: the root is ZEUS, or a WEGA with the header of the run queues, which WEGA 3.1 does not have */
int kernel_321(void)
{
	static int z = -1;
	char p[1200];
	if (z < 0) {
		snprintf(p, sizeof p, "%s/usr/include/sys/sched.h", root ? root : "");
		z = kernel_zeus() || access(p, F_OK) == 0;
	}
	return z;
}

int tty_read(int l, uint8_t *buf, int n, int ndelay)	/* ttread: the count or -errno */
{
	uint8_t ch;
	int r, k, sig = 0, canonical, vmin, vtime, have;
	if (n <= 0) return 0;
	for (;;) {
		lock(l);
		canonical = (t.lflag & L_ICANON) != 0;
		vmin = t.cc[VEOF];
		vtime = t.cc[VEOL] * 100;
		have = t.nraw;
		if (t.ncan == 0 && !canonical && have && have >= vmin) {
			memcpy(t.can, t.raw, t.ncan = t.nraw);
			t.nraw = 0;
		}
		if (t.ncan) {
			k = t.ncan < n ? t.ncan : n;
			memcpy(buf, t.can, k);
			memmove(t.can, t.can + k, t.ncan -= k);
			unlock();
			return k;
		}
		unlock();
		if (ndelay || (l >= 0 && !t.carr)) return 0;	/* FNDELAY: canon is not called */
		r = key(l, canonical || (vmin == 0 && vtime == 0 && kernel_zeus()) ? -1 : vmin == 0 ? vtime : have && vtime ? vtime : -1, &ch);
		if (r == -1000 || r == 0) {	/* the time is over, or nobody types any more: what there is */
			lock(l);
			if (canonical) canon();
			else { memcpy(t.can, t.raw, t.ncan = t.nraw); t.nraw = 0; }
			k = t.ncan;
			unlock();
			if (!k) return 0;
			continue;
		}
		if (r == -2000) return sig_any ? -EINTR : 0;
		if (r < 0) return r;
		lock(l);
		k = ttin(ch, &sig);
		if (k == IN_DELIM) canon();
		r = k == IN_DELIM && t.ncan == 0;	/* ^D alone: the end of the file */
		unlock();
		if (r) return 0;
		if (k == IN_SIG) {
			if (l < 0) kill(0, sig_host(sig));	/* the process group of the terminal: that of the step */
			else if (t.pgrp) kill(-t.pgrp, sig_host(sig));
			if (sig_any) return -EINTR;
		}
	}
}

int tty_write(int l, const uint8_t *buf, int n)
{
	int i, k, done = 0;
	do {		/* a line: in pieces, the buffer is sent when the state is free */
		lock(l);
		if (l >= 0 && !t.carr) { unlock(); return done; }
		k = l >= 0 && n - done > 512 ? 512 : n - done;
		for (i = 0; i < k; i++) xput(buf[done + i]);
		unlock();
		done += k;
	} while (done < n);
	return n;
}

/* ------------------------------------------------------------ for line.c (the state locked by tty_lock) */

void tty_lock(int l) { lock(l); }
void tty_unlock(void) { unlock(); }

static void clocal(void)	/* siok.c: CLOCAL is not the program's, it follows the modem mask */
{
	if (line_modem() >> cur & 1) t.cflag &= ~C_CLOCAL; else t.cflag |= C_CLOCAL;
}

void tty_first(void)	/* the first open: ttinit; XCLUSE and the group stay, as in the kernel */
{
	int x = t.excl, g = t.pgrp;
	ttinit();
	t.excl = x;
	t.pgrp = g;
	clocal();
}

void tty_printer(void)	/* lpopen: the channel of the printer */
{
	ttinit();
	t.cflag &= ~C_HUPCL;
	t.lflag = 0;
	t.oflag = 0;
	t.iflag = 04 | I_ISTRIP | I_IXON;	/* IGNPAR */
	t.carr = 1;
}

void tty_carrier(int there) { t.carr = there || (t.cflag & C_CLOCAL); }

int tty_opened(int pgrp)	/* ttopen: 0, 1 no carrier yet, -errno; pgrp: 2 when the line has it now as its group */
{
	if (!pgrp) return t.excl ? -EACCES : !t.carr;
	if (t.pgrp && t.pgrp != pgrp && kill(-t.pgrp, 0) == 0) return 0;
	t.pgrp = pgrp;
	return 2;
}

void tty_release(void) { t.pgrp = 0; }

static void hangup(void)	/* the carrier is gone: SIGHUP to the group, the queues empty */
{
	if (t.carr && t.pgrp) kill(-t.pgrp, SIGHUP);
	t.carr = 0;
	flush_in();
}

int tty_gone(int l)	/* the peer has ended: 1 when that is the carrier */
{
	int r;
	lock(l);
	r = !(t.cflag & C_CLOCAL);
	if (r) hangup();
	unlock();
	return r;
}

int tty_dropped(int l)
{
	int r;
	lock(l);
	r = !t.carr;
	unlock();
	return r;
}

static unsigned g2(const uint8_t *p) { return p[0] << 8 | p[1]; }
static void p2(uint8_t *p, unsigned v) { p[0] = v >> 8; p[1] = v; }

static void lflag(unsigned l)	/* ttioctl LDCHG: ICANON changed: what is in the queues is read in the new mode */
{
	uint8_t b[2 * HOG + 2];
	int n;
	if ((t.lflag ^ l) & L_ICANON) {
		memcpy(b, t.can, t.ncan);
		memcpy(b + t.ncan, t.raw, t.nraw);
		n = t.ncan + t.nraw;
		if (n > HOG) n = HOG;
		memcpy(t.raw, b, t.nraw = n);
		t.ncan = 0;
	}
	t.lflag = l;
}

int tty_ioctl(Z8K *c, int l, unsigned cmd, Ad p)	/* ttiocom; 0 or -errno */
{
	uint8_t b[18] = { 0 };
	unsigned f, ifl;
	int e = 0, arg = c->segmode ? p.off : p.off;
	lock(l);
	switch (cmd) {
	case 'T' << 8 | 4: flush_in();	/* TCSETAF */
		/* fall through */
	case 'T' << 8 | 2: case 'T' << 8 | 3:	/* TCSETA, TCSETAW */
		gread(c, p, b, 18);
		if (b[8]) { e = EINVAL; break; }	/* one line discipline */
		t.iflag = g2(b); t.oflag = g2(b + 2); t.cflag = g2(b + 4);
		memcpy(t.cc, b + 9, 8);
		lflag(g2(b + 6));
		break;
	case 'T' << 8 | 1:	/* TCGETA */
		p2(b, t.iflag); p2(b + 2, t.oflag); p2(b + 4, t.cflag); p2(b + 6, t.lflag);
		memcpy(b + 9, t.cc, 8);
		gwrite(c, p, b, 18);
		break;
	case 'T' << 8 | 5: if (l >= 0 && !arg) oput(0); break;	/* TCSBRK: the peer gets a break as the character 0 */
	case 'T' << 8 | 6: if (arg < 0 || arg > 3) e = EINVAL; break;	/* TCXONC */
	case 'T' << 8 | 7:	/* TCFLSH */
		if (arg < 0 || arg > 2) e = EINVAL;
		else if (arg != 1) flush_in();
		break;
	case 't' << 8 | 16: flush_in(); break;	/* TIOCFLUSH */
	case 't' << 8 | 2: t.cflag |= C_HUPCL; break;	/* TIOCHPCL */
	case 't' << 8 | 9: flush_in();	/* TIOCSETP */
		/* fall through */
	case 't' << 8 | 10:	/* TIOCSETN: the V7 modes as termio */
		gread(c, p, b, 6);
		f = g2(b + 4);
		ifl = t.iflag;
		{
			unsigned l = 0;
			t.iflag = t.oflag = 0;
			t.cflag = (b[0] & C_CBAUD) | C_CREAD | C_CLOCAL | C_CSTOPB;
			t.cc[VERASE] = b[2]; t.cc[VKILL] = b[3];
			if (f & 02000) t.oflag |= 04000;
			if (f & 04000) t.oflag |= 010000;
			if (f & 04) { t.iflag |= I_IUCLC; t.oflag |= O_OLCUC; l |= L_XCASE; }
			if (f & 010) l |= L_ECHO;
			if (f & 020) { t.iflag |= I_ICRNL; t.oflag |= O_ONLCR; }
			if (f & 010000) t.oflag |= 01000;
			if (f & 020000) t.oflag |= 02000;
			if (f & 01400) t.oflag |= O_NLDLY;
			if (f & 040) {	/* RAW */
				t.cc[VEOL] = 6; t.cc[VEOF] = 1;
				t.iflag &= ~(I_ICRNL | I_IUCLC);
				t.cflag |= C_CS8;
			} else {
				if (f & 02) { t.cc[VEOL] = 6; t.cc[VEOF] = 1; }	/* CBREAK */
				else { t.cc[VEOF] = 4; t.cc[VEOL] = 0; l |= L_ICANON; }
				t.iflag |= I_IXON | I_ISTRIP | I_IGNBRK;
				t.oflag |= O_OPOST;
				t.cflag |= C_HUPCL | C_CS8;
				l |= L_ECHONL | L_ECHOK | L_ECHOE | L_ISIG;
			}
			t.iflag |= I_INPCK;
			t.cflag |= C_PARENB;
			if (f & 0100) {
				if (f & 0200) { t.iflag &= ~I_INPCK; t.cflag &= ~C_PARENB; }
				else t.cflag |= C_PARODD;
			}
			if (f & 040000) t.oflag |= O_FFDLY;
			if (f & 0100000) t.oflag |= O_BSDLY;
			if (f & 01) t.iflag |= I_IXOFF;
			t.iflag |= ifl & 020000;	/* ISPCI, as the kernel: the bit of c_lflag, kept in c_iflag */
			lflag(l);
		}
		break;
	case 't' << 8 | 8:	/* TIOCGETP */
		b[0] = b[1] = t.cflag & C_CBAUD;
		b[2] = t.cc[VERASE]; b[3] = t.cc[VKILL];
		f = 0;
		if (!(t.lflag & L_ICANON)) f |= t.lflag & L_ISIG ? 02 : 040;
		if (t.lflag & L_XCASE) f |= 04;
		if (t.lflag & L_ECHO) f |= 010;
		if (t.cflag & C_PARODD) f |= 0100;
		else f |= t.iflag & I_INPCK ? 0200 : 0300;
		if (t.oflag & O_ONLCR) {
			f |= 020;
			if (t.oflag & 01000) f |= 010000;
			if (t.oflag & 02000) f |= 020000;
		} else {
			if (t.oflag & 01000) f |= 0400;
			if (t.oflag & 02000) f |= 01000;
		}
		if (t.oflag & 04000) f |= 06000;	/* TAB3 has the bit of TAB1 */
		if (t.oflag & O_FFDLY) f |= 040000;
		if (t.oflag & O_BSDLY) f |= 0100000;
		if (t.iflag & I_IXOFF) f |= 01;
		p2(b + 4, f);
		gwrite(c, p, b, 6);
		break;
	case 'T' << 8 | 13: t.excl = 1; break;	/* TCXCLUSE */
	case 'T' << 8 | 14: t.excl = 0; break;
	case 't' << 8 | 17:	/* TIOCSETC */
		gread(c, p, b, 6);
		t.cc[VINTR] = b[0]; t.cc[VQUIT] = b[1];
		if (t.lflag & L_ICANON) t.cc[VEOF] = b[4];
		break;
	case 't' << 8 | 18:	/* TIOCGETC */
		b[0] = t.cc[VINTR]; b[1] = t.cc[VQUIT]; b[2] = CSTART; b[3] = CSTOP; b[4] = t.cc[VEOF]; b[5] = 0;
		gwrite(c, p, b, 6);
		break;
	default: e = EINVAL;
	}
	if (l >= 0) {
		clocal();
		if (!e && !(t.cflag & C_CBAUD) && t.carr) {	/* sioparam: the speed 0 hangs up, CLOCAL or not */
			hangup();
			unlock();
			line_drop(l);
			return 0;
		}
	}
	unlock();
	return -e;
}
