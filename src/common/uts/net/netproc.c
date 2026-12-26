/*
 * netproc.c: the process that does all work of the network which belongs to no program, and the few functions the network
 * needs of the kernel (time, timers). In 2.11BSD a software interrupt does it; this machine has none.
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

#define	PNET		21		/* netproc sleeps with it: no signal, before every program */
#define	NETQUOTA	16		/* so many packets, then the programs have a turn (to be measured) */
#define	NNETTIM		8		/* timers of the network at the same time (it has four) */

#define	NETISR_RAW	0		/* as in net/netisr.h */
#define	NETISR_SL	1
#define	NETISR_IP	2
#define	NETISR_CLOCK	15

extern int Nproc;
extern int netisr;			/* what is to be done: a bit each */
int	netquota;			/* packets ipintr may still take */

struct	nettim {
	int	(*nt_fun)();		/* 0: free */
	caddr_t	nt_arg;
	int	nt_due;
} nettim[NNETTIM];

/* struct timeval time of the network (machine/netsub.c) */
extern struct {
	long	tv_sec;
	long	tv_usec;
} nettv;

/*
 * Work for netproc. Called by interrupts too.
 */
netsched(bits)
register bits;
{
	register s;

	s = dvi();
	netisr |= bits;
	rvi(s);
	wakeup((caddr_t)&netisr);
}

/*
 * The network's timeout: the clock interrupt only makes a note, the function itself is called by netproc.
 */
nettick(nt)
register struct nettim *nt;
{

	nt->nt_due = 1;
	netsched(1<<NETISR_CLOCK);
}

nettimeo(fun, arg, t)
int (*fun)();
caddr_t arg;
int t;
{
	register struct nettim *nt;

	for (nt = nettim; nt < &nettim[NNETTIM]; nt++)
		if (nt->nt_fun == 0) {
			nt->nt_fun = fun;
			nt->nt_arg = arg;
			nt->nt_due = 0;
			timeout(nettick, (caddr_t)nt, t);
			return;
		}
	panic("nettimeo");
}

/*
 * The time as a struct timeval.
 */
nettvset()
{
	register s;

	s = dvi();
	nettv.tv_sec = time;
	nettv.tv_usec = lbolt * 16667L;
	rvi(s);
}

struct proc *
netpfind(pid)
register pid;
{
	register struct proc *p;

	for (p = &proc[0]; p < &proc[Nproc]; p++)
		if (p->p_stat && p->p_pid == pid)
			return(p);
	return(NULL);
}

/*
 * Made by main after init, without a program. It never returns.
 */
netproc()
{
	register struct nettim *nt;
	register bits;
	register s;
	int (*fun)();

	bcopy("netproc", u.u_comm, 8);		/* for ps */
	for (;;) {
		s = dvi();
		while ((bits = netisr) == 0)
			sleep((caddr_t)&netisr, PNET);
		netisr = 0;
		rvi(s);
		if (bits & (1<<NETISR_CLOCK))
			for (nt = nettim; nt < &nettim[NNETTIM]; nt++)
				if (nt->nt_due) {
					fun = nt->nt_fun;
					nt->nt_due = 0;
					nt->nt_fun = 0;
					(*fun)(nt->nt_arg);
				}
		if (bits & (1<<NETISR_SL))
			slrun();
		if (bits & (1<<NETISR_RAW))
			rawintr();
		if (bits & (1<<NETISR_IP)) {
			netquota = NETQUOTA;
			ipintr();
			if (netquota <= 0) {
				/* a flood: until the next tick the programs run */
				s = dvi();
				timeout(wakeup, (caddr_t)&netquota, 1);
				sleep((caddr_t)&netquota, PNET);
				rvi(s);
			}
		}
	}
}
