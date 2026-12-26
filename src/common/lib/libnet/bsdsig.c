/*
 * bsdsig.c: signals as in BSD, on sigaction and sigprocmask of the kernel. A signal comes in at its entry of sigtram (net.s), which
 * calls sigcall and gives the old mask back.
 */

#include <signal.h>

static	int	(*handler[NSIG+1])();
extern	int	sigtram();

/* what the kernel takes: the handler always has 4 bytes */
struct	ksigact {
	long	ks_handler;
	long	ks_mask;
	int	ks_flags;
};

sigvec(sig, nsv, osv)
int sig;
register struct sigvec *nsv, *osv;
{
	struct ksigact n, o;
	struct {
		int	sig;
		char	*nsa;
		char	*osa;
	} u;
	int (*old)();
	char *tr;

	if (sig <= 0 || sig > NSIG) {
		sig = NSIG+1;			/* the kernel says EINVAL */
		old = SIG_DFL;
	} else
		old = handler[sig];
	u.sig = sig;
	u.nsa = 0;
	u.osa = (char *)&o;
	if (nsv) {
		n.ks_mask = nsv->sv_mask;
		n.ks_flags = 0;
		if (nsv->sv_handler == SIG_DFL)
			n.ks_handler = 0L;
		else if (nsv->sv_handler == SIG_IGN)
			n.ks_handler = 1L;
		else if (sig <= NSIG) {
			handler[sig] = nsv->sv_handler;
			tr = (char *)sigtram;
			tr += 2 * (sig-1);
			n.ks_handler = (long)tr;	/* in one expression too much for the compiler */
		}
		u.nsa = (char *)&n;
	}
	if (netcall(146, (char *)&u) < 0)
		return(-1);
	if (osv) {
		osv->sv_mask = o.ks_mask;
		osv->sv_flags = 0;
		if (o.ks_handler == 0L)
			osv->sv_handler = SIG_DFL;
		else if (o.ks_handler == 1L)
			osv->sv_handler = SIG_IGN;
		else
			osv->sv_handler = old;
	}
	return(0);
}

int (*
signal(sig, f))()
int sig;
int (*f)();
{
	struct sigvec n, o;

	n.sv_handler = f;
	n.sv_mask = 0;
	n.sv_flags = 0;
	if (sigvec(sig, &n, &o) < 0)
		return(SIG_ERR);
	return(o.sv_handler);
}

/* from sigtram */
sigcall(sig)
{

	(*handler[sig])(sig, 0, 0);
}

static long
procmask(how, mask)
long mask;
{
	long omask;
	struct {
		int	how;
		char	*set;
		char	*oset;
	} u;

	u.how = how;
	u.set = (char *)&mask;
	u.oset = (char *)&omask;
	netcall(147, (char *)&u);
	return(omask);
}

/* from sigtram: mp the mask on the stack */
sigrest(mp)
long *mp;
{

	procmask(SIG_SETMASK, *mp);
}

long
sigblock(mask)
long mask;
{

	return(procmask(SIG_BLOCK, mask));
}

long
sigsetmask(mask)
long mask;
{

	return(procmask(SIG_SETMASK, mask));
}

sigpause(mask)
long mask;
{
	struct {
		char	*set;
	} u;

	u.set = (char *)&mask;
	return(netcall(149, (char *)&u));
}
