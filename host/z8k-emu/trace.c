/* trace.c - ptrace, sptrace (sc 26, 58; increment 175, A7) as src/common/uts/sys/sig.c has them: a process that has said ptrace(0) stops at every
 * signal, at an exec (SIGTRAP), at a privileged instruction (adb's breakpoint 0x7A00: SIGILL) and after a single step (SIGTRAP); its
 * parent gets it from wait (the signal << 8 | 0177), reads and writes it and lets it go on. Test: tests/trace.c.
 *
 * Parent and child are processes of the host: a socket pair between them carries the stops and the requests. It is made at the fork when
 * the program has one of the two calls in its code (adb; nothing else of WEGA does). A stopped child waits in a read of the socket:
 * when its parent ends, it ends with the signal it stopped for, as in the kernel.
 *
 * The user block (requests 3, 6) is made for each request: the registers (struct state, u_state points to it), the floating
 * point state, the ids, the sizes, the handlers; the rest is 0. The offsets are those of ulayout.h, measured by host/tools/mklayout.py (with the
 * kernel of WEGA 3.1 what stands behind u_ofile lies 100 bytes lower: NOFILE is 20 there; USIZE 10, UBASE 0x3E00F600). The high byte of the
 * FCW is that of a user program with the interrupts on (a guess), bit 1 (TRPBIT) is set behind a trap.
 * Not as in the kernel: no limit of a text that another process uses, no core file (status 0200), SIGKILL does not stop. */
#include "wega.h"
#include "ulayout.h"

#define U_MAX (UL_USIZE * 256)
#define U_SIZE (kernel_321() ? U_MAX : 2560)	/* USIZE clicks */
#define U_AREA (kernel_321() ? UL_UBASE : 0x3E00F600UL)	/* its place in the kernel */
#define U_REGS (U_SIZE - 40)		/* struct state: at the top of the kernel stack */

enum { M_STOP = 1, M_REQ, M_ANS };
typedef struct { int what, req, sig, data, err; uint32_t addr; } Msg;

int tr_on;				/* this process is traced */
static int up = -1;			/* the socket to the parent */
static int step, trapped;
static struct { pid_t pid; int fd, stopped, told; Msg m; } kid[NKIDS];
static int nkid;

static int put(int fd, const Msg *m)
{
#ifdef MSG_NOSIGNAL
	return send(fd, m, sizeof *m, MSG_NOSIGNAL) == sizeof *m;
#else
	return send(fd, m, sizeof *m, 0) == sizeof *m;
#endif
}

static int get(int fd, Msg *m)		/* a whole message; 0: the other one is gone */
{
	size_t k = 0;
	while (k < sizeof *m) {
		ssize_t n = read(fd, (char *)m + k, sizeof *m - k);
		if (n > 0) k += n;
		else if (n == 0 || errno != EINTR) return 0;
	}
	return 1;
}

/* ------------------------------------------------------------ the fork */

static int is = -1;			/* not looked at since the last exec */

static int tracer(Z8K *c)		/* sc #26 or sc #58 is in the code */
{
	int s;
	long i;
	if (is >= 0) return is;
	is = 0;
	for (s = 0; s < 128; s++)
		if (c->imem[s] && segcode[s])
			for (i = 0; i < 65536; i += 2)
				if (c->imem[s][i] == 0x7F && (c->imem[s][i + 1] == 26 || c->imem[s][i + 1] == 58)) is = 1;
	return is;
}

void tr_fork(Z8K *c, int when, pid_t pid, int *sv)	/* 0 before, 1 in the child, 2 in the parent */
{
	int i, h;
	if (when == 0) {
		sv[0] = sv[1] = -1;
		if (!tracer(c) || nkid == NKIDS || socketpair(AF_UNIX, SOCK_STREAM, 0, sv) < 0) return;
		for (i = 0; i < 2; i++) {
			h = fcntl(sv[i], F_DUPFD_CLOEXEC, 500);
			close(sv[i]);
			sv[i] = h;
		}
	} else if (when == 1) {
		if (up >= 0) close(up);
		for (i = 0; i < nkid; i++) close(kid[i].fd);
		nkid = 0;
		if (tr_on) {		/* a child of a traced process is none (newproc) */
			tr_on = step = 0;
			for (i = 1; i < 20; i++) sig_disp(i, sig_kernel[i]);
		}
		up = sv[1];
		if (sv[0] >= 0) close(sv[0]);
	} else if (sv[0] >= 0) {
		close(sv[1]);
		if (pid < 0) { close(sv[0]); return; }
		memset(&kid[nkid], 0, sizeof kid[0]);
		kid[nkid].pid = pid;
		kid[nkid++].fd = sv[0];
	}
}

/* ------------------------------------------------------------ the child */

static unsigned g2(const uint8_t *p) { return p[0] << 8 | p[1]; }
static void p2(uint8_t *p, unsigned v) { p[0] = v >> 8; p[1] = v; }

static void user_block(Z8K *c, uint8_t *u)
{
	uint8_t *r = u + U_REGS;
	const int back = kernel_321() ? 0 : 100;	/* WEGA 3.1: what stands behind u_ofile */
	unsigned top = brkend && !c->segmode ? brkend : segsz[0];
	int i;
	memset(u, 0, U_SIZE);
	p2(u + UL_UID, um_on ? um_euid : (int)geteuid()); p2(u + UL_GID, um_on ? um_egid : (int)getegid());
	p2(u + UL_RUID, um_on ? um_ruid : (int)getuid()); p2(u + UL_RGID, um_on ? um_rgid : (int)getgid());
	if (!c->segmode) {		/* u_tsize, u_dsize, u_ssize: clicks of 256 bytes */
		p2(u + UL_TSIZE - back, (segcode[0] + 255) >> 8);
		p2(u + UL_DSIZE - back, ((top + 255) >> 8) - (c->sepid ? 0 : (segcode[0] + 255) >> 8));
		p2(u + UL_SSIZE - back, 256 - (c->r[15] >> 8));
	}
	for (i = 1; i < 20; i++) { p2(u + UL_SIGNAL - back + 4 * (i - 1), sig_kernel[i] >> 16); p2(u + UL_SIGNAL - back + 2 + 4 * (i - 1), sig_kernel[i]); }
	p2(u + UL_STATE - back, U_AREA >> 16); p2(u + UL_STATE - back + 2, (U_AREA & 0xFFFF) + U_REGS);	/* u_state */
	u[UL_SEP - back] = c->sepid != 0;
	u[UL_SEGMENTED - back] = c->segmode != 0;
	memcpy(u + UL_FPSTATE - back, c->fps, sizeof c->fps);
	for (i = 0; i < 16; i++) p2(r + 2 * i, c->r[i]);
	p2(r + 34, (c->segmode ? 0x8000 : 0) | 0x1800 | c->fl | (trapped ? 2 : 0));
	p2(r + 36, c->segmode ? c->pcseg << 8 : 0);
	p2(r + 38, c->pc);
}

static uint8_t *place(Z8K *c, int isp, uint32_t a)	/* the word at a of the process, NULL: outside */
{
	unsigned seg = c->segmode ? a >> 24 & 0x7F : 0, off = a & 0xFFFE;
	unsigned end = isp && c->sepid ? segcode[seg] : !c->segmode && brkend > segsz[0] ? brkend : segsz[seg];
	int stack = c->segmode ? seg == (c->r[14] >> 8 & 0x7F) : !(isp && c->sepid);
	if (off >= ((end + 255) & ~255u) && !(stack && off >= (c->r[15] & 0xFF00u))) return NULL;
	if (c->segmode && !segused[seg] && !stack) return NULL;
	return z8k_block(c, !isp, seg) + off;
}

static int request(Z8K *c, Msg *m)	/* 1: it runs on */
{
	uint8_t u[U_MAX], *p;
	unsigned a = m->addr & 0xFFFF, i;
	m->err = 0;
	switch (m->req) {
	case 1: case 2:
		if (!(p = place(c, m->req == 1, m->addr))) break;
		m->data = g2(p);
		return 0;
	case 4: case 5:
		if (!(p = place(c, m->req == 4, m->addr))) break;
		p2(p, m->data);
		return 0;
	case 3:
		if (a >= U_SIZE) break;
		user_block(c, u);
		m->data = g2(u + (a & ~1u));
		return 0;
	case 6:
		if (a < U_REGS || (i = (a - U_REGS) >> 1) > 19) break;
		if (i < 16) c->r[i] = m->data;
		else if (i == 17) { c->fl = m->data & 0xFC; m->data = (m->data & 0xFF) | (c->segmode ? 0x9800 : 0x1800); }
		else if (i == 19) c->pc = m->data;
		else break;
		return 0;
	case 9: case 7:
		step = m->req == 9;
		if (a != 1) {
			if (c->segmode) c->pcseg = m->addr >> 24 & 0x7F;
			c->pc = a;
		}
		return 1;
	case 8:
		return 1;
	}
	m->err = 5;	/* EIO */
	return 0;
}

static void __attribute__((noreturn)) die(Z8K *c, int sig)	/* exit(n): the signal is the status */
{
	struct sigaction sa;
	(void)c;
	kc_exit(sig);
	if (!sig) exit(0);
	memset(&sa, 0, sizeof sa);
	sa.sa_handler = SIG_DFL;
	sigaction(sig_host(sig), &sa, NULL);
	ktab_exit();
	fflush(NULL);
	kill(getpid(), sig_host(sig));
	for (;;) pause();
}

static int stop(Z8K *c, int sig)	/* the signal it goes on with, 0 none */
{
	Msg m = { M_STOP, 0, sig, 0, 0, 0 };
	if (!put(up, &m)) die(c, sig);
	for (;;) {
		int go, req;
		if (!get(up, &m)) die(c, sig);
		req = m.req;
		go = request(c, &m);
		m.what = M_ANS;
		if (!put(up, &m)) die(c, sig);
		if (req == 8) die(c, sig);
		if (go) return m.data;
	}
}

/* sig_deliver of a traced process: the signal to act on now, 0 none */
int tr_signal(Z8K *c)
{
	int w, sig;
	if (step) { step = 0; sig_pend[5] = 1; }
	for (w = 1; w < 20 && !sig_pend[w]; w++) ;
	if (w == 20) return 0;
	trapped = w == 4;
	sig = stop(c, w);
	for (w = 1; w < 20; w++) sig_pend[w] = 0;	/* p_sig = 0, then the signal of the parent */
	sig_any = step;
	if (sig <= 0 || sig >= 20) return 0;
	if (sig_kernel[sig] == 0) die(c, sig);
	return sig;
}

void tr_exec(void)	/* getxfile: psignal SIGTRAP; the set-user-id bits do not count */
{
	is = -1;
	if (tr_on) { sig_pend[5] = 1; sig_any = 1; }
}

/* ------------------------------------------------------------ the parent */

static void drop(int i)
{
	close(kid[i].fd);
	kid[i] = kid[--nkid];
}

static int news(int i)	/* the stop of a child, when it has come */
{
	struct pollfd p = { kid[i].fd, POLLIN, 0 };
	if (kid[i].stopped) return 1;
	if (poll(&p, 1, 0) <= 0 || !(p.revents & POLLIN) || !get(kid[i].fd, &kid[i].m) || kid[i].m.what != M_STOP) return 0;
	kid[i].stopped = 1;
	kid[i].told = 0;
	return 1;
}

pid_t tr_wait(int *st)	/* wait: the host's status, or -2 and the signal in st for a child that has stopped */
{
	struct pollfd p[NKIDS];
	pid_t pid;
	int i, n;
	while (nkid) {
		for (i = 0; i < nkid; i++)
			if (news(i) && !kid[i].told) {
				kid[i].told = 1;	/* SWTED */
				*st = kid[i].m.sig;
				return -2 - kid[i].pid;
			}
		pid = waitpid(-1, st, WNOHANG);
		if (pid > 0) {
			for (i = 0; i < nkid; i++) if (kid[i].pid == pid) drop(i);
			return pid;
		}
		if (pid < 0) return -1;
		if (sig_any) { errno = EINTR; return -1; }
		for (i = n = 0; i < nkid; i++) if (!kid[i].stopped) p[n++] = (struct pollfd){ kid[i].fd, POLLIN, 0 };
		if (poll(p, n, 10) > 0 && !(p[0].revents & POLLIN)) usleep(500);	/* it has ended: the status comes */
	}
	while (run_tty()) {	/* the keyboard meanwhile */
		pid = waitpid(-1, st, WNOHANG);
		if (pid) return pid;
		if (sig_any) { errno = EINTR; return -1; }
		tty_watch(5);
	}
	return wait(st);
}

int tr_call(Z8K *c, unsigned n)	/* ptrace (26: an address of 16 bits), sptrace (58) */
{
	Msg m = { M_REQ, (int16_t)c->r[0], 0, 0, 0, 0 };
	pid_t pid;
	int i;
	m.addr = n == 26 ? c->r[2] : (uint32_t)(c->r[2] & 0x7F00) << 16 | c->r[3];
	m.data = n == 26 ? c->r[3] : c->r[4];
	if (m.req <= 0) {
		if (!tr_on && up >= 0) {
			tr_on = 1;
			for (i = 1; i < 20; i++) sig_disp(i, sig_kernel[i]);
		}
		return sc_ok(c, c->r[4]);
	}
	pid = hostpid(c->r[1]);
	for (i = 0; i < nkid; i++) if (kid[i].pid == pid && pid > 0) break;
	if (i == nkid || !news(i)) return sc_err(c, ESRCH);
	if (m.req == 7 || m.req == 8 || m.req == 9) kid[i].stopped = 0;
	if (!put(kid[i].fd, &m) || !get(kid[i].fd, &m)) return sc_err(c, ESRCH);
	return m.err ? sc_err(c, m.err) : sc_ok(c, m.data & 0xFFFF);
}
