/*
 * ttynet.c: what the terminal code gets for the network: select, some ioctls of BSD, and line discipline 1, SLIP: the piece
 * between the terminal driver and net/if_sl.c.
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
#include <sys/ioctl.h>
#include <sys/tty.h>
#include <sys/conf.h>
#include <sys/proc.h>
#include <sys/user.h>

extern int	selwait;

/*
 * select for a terminal. tp->t_rsel, t_wsel: the process that waits; two of them: both wake through nselcoll.
 */
ttselect(tp, rw)
register struct tty *tp;
{
	register struct proc *p;
	register s;
	register r;

	r = 0;
	s = dvi();
	switch (rw) {
	case FREAD:
		if (!(tp->t_state&CARR_ON) || tp->t_canq.c_cc || tp->t_delct ||
		    (!(tp->t_lflag&ICANON) && tp->t_rawq.c_cc)) {
			r = 1;
			break;
		}
		if ((p = tp->t_rsel) != NULL && p != u.u_procp && p->p_wchan == (caddr_t)&selwait)
			tp->t_state |= TS_RCOLL;
		else
			tp->t_rsel = u.u_procp;
		break;
	case FWRITE:
		if (!(tp->t_state&CARR_ON) || tp->t_outq.c_cc <= ttlowat[tp->t_cflag&CBAUD]) {
			r = 1;
			break;
		}
		if ((p = tp->t_wsel) != NULL && p != u.u_procp && p->p_wchan == (caddr_t)&selwait)
			tp->t_state |= TS_WCOLL;
		else
			tp->t_wsel = u.u_procp;
		break;
	}
	rvi(s);
	return(r);
}

/*
 * Input for the one in select, room for output. Called by interrupts too.
 */
ttrwake(tp)
register struct tty *tp;
{
	register struct proc *p;
	register s;
	long coll;

	s = dvi();
	p = tp->t_rsel;
	coll = tp->t_state&TS_RCOLL;
	tp->t_rsel = NULL;
	tp->t_state &= ~TS_RCOLL;
	rvi(s);
	selwakeup(p, coll);
}

ttwwake(tp)
register struct tty *tp;
{
	register struct proc *p;
	register s;
	long coll;

	s = dvi();
	p = tp->t_wsel;
	coll = tp->t_state&TS_WCOLL;
	tp->t_wsel = NULL;
	tp->t_state &= ~TS_WCOLL;
	rvi(s);
	selwakeup(p, coll);
}

/*
 * The ioctls of BSD for every terminal (ttiocom).
 */
ttnetio(tp, cmd, arg)
register struct tty *tp;
int cmd;
caddr_t arg;
{
	int i;
	long l;
	struct winsize ws;

	switch (cmd) {
	case TIOCGETD:			/* on a SLIP line the number of the interface, as in BSD */
		i = tp->t_line;
		if (i == SLIPDISC)
			sltioctl(tp, cmd, (caddr_t)&i, 0);
		goto outint;
	case TIOCOUTQ:
		i = tp->t_outq.c_cc;
	outint:
		if (copyout((caddr_t)&i, arg, sizeof(i)))
			u.u_error = EFAULT;
		break;
	case FIONREAD:
		l = tp->t_canq.c_cc;
		if (tp->t_delct || !(tp->t_lflag&ICANON))
			l += tp->t_rawq.c_cc;
		if (copyout((caddr_t)&l, arg, sizeof(l)))
			u.u_error = EFAULT;
		break;
	case FIOASYNC:			/* no SIGIO from a terminal */
		if (copyin(arg, (caddr_t)&i, sizeof(i)))
			u.u_error = EFAULT;
		else if (i)
			u.u_error = EINVAL;
		break;
	case TIOCSTOP:
		(*tp->t_proc)(tp, T_SUSPEND);
		break;
	case TIOCSTART:
		(*tp->t_proc)(tp, T_RESUME);
		break;
	case TIOCGWINSZ:
		if (copyout((caddr_t)&tp->t_winsize, arg, sizeof(ws)))
			u.u_error = EFAULT;
		break;
	case TIOCSWINSZ:
		if (copyin(arg, (caddr_t)&ws, sizeof(ws))) {
			u.u_error = EFAULT;
			break;
		}
		if (ws.ws_row != tp->t_winsize.ws_row || ws.ws_col != tp->t_winsize.ws_col ||
		    ws.ws_xpixel != tp->t_winsize.ws_xpixel || ws.ws_ypixel != tp->t_winsize.ws_ypixel) {
			tp->t_winsize = ws;
			signal(tp->t_pgrp, SIGWINCH);
		}
		break;
	case TIOCSETD:
		if (copyin(arg, (caddr_t)&i, sizeof(i))) {
			u.u_error = EFAULT;
			break;
		}
		if (i == tp->t_line)
			break;
		if (i < 0 || i >= linecnt) {
			u.u_error = ENXIO;
			break;
		}
		if (!suser())
			break;
		if (i == SLIPDISC) {
			ttywait(tp);
			ttyflush(tp, FREAD|FWRITE);
			if (i = slopen(0, tp)) {
				u.u_error = i;
				break;
			}
			/* every character as it is; speed and 8 bits come from slattach */
			tp->t_iflag = tp->t_oflag = tp->t_lflag = 0;
			tp->t_line = SLIPDISC;
			slfast(tp, 1);
		} else
			slkend(tp);
		break;
	}
}

/*
 * The short way of the received characters (slfast.s) for a line of the serial board, on or off.
 */
#define	NFAST	2		/* as NSL */

struct slfast {
	caddr_t	sf_sc;		/* sc_flags and what follows (if_sl.c); 0: free */
	unsigned sf_ctl;
	unsigned sf_data;
	unsigned sf_reti;
	struct	tty *sf_tp;
} slfasts[NFAST];
struct slfast *slfastv[32];	/* by the interrupt vector / 8 */
int	slrgot;			/* a character slfast.s has fetched for siorint, + 0x100 */
#ifdef WEGA
struct slfast *slfast8[4];	/* the lines of the 8 bit board */
int	slbusy;			/* slinput is at work */
#define	NSLQ	256		/* 130 ms at 19200 baud: the interrupt of the disk may last long */
struct {
	struct	tty *tp;
	int	c;
	int	pad;		/* 8 bytes each, for slfast.s */
} slq[NSLQ];			/* the characters for it that come meanwhile */
int	slqin, slqout;
int	slqlost;		/* no room in slq: told by sioerr of the driver */
#else
extern unsigned char hpcpu;
#endif

extern struct tty sio[];
extern unsigned siovec;
extern unsigned nsiochan;
extern struct {
	unsigned sio;
	unsigned ctc;
} sioaddrs[];
caddr_t	slfields();

slfast(tp, on)
struct tty *tp;
{
	register struct slfast *sf, **fv;
	register d;
	register s;

	if (tp < sio || tp >= &sio[nsiochan])
		return;			/* a pseudo terminal, the ICP */
	d = tp - sio;
#ifdef WEGA
	if (d < 4)
		fv = &slfast8[d];
	else
		fv = &slfastv[((d - 4) ^ 1) + (siovec >> 3)];
#else
	if (hpcpu)
		return;			/* other chips, other vectors: the usual way */
	fv = &slfastv[(d ^ 1) + (siovec >> 3)];
#endif
	s = dvi();
	if (on) {
		for (sf = slfasts; sf < &slfasts[NFAST]; sf++)
			if (sf->sf_sc == 0) {
				sf->sf_sc = slfields(tp);
				sf->sf_data = sioaddrs[d].sio;
				sf->sf_ctl = sf->sf_data | 4;
				sf->sf_reti = sf->sf_ctl & 0xfffd;
				sf->sf_tp = tp;
				*fv = sf;
				break;
			}
	} else if (*fv) {
		(*fv)->sf_sc = 0;
		*fv = 0;
	}
	rvi(s);
}

/*
 * The line becomes a terminal again.
 */
slkend(tp)
register struct tty *tp;
{
	register s;

	s = dvi();
	slfast(tp, 0);
	tp->t_line = 0;
	rvi(s);
	slclose(tp);
}

slkclose(tp)
register struct tty *tp;
{

	slkend(tp);
	ttyflush(tp, FWRITE);
	ttclose(tp);
}

/*
 * A character from the line, from the interrupt of the receiver, with interrupts on. c: the errors in the high byte.
 */
slkinput(tp, c, n)
register struct tty *tp;
long c;
{

#ifdef WEGA
	register i;
	int s;

	/* interrupts on while slinput works on a packet, as the driver of ZEUS has it: else characters are lost at 19200 baud.
	   What comes meanwhile waits in slq */
	i = c;
	s = dvi();
	if (slbusy) {
		if (((slqin + 1) & (NSLQ-1)) != slqout) {
			slq[slqin].tp = tp;
			slq[slqin].c = i;
			slqin = (slqin + 1) & (NSLQ-1);
		} else
			slqlost++;
		rvi(s);
		return;
	}
	slbusy = 1;
	for (;;) {
		evi();
		slinput(i, tp);
		dvi();
		if (slqout == slqin)
			break;
		tp = slq[slqout].tp;
		i = slq[slqout].c;
		slqout = (slqout + 1) & (NSLQ-1);
	}
	slbusy = 0;
	if (slqlost)
		sioerrt();
	rvi(s);
#else
	slinput((int)c, tp);
#endif
}

/*
 * The output queue runs low, from the interrupt of the transmitter: netproc fetches the next packet.
 */
slkstart(tp)
struct tty *tp;
{

	netsched(1<<1);			/* NETISR_SL */
}

/*
 * n characters into a queue; how many did not fit.
 */
slbtoq(cp, n, q)
register char *cp;
register n;
register struct clist *q;
{

	for (; n > 0; n--)
		if (putc(*cp++, q))
			break;
	return(n);
}

/*
 * Take the last character back.
 */
slunput(q)
register struct clist *q;
{
	register struct cblock *bp, *pp;
	register c;
	register s;

	s = dvi();
	c = -1;
	if (q->c_cc > 0 && (bp = q->c_cl) != NULL) {
		c = bp->c_data[--bp->c_last] & 0377;
		q->c_cc--;
		if (bp->c_last == bp->c_first) {	/* the block is empty now */
			if (q->c_cf == bp)
				q->c_cf = q->c_cl = NULL;
			else {
				for (pp = q->c_cf; pp->c_next != bp; pp = pp->c_next)
					;
				pp->c_next = NULL;
				q->c_cl = pp;
			}
			putcf(bp);
		}
	}
	rvi(s);
	return(c);
}

/*
 * Are there free blocks for n characters? An interrupt may take one meanwhile, then it says no.
 */
cbavail(n)
register n;
{
	register struct cblock *bp;

	for (bp = cfreelist.c_next; bp != NULL && n > 0; bp = bp->c_next)
		n -= CLSIZE;
	return(n <= 0);
}
