/* sig.c - signals: the WEGA numbers, delivery to the guest handlers (split from wega.c, increment 162 step 0a) */
#include "wega.h"

static int sig_wega(int h);
static void sig_catch(int h);

uint32_t sig_kernel[32];		/* u.u_signal: the handler of each WEGA signal (0 default, odd ignore) */

/* ---------------------------------------------------------------- signals
 * The model of the kernel (src/common/uts/sys/sig.c psig, sys4.c ssig, machdep.c sendsig, sysiret): a signal with a handler
 * of the guest is taken by a host handler that only marks it pending; between two instructions (after a system call:
 * with its error, EINTR for an interrupted one, as trap.c) the lowest pending signal is delivered: PC and FCW are put
 * on the guest stack like an interrupt (stack - 6: the PC segment word, the PC, the FCW), the PC is set to the handler,
 * the handler goes back to the default (not for SIGILL, SIGTRAP). The libc stub (signal.s) saves the registers, calls
 * the function of the program, and returns by sc 0 (sysiret: PC segment, PC, the flags of the FCW from the stack).
 * Default and ignore are the host's own (the host process dies by the signal; its parent maps the number back).
 * The numbers of WEGA (System III) are not those of the host: sig_host. */
static const int sig_host_fixed[NSIGW] = { 0, SIGHUP, SIGINT, SIGQUIT, SIGILL, SIGTRAP, SIGABRT, 0, SIGFPE, SIGKILL,
	SIGBUS, SIGSEGV, SIGSYS, SIGPIPE, SIGALRM, SIGTERM, SIGUSR1, SIGUSR2, SIGCHLD, SIGPWR,
	SIGURG, SIGIO, SIGTSTP, SIGCONT, SIGTTIN, SIGTTOU, SIGWINCH };	/* from 20 on: the kernel with the network */
volatile sig_atomic_t sig_pend[NSIGW], sig_any;

int sig_host(int w)	/* WEGA number -> host number; SIGEMT (7) has none on the host: a real-time signal */
{
	if (w <= 0 || w >= NSIGW) return 0;
#ifdef SIGRTMIN
	return w == 7 ? SIGRTMIN + 7 : sig_host_fixed[w];
#else
	return w == 7 ? SIGEMT : sig_host_fixed[w];	/* macOS has SIGEMT, no real-time signals */
#endif
}

static int sig_wega(int h)	/* host number -> WEGA number (0: none) */
{
	int w;
	for (w = 1; w < NSIGW; w++)
		if (sig_host(w) == h) return w;
	return 0;
}

static void sig_catch(int h)
{
	int w = sig_wega(h);
	if (w) { sig_pend[w] = 1; sig_any = 1; }
}

void sig_disp(int w, uint32_t h)	/* the host disposition for the handler h of WEGA signal w */
{
	struct sigaction sa;
	if (w == 9) return;
	memset(&sa, 0, sizeof sa);
	sigemptyset(&sa.sa_mask);
	if (tr_on && w != 18) h = 2;	/* a traced process stops at every signal (issig); SIGCLD as it is */
	sa.sa_handler = h == 0 ? SIG_DFL : (h & 1) ? SIG_IGN : sig_catch;
	sa.sa_flags = 0;	/* no restart: an interrupted system call ends with EINTR */
	sigaction(sig_host(w), &sa, NULL);
}

void sig_start(void)	/* at the start: what the host process inherits as ignored is ignored for the guest */
{
	int w;
	struct sigaction sa;
	struct rlimit rl;
	sigset_t none;
	sigemptyset(&none);	/* WEGA has no signal mask: a mask the host process inherits (e.g. QUIT blocked) is dropped */
	sigprocmask(SIG_SETMASK, &none, NULL);
	/* no host core dump when the guest dies by QUIT, ILL, FPE, SEGV ...: the kernel's core() (a WEGA core file, status
	   | 0200) is not modelled; a core limit of 1 makes Linux skip also a piped core_pattern (systemd-coredump) */
	if (getrlimit(RLIMIT_CORE, &rl) == 0 && (rl.rlim_max == RLIM_INFINITY || rl.rlim_max >= 1)) {
		rl.rlim_cur = 1;
		setrlimit(RLIMIT_CORE, &rl);
	}
	for (w = 1; w < NSIGW; w++) {
		sig_pend[w] = 0;
		sig_kernel[w] = sigaction(sig_host(w), NULL, &sa) == 0 && sa.sa_handler == SIG_IGN;
	}
	sig_any = 0;
}

void sig_exec(void)	/* exec: caught signals go back to the default, ignored ones stay (sys1.c setregs) */
{
	int w;
	for (w = 1; w < NSIGW; w++)
		if (sig_kernel[w] && !(sig_kernel[w] & 1)) { sig_kernel[w] = 0; sig_disp(w, 0); }
}

/* alarm and pause with "pace SLEEP [ALARM]" of the machine: the seconds of an alarm are ALARM times as short; when the process waits
   for it in a pause (sleep of the library) it has nothing else to do: SLEEP times. The clock does not go faster. */
unsigned pace_alarm(unsigned n)
{
	struct itimerval it, old;
	long long us, f = run_pace(1);
	if (f == 1 && run_pace(0) == 1) return alarm(n);
	us = n * 1000000LL / f;
	memset(&it, 0, sizeof it);
	it.it_value.tv_sec = us / 1000000;
	it.it_value.tv_usec = us % 1000000;
	setitimer(ITIMER_REAL, &it, &old);
	us = (old.it_value.tv_sec * 1000000LL + old.it_value.tv_usec) * f;
	return (us + 999999) / 1000000;
}

void pace_pause(void)
{
	struct itimerval it;
	long long us;
	if (run_pace(0) != run_pace(1) && !sig_any && getitimer(ITIMER_REAL, &it) == 0 &&
	    (us = it.it_value.tv_sec * 1000000LL + it.it_value.tv_usec) > 0) {
		us = us * run_pace(1) / run_pace(0) + 1;
		it.it_value.tv_sec = us / 1000000;
		it.it_value.tv_usec = us % 1000000;
		setitimer(ITIMER_REAL, &it, NULL);
	}
	while (!sig_any) tty_watch(50);
}

int wstat(int st)	/* a host wait status with the WEGA number of the signal */
{
	if (WIFSIGNALED(st)) {
		int w = sig_wega(WTERMSIG(st));
		return (st & ~0x7F) | (w ? w : WTERMSIG(st));
	}
	return st;
}

/* sigaction, sigprocmask, sigsuspend of the kernel with the network. The mask is that of the host process too: a signal waits there */
static uint32_t sig_bsd, sig_mask, sig_old, sig_bmask[NSIGW];
static int sig_susp;

static void sig_hostset(uint32_t m, sigset_t *s)
{
	int w;
	sigemptyset(s);
	for (w = 1; w < NSIGW; w++) if (m >> (w - 1) & 1) sigaddset(s, sig_host(w));
}

static void sig_setmask(uint32_t m)
{
	sigset_t s;
	sig_mask = m & ~((uint32_t)1 << 8);
	sig_hostset(sig_mask, &s);
	sigprocmask(SIG_SETMASK, &s, NULL);
	sig_any = 1;		/* one that waited here */
}

int sig_action(int w, int set, uint32_t h, uint32_t mask, uint32_t *oh, uint32_t *om)
{
	if (w <= 0 || w >= NSIGW || (w == 9 && set > 0)) return EINVAL;
	*oh = sig_kernel[w];
	*om = sig_bmask[w];
	if (set < 0) return 0;
	sig_kernel[w] = h;
	sig_bmask[w] = mask & ~((uint32_t)1 << 8);
	if (h & ~1u) sig_bsd |= (uint32_t)1 << (w - 1); else sig_bsd &= ~((uint32_t)1 << (w - 1));
	sig_disp(w, w > 19 && h == 0 ? 1 : h);	/* without a handler nothing happens at those from 20 on */
	return 0;
}

uint32_t sig_procmask(int how, uint32_t m)
{
	uint32_t old = sig_mask;
	if (how) sig_setmask(how == 1 ? old | m : how == 2 ? old & ~m : m);
	return old;
}

void sig_suspend(uint32_t m)
{
	sigset_t s;
	int w;
	sig_old = sig_mask;
	sig_susp = 1;
	sig_mask = m & ~((uint32_t)1 << 8);
	sig_hostset(sig_mask, &s);
	for (;;) {
		for (w = 1; w < NSIGW; w++) if (sig_pend[w] && !(sig_mask >> (w - 1) & 1)) break;
		if (w < NSIGW) break;
		sigsuspend(&s);
	}
	sigprocmask(SIG_SETMASK, &s, NULL);
	sig_any = 1;
}

void sig_deliver(Z8K *c)	/* psig + sendsig: the lowest pending signal */
{
	int w, k, bsd;
	uint32_t h;
	uint16_t fcw;
	Ad sp;
	sig_any = 0;
	if (tr_on) {
		if (!(w = tr_signal(c))) return;
		sig_pend[w] = 1;
	}
	for (w = 1; w < NSIGW; w++) {
		if (!sig_pend[w] || (sig_mask >> (w - 1) & 1)) continue;
		sig_pend[w] = 0;
		h = sig_kernel[w];
		if (h == 0 || (h & 1)) continue;	/* changed meanwhile: ssig clears what is pending */
		bsd = sig_bsd >> (w - 1) & 1;
		if (!bsd && w != 4 && w != 5) { sig_kernel[w] = 0; sig_disp(w, 0); }
		k = w;
		for (; ++w < NSIGW;) if (sig_pend[w]) sig_any = 1;	/* the rest after the next instruction */
		sp.seg = c->segmode ? (c->r[14] >> 8) & 0x7F : 0;
		sp.off = c->r[15] - 6;
		fcw = (c->segmode ? 0x8000 : 0) | 0x1800 | c->fl;	/* the high byte: user mode, interrupts on (a guess:
									   no program reads it) */
		limit_grow(c, sp.off);
		gputw(c, sp, c->segmode ? c->pcseg << 8 : 0);
		sp.off += 2; gputw(c, sp, c->pc);
		sp.off += 2; gputw(c, sp, fcw);
		c->r[15] -= 6;
		if (bsd) {	/* sigaction (sigbsd.c): the old mask on top of it, the library gives it back; the handler stays */
			limit_grow(c, c->r[15] - 4);
			sp.off = c->r[15] -= 4;
			gputl(c, sp, sig_susp ? sig_old : sig_mask);
			sig_susp = 0;
			sig_setmask(sig_mask | sig_bmask[k] | (uint32_t)1 << (k - 1));
		}
		if (c->segmode) c->pcseg = (h >> 24) & 0x7F;
		c->pc = h & 0xFFFF;
		return;
	}
}

/* a trap of the CPU (the EPU emulation: SIGFPE): 0 when the guest catches it (delivered after the instruction) */
int sig_trap(Z8K *c, int w)
{
	(void)c;
	if (!tr_on && (!sig_kernel[w] || (sig_kernel[w] & 1))) return -1;
	sig_pend[w] = 1; sig_any = 1;
	return 0;
}
