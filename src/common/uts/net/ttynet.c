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
		} else
			slkend(tp);
		break;
	}
}

/*
 * The line becomes a terminal again.
 */
slkend(tp)
register struct tty *tp;
{
	register s;

	s = dvi();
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

	slinput((int)c, tp);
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
