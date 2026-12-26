/*
 * sigbsd.c: the signals of BSD, after kern_sig2.c of 2.11BSD. The rest is in ../sys/sig.c: a handler set here stays (its bit in
 * u_sigbsd is set), and while it runs the signals of its mask wait.
 */

#include <sys/param.h>
#include <sys/signal.h>
#include <sys/state.h>
#include <sys/sysinfo.h>
#include <sys/systm.h>
#include <sys/dir.h>
#include <sys/mmu.h>
#include <sys/s.out.h>
#include <sys/file.h>
#include <sys/inode.h>
#include <sys/conf.h>
#include <sys/proc.h>
#include <sys/user.h>

#define	CANTMASK	sigmask(SIGKILL)

/*
 * int sigaction(sig, nsa, osa). The structure always has a long for the handler, also in a nonsegmented program.
 */
sigaction()
{
	register struct a {
		int		sig;
		struct sigaction *nsa;
		struct sigaction *osa;
	} *uap;
	register sig;
	struct sigaction sa;
	register struct proc *p;

	uap = (struct a *)u.u_ap;
	sig = uap->sig;
	if (sig <= 0 || sig > NSIG || (sig == SIGKILL && uap->nsa)) {
		u.u_error = EINVAL;
		return;
	}
	if (uap->osa) {
		sa.sa_handler = (int (*)())u.u_signal[sig-1];
		sa.sa_mask = U_SIGMASK(sig);
		sa.sa_flags = 0;
		if (u.u_error = ncpyout((caddr_t)&sa, (caddr_t)uap->osa, sizeof(sa)))
			return;
	}
	u.u_r.r_val1 = 0;
	if (uap->nsa == 0)
		return;
	if (u.u_error = ncopyin((caddr_t)uap->nsa, (caddr_t)&sa, sizeof(sa)))
		return;
	/* the code of a nonsegmented program: as for signal in scfunc */
	if (u.u_segmented == 0 && ((long)sa.sa_handler & ~1L))
		sa.sa_handler = (int (*)())(((long)sa.sa_handler & 0xffffL) | 0x3f000000L);
	u.u_signal[sig-1] = (long)sa.sa_handler;
	U_SIGMASK(sig) = sa.sa_mask & ~CANTMASK;
	if ((long)sa.sa_handler & ~1L)
		u.u_sigbsd |= sigmask(sig);
	else
		u.u_sigbsd &= ~sigmask(sig);
	p = u.u_procp;
	if ((long)sa.sa_handler == 1L && sig != SIGCLD)
		p->p_sig &= ~sigmask(sig);
}

/*
 * int sigprocmask(how, set, oset)
 */
sigprocmask()
{
	register struct a {
		int	how;
		sigset_t *set;
		sigset_t *oset;
	} *uap;
	register struct proc *p;
	sigset_t omask, nmask;

	uap = (struct a *)u.u_ap;
	p = u.u_procp;
	omask = p->p_sigmask;
	if (uap->set) {
		if (u.u_error = ncopyin((caddr_t)uap->set, (caddr_t)&nmask, sizeof(nmask)))
			return;
		nmask &= ~CANTMASK;
		switch (uap->how) {
		case SIG_BLOCK:
			p->p_sigmask |= nmask;
			break;
		case SIG_UNBLOCK:
			p->p_sigmask &= ~nmask;
			break;
		case SIG_SETMASK:
			p->p_sigmask = nmask;
			break;
		default:
			u.u_error = EINVAL;
			return;
		}
	}
	if (uap->oset)
		u.u_error = ncpyout((caddr_t)&omask, (caddr_t)uap->oset, sizeof(omask));
	u.u_r.r_val1 = 0;
}

/*
 * int sigpending(set)
 */
sigpending()
{

	u.u_error = ncpyout((caddr_t)&u.u_procp->p_sig, *(caddr_t *)u.u_ap, sizeof(long));
	u.u_r.r_val1 = 0;
}

/*
 * int sigsuspend(set): waits with another mask. psig() gives the old one back after the handler.
 */
sigsuspend()
{
	register struct proc *p;
	sigset_t nmask;

	if (ncopyin(*(caddr_t *)u.u_ap, (caddr_t)&nmask, sizeof(nmask)))
		nmask = 0;
	p = u.u_procp;
	u.u_oldmask = p->p_sigmask;
	u.u_psflags |= SAS_OLDMASK;
	p->p_sigmask = nmask & ~CANTMASK;
	for (;;)
		sleep((caddr_t)&u, PSLEP);
}
