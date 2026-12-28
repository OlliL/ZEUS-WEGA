/*
 * tty_pty.c: the pseudo terminal, after sys/tty_pty.c of 2.11BSD on our terminal code. Two devices with the same minor number:
 *
 *	ptc	the master: telnetd reads what the session writes, and writes what the user types
 *	pts	the slave: a terminal for the session
 *
 * Not there: TIOCREMOTE, TIOCUCNTL.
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

#define	NPTY	8
#define	BUFSIZ	64			/* characters copied at once */

extern int	selwait;

struct	tty pt_tty[NPTY];
struct	pt_ioctl {
	int	pt_flags;
	struct	proc *pt_selr, *pt_selw;	/* the master in select */
	char	pt_send;			/* packet mode: what is to be told */
} pt_ioctl[NPTY];
int	npty = NPTY;

#define	PF_RCOLL	0x01
#define	PF_WCOLL	0x02
#define	PF_OPEN		0x04		/* the master is open */
#define	PF_PKT		0x08		/* packet mode */
#define	PF_STOPPED	0x10		/* user told stopped */
#define	PF_HUP		0x20		/* the slave was open and has closed */
#define	PF_NOSTOP	0x40		/* ^S, ^Q do not stop the output */

/* pt_send: as in sys/ioctl.h of 2.11BSD */
#define	TIOCPKT_DATA		0x00
#define	TIOCPKT_FLUSHREAD	0x01		/* input thrown away */
#define	TIOCPKT_FLUSHWRITE	0x02		/* output thrown away */
#define	TIOCPKT_STOP		0x04
#define	TIOCPKT_START		0x08
#define	TIOCPKT_NOSTOP		0x10
#define	TIOCPKT_DOSTOP		0x20

int	ptsproc();

/* ---------------------------------------- the slave */

ptsopen(dev, flag)
dev_t dev;
{
	register struct tty *tp;
	register d;

	d = minor(dev);
	if (d >= NPTY) {
		u.u_error = ENXIO;
		return;
	}
	tp = &pt_tty[d];
	if (!(tp->t_state&(ISOPEN|WOPEN))) {
		tp->t_proc = ptsproc;
		ttinit(tp);
		tp->t_cflag = B9600|CS8|CREAD|CLOCAL|HUPCL;
	}
	if (pt_ioctl[d].pt_flags&PF_OPEN)
		tp->t_state |= CARR_ON;
	if (!(flag & FNDELAY))
		while (!(tp->t_state&CARR_ON)) {
			tp->t_state |= WOPEN;
			sleep((caddr_t)&tp->t_canq, TTIPRI);
		}
	(*linesw[tp->t_line].l_open)(tp);
	pt_ioctl[d].pt_flags &= ~PF_HUP;
	ptcwake(tp, FREAD|FWRITE);
}

ptsclose(dev, flag)
dev_t dev;
{
	register struct tty *tp;

	tp = &pt_tty[minor(dev)];
	if (!(tp->t_state&CARR_ON))
		ttyflush(tp, FREAD|FWRITE);
	(*linesw[tp->t_line].l_close)(tp);
	tp->t_pgrp = 0;
	tp->t_state &= ~XCLUSE;
	if (tp->t_state&CARR_ON)
		pt_ioctl[minor(dev)].pt_flags |= PF_HUP;
	ptcwake(tp, FREAD|FWRITE);
}

ptsread(dev)
dev_t dev;
{
	register struct tty *tp;

	tp = &pt_tty[minor(dev)];
	if (tp->t_state&CARR_ON)
		(*linesw[tp->t_line].l_read)(tp);
	ptcwake(tp, FWRITE);
}

ptswrite(dev)
dev_t dev;
{
	register struct tty *tp;

	tp = &pt_tty[minor(dev)];
	if (!(tp->t_state&CARR_ON)) {
		u.u_error = EIO;
		return;
	}
	(*linesw[tp->t_line].l_write)(tp);
}

ptsselect(dev, rw)
dev_t dev;
{

	return(ttselect(&pt_tty[minor(dev)], rw));
}

/*
 * What the terminal code wants of its "hardware". Called by the clock too (ttrstrt).
 */
ptsproc(tp, cmd)
register struct tty *tp;
{
	register struct pt_ioctl *pti;
	register s;

	pti = &pt_ioctl[tp - pt_tty];
	s = dvi();
	switch (cmd) {
	case T_TIME:
		tp->t_state &= ~TIMEOUT;
		goto start;
	case T_WFLUSH:
		pti->pt_send |= TIOCPKT_FLUSHWRITE;
		tp->t_state &= ~TTSTOP;
		ptcwake(tp, FREAD);
		break;
	case T_RESUME:
		tp->t_state &= ~TTSTOP;
	case T_OUTPUT:
	start:
		if (tp->t_state&TTSTOP)
			break;
		if (pti->pt_flags&PF_STOPPED) {
			pti->pt_flags &= ~PF_STOPPED;
			pti->pt_send &= ~TIOCPKT_STOP;
			pti->pt_send |= TIOCPKT_START;
		}
		if (tp->t_outq.c_cc || pti->pt_send)
			ptcwake(tp, FREAD);
		break;
	case T_SUSPEND:
		tp->t_state |= TTSTOP;
		pti->pt_flags |= PF_STOPPED;
		pti->pt_send &= ~TIOCPKT_START;
		pti->pt_send |= TIOCPKT_STOP;
		ptcwake(tp, FREAD);
		break;
	case T_BLOCK:
		tp->t_state |= TBLOCK;
		break;
	case T_RFLUSH:
		pti->pt_send |= TIOCPKT_FLUSHREAD;
	case T_UNBLOCK:
		tp->t_state &= ~TBLOCK;
		ptcwake(tp, FWRITE);
		break;
	}
	rvi(s);
}

/* ---------------------------------------- the master */

/*
 * FREAD: there is something for the master; FWRITE: there is room for it.
 */
ptcwake(tp, flag)
register struct tty *tp;
{
	register struct pt_ioctl *pti;
	register struct proc *p;
	long coll;

	pti = &pt_ioctl[tp - pt_tty];
	if (flag&FREAD) {
		if (p = pti->pt_selr) {
			coll = pti->pt_flags&PF_RCOLL;
			pti->pt_selr = NULL;
			pti->pt_flags &= ~PF_RCOLL;
			selwakeup(p, coll);
		}
		wakeup((caddr_t)&tp->t_outq.c_cf);
	}
	if (flag&FWRITE) {
		if (p = pti->pt_selw) {
			coll = pti->pt_flags&PF_WCOLL;
			pti->pt_selw = NULL;
			pti->pt_flags &= ~PF_WCOLL;
			selwakeup(p, coll);
		}
		wakeup((caddr_t)&tp->t_rawq.c_cf);
	}
}

ptcopen(dev, flag)
dev_t dev;
{
	register struct tty *tp;
	register struct pt_ioctl *pti;

	if (minor(dev) >= NPTY) {
		u.u_error = ENXIO;
		return;
	}
	tp = &pt_tty[minor(dev)];
	pti = &pt_ioctl[minor(dev)];
	if (pti->pt_flags&PF_OPEN) {
		u.u_error = EIO;
		return;
	}
	pti->pt_flags = PF_OPEN;
	pti->pt_send = 0;
	tp->t_proc = ptsproc;
	tp->t_state |= CARR_ON;
	wakeup((caddr_t)&tp->t_canq);
}

ptcclose(dev, flag)
dev_t dev;
{
	register struct tty *tp;

	tp = &pt_tty[minor(dev)];
	tp->t_state &= ~CARR_ON;
	pt_ioctl[minor(dev)].pt_flags = 0;
	if (tp->t_state&ISOPEN)
		signal(tp->t_pgrp, SIGHUP);
	ttyflush(tp, FREAD|FWRITE);		/* wakes who sleeps, too */
	pt_ioctl[minor(dev)].pt_send = 0;
}

ptcread(dev)
dev_t dev;
{
	register struct tty *tp;
	register struct pt_ioctl *pti;
	register n;
	register c;
	char buf[BUFSIZ];
	int room;

	tp = &pt_tty[minor(dev)];
	pti = &pt_ioctl[minor(dev)];
	if (u.u_count == 0)
		return;
	dvi();
	for (;;) {
		if (tp->t_state&ISOPEN) {
			if ((pti->pt_flags&PF_PKT) && pti->pt_send) {
				c = pti->pt_send;
				pti->pt_send = 0;
				evi();
				buf[0] = c;
				ptcout(buf, 1);
				return;
			}
			if (tp->t_outq.c_cc && !(tp->t_state&TTSTOP))
				break;
		} else if (pti->pt_flags&PF_HUP) {	/* the session is over: end of file */
			evi();
			return;
		}
		if (u.u_fmode&(FNBIO|FNDELAY)) {
			evi();
			if (u.u_fmode&FNBIO)
				u.u_error = EWOULDBLOCK;
			return;
		}
		sleep((caddr_t)&tp->t_outq.c_cf, TTIPRI);
	}
	evi();
	if (pti->pt_flags&PF_PKT) {
		buf[0] = TIOCPKT_DATA;
		ptcout(buf, 1);
	}
	while (u.u_count && u.u_error == 0) {
		room = min(u.u_count, BUFSIZ);
		for (n = 0; n < room; ) {
			if ((c = getc(&tp->t_outq)) < 0)
				break;
			/* a delay for a slow terminal: DELAYDEL and the time; DELAYDEL twice is the character */
			if ((tp->t_oflag&OPOST) && c == DELAYDEL) {
				if ((c = getc(&tp->t_outq)) < 0)
					break;
				if (c > DELAYDEL)
					continue;
			}
			buf[n++] = c;
		}
		if (n == 0)
			break;
		ptcout(buf, n);
	}
	if (tp->t_outq.c_cc <= ttlowat[tp->t_cflag&CBAUD]) {
		if (tp->t_state&OASLP) {
			tp->t_state &= ~OASLP;
			wakeup((caddr_t)&tp->t_outq);
		}
		if (tp->t_wsel)
			ttwwake(tp);
	}
	if (tp->t_outq.c_cc == 0 && (tp->t_state&TTIOW)) {
		tp->t_state &= ~TTIOW;
		wakeup((caddr_t)&tp->t_oflag);
	}
}

/*
 * n characters to the program.
 */
ptcout(cp, n)
char *cp;
register n;
{

	if (copyout(cp, u.u_base.l, n)) {
		u.u_error = EFAULT;
		return;
	}
	u.u_base.half.right += n;
	u.u_count -= n;
}

/*
 * No room for another character: a line is waiting to be read already, or the program takes single keys.
 */
ptcfull(tp)
register struct tty *tp;
{

	return(tp->t_rawq.c_cc + tp->t_canq.c_cc >= TTYHOG-2 &&
	    (tp->t_delct || tp->t_canq.c_cc || !(tp->t_lflag&ICANON)));
}

ptcwrite(dev)
dev_t dev;
{
	register struct tty *tp;
	register char *cp;
	register n;
	register struct pt_ioctl *pti;
	char buf[BUFSIZ];
	int done;

	tp = &pt_tty[minor(dev)];
	pti = &pt_ioctl[minor(dev)];
	done = 0;
	while (u.u_count) {
		while (!(tp->t_state&ISOPEN) || ptcfull(tp)) {
			if (pti->pt_flags&PF_HUP) {
				u.u_error = EIO;
				return;
			}
			if (u.u_fmode&FNBIO) {
				if (done == 0)
					u.u_error = EWOULDBLOCK;
				return;
			}
			sleep((caddr_t)&tp->t_rawq.c_cf, TTOPRI);
		}
		/* one after the other only when the queue is nearly full */
		n = TTYHOG-2 - (tp->t_rawq.c_cc + tp->t_canq.c_cc);
		n = min(n > 0 ? n : 1, BUFSIZ);
		n = min(n, u.u_count);
		if (copyin(u.u_base.l, buf, n)) {
			u.u_error = EFAULT;
			return;
		}
		u.u_base.half.right += n;
		u.u_count -= n;
		done += n;
		for (cp = buf; n > 0; n--)
			(*linesw[tp->t_line].l_input)(tp, (long)(*cp++ & 0377), 0);
	}
}

ptcselect(dev, rw)
dev_t dev;
{
	register struct tty *tp;
	register struct pt_ioctl *pti;
	register struct proc *p;
	register s;
	int r;

	tp = &pt_tty[minor(dev)];
	pti = &pt_ioctl[minor(dev)];
	if ((pti->pt_flags&PF_HUP) && rw)
		return(1);
	r = 0;
	s = dvi();
	switch (rw) {
	case FREAD:
		if ((tp->t_state&ISOPEN) && tp->t_outq.c_cc && !(tp->t_state&TTSTOP)) {
			r = 1;
			break;
		}
	case 0:
		if ((tp->t_state&ISOPEN) && (pti->pt_flags&PF_PKT) && pti->pt_send) {
			r = 1;
			break;
		}
		if ((p = pti->pt_selr) != NULL && p != u.u_procp && p->p_wchan == (caddr_t)&selwait)
			pti->pt_flags |= PF_RCOLL;
		else
			pti->pt_selr = u.u_procp;
		break;
	case FWRITE:
		if ((tp->t_state&ISOPEN) && !ptcfull(tp)) {
			r = 1;
			break;
		}
		if ((p = pti->pt_selw) != NULL && p != u.u_procp && p->p_wchan == (caddr_t)&selwait)
			pti->pt_flags |= PF_WCOLL;
		else
			pti->pt_selw = u.u_procp;
	}
	rvi(s);
	return(r);
}

/* ---------------------------------------- both */

ptcioctl(dev, cmd, addr, flag)
dev_t dev;
caddr_t addr;
{
	register struct tty *tp;
	register struct pt_ioctl *pti;
	register struct cblock *cp;
	int on;

	tp = &pt_tty[minor(dev)];
	pti = &pt_ioctl[minor(dev)];
	switch (cmd) {
	case TIOCPKT:
		if (copyin(addr, (caddr_t)&on, sizeof(on))) {
			u.u_error = EFAULT;
			return;
		}
		if (on)
			pti->pt_flags |= PF_PKT;
		else
			pti->pt_flags &= ~PF_PKT;
		return;
	/* these wait until the output is gone, and it is this process that would fetch it */
	case TCSETAW:
	case TCSETAF:
	case TCSBRK:
	case TIOCSETP:
		while ((cp = getcb(&tp->t_outq)) != NULL)
			putcf(cp);
	}
	ptsioctl(dev, cmd, addr, flag);
}

ptsioctl(dev, cmd, addr, flag)
dev_t dev;
caddr_t addr;
{
	register struct tty *tp;
	register struct pt_ioctl *pti;
	register stop;

	if (cmd == TIOCSETD) {			/* no network over a pseudo terminal */
		u.u_error = ENOTTY;
		return;
	}
	tp = &pt_tty[minor(dev)];
	pti = &pt_ioctl[minor(dev)];
	ttiocom(tp, cmd, addr, flag);
	/* telnetd wants to know whether ^S and ^Q stop the output */
	stop = tp->t_iflag&IXON;
	if (pti->pt_flags&PF_NOSTOP) {
		if (stop) {
			pti->pt_send &= ~TIOCPKT_NOSTOP;
			pti->pt_send |= TIOCPKT_DOSTOP;
			pti->pt_flags &= ~PF_NOSTOP;
			ptcwake(tp, FREAD);
		}
	} else if (!stop) {
		pti->pt_send &= ~TIOCPKT_DOSTOP;
		pti->pt_send |= TIOCPKT_NOSTOP;
		pti->pt_flags |= PF_NOSTOP;
		ptcwake(tp, FREAD);
	}
}
