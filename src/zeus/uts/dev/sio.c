/*
 * terminal driver: the Z80 SIO and, on the HPCPU, the 8530 SCC
 */

char siowstr[] = "@[$]sio.c		Rev : 4.18	06/16/84 12:42:33";

#include <sys/param.h>
#include <sys/conf.h>
#include <sys/dir.h>
#include <sys/state.h>
#include <sys/mmu.h>
#include <sys/s.out.h>
#include <sys/signal.h>
#include <sys/user.h>
#include <sys/ioctl.h>
#include <sys/tty.h>
#include <sys/sysinfo.h>
#include <sys/systm.h>
#include <sys/file.h>
#include <sys/scc.h>

#define	CTL	0x0004		/* the control port of a channel */
#define	CHA	0xfffd		/* channel A */
#define	CHB	0x0002		/* channel B */

#define	RCVRDY	0x01
#define	XMTRDY	0x04
#define	DCD	0x08
#define	CTS	0x20
#define	BREAK	0x80

#define	INTS	(RXIEAS|TXIE)

#define	SIORINT	7
#define	SIOXINT	5
#define	SIOSINT	8
#define	SIOEINT	6

#define	SIOBUF	4096		/* characters in sio_buff */
#define	SIOMAX	128		/* of one channel */

/* on the HPCPU the first two channels are the SCC, the SIOs begin at entry 8 */
#define	UNIT(d)		((hpcpu && d > 1) ? d + 6 : d)
#define	SCC(d)		((hpcpu && d <= 1) ? 1 : 0)
#define	RETI(a, f)	if (f) outb(a|CTL, RSTIUS); else outb((a|CTL)&CHA, RSTIUS)

extern ttrstrt();
extern int last_int_serv;
extern unsigned char hpcpu;
extern struct tty sio[];
extern struct {
	unsigned sio;
	unsigned ctc;
} sioaddrs[];
extern unsigned siovec;
extern unsigned nsiochan;
extern int console;
extern int ttlowat[];

int sioproc();
int mdmchk();

static long sioset = 0;
static caddr_t msgbufp = msgbuf;
static unsigned speed[16][2] = {
	0, 0,
	0, 0x5fe,
	0, 0x3fe,
	0xaf, 0x2b8,
	0x8f, 0x239,
	0x80, 0x1fe,
	0x60, 0x17e,
	0x40, 0xfe,
	0x20, 0x7e,
	0x10, 0x3e,
	0x0c, 0x28,
	0x08, 0x1e,
	0x04, 0x0e,
	0x02, 0x06,
	0x01, 0x02,
	0x01, 0x02,
};
static unsigned char bauds[] = { B9600+1, B9600, B1200, B300 };
static unsigned char siotab[24] = {
	RSTEXT|SPR4, X64CLK|TWOSB, SPR3, RX8BITS|RXEN, SPR5, DTRON|TX8BITS|TXEN|RTSON,
	SPR2, 0, RSTEXT|SPR1, PARSPL, RSTEXT, RSTEXT,
};
static unsigned char scctab[24] = {
	0, 0, SPR2, 0x20, SPR3, RX8BITS|RXEN, SPR4, X16CLK|ONESB, SPR5, DTRON|TX8BITS|TXEN|RTSON,
	SPR11, 0x56, SPR12, 0, SPR13, 0, SPR14, 1, SPR1, 0, SPR9, SCCMIE|SCCVIS, RSTEXT, RSTEXT,
};
/* the places of the write registers 1 .. 5 in siotab and scctab, and their values, for a SIO [0] and the SCC [1].
   odd form: the index is "wr1[sccflg] | 0" everywhere, only that gives the registers of the original (what was or-ed there is not known) */
static unsigned char wr1[2] = { 9, 19 };
static unsigned char wr2[2] = { 7, 3 };
static unsigned char wr3[2] = { 3, 5 };
static unsigned char wr4[2] = { 1, 7 };
static unsigned char wr5[2] = { 5, 9 };
static unsigned char intl[2] = { INTS|PARSPL, INTS };
static unsigned char intm[2] = { INTS|PARSPL|EXTIE, INTS|EXTIE };
static unsigned char into[2] = { PARSPL, 0 };
static unsigned char rsta[2] = { 0x18, RSTCHA };
static unsigned char rstb[2] = { 0x18, RSTCHB };
static int sio_cnt[32] = { 0 };
char *panicstr;
long siohor;
long siosor;
int sio_cfree = SIOBUF;
int sio_inx;
int sio_outx;
unsigned sio_buff[SIOBUF];
int sio_inproc;
static long brkflag = 0;
#ifdef INET
long ovrflag = 0;		/* slfast.s asks for them */
long brkpend = 0;
#else
static long ovrflag = 0;
static long brkpend = 0;
#endif

sioopen(dev, flag)
dev_t dev;
{
	register d, sw, addr, x;
	register struct tty *tp;
	int s;
	char unit;

	tp = &sio[(d = minor(dev))];
	unit = UNIT(d);
	addr = sioaddrs[unit].sio;
	if (!(tp->t_state & (ISOPEN|WOPEN))) {
		if (ttchkopen()) {
			u.u_error = ENXIO;
			return;
		}
		tp->t_proc = sioproc;
		ttinit(tp);
		if (sioset & (1L<<d))
			tp->t_cflag &= ~CLOCAL;
		else
			tp->t_cflag |= CLOCAL;
		sw = in(0xffc1) >> 4;
		if (hpcpu == 0)
			sw = ~sw;
		sw &= 3;
		sw = bauds[sw];
		tp->t_cflag &= ~CBAUD;
		tp->t_cflag |= sw;
		sioparam(d);
	}
	s = dvi();
	tp->t_state |= CARR_ON;
	if (!(tp->t_cflag & CLOCAL) && !(inb(addr|CTL) & DCD))
		tp->t_state &= ~CARR_ON;
	if (!(flag & FNDELAY))
		while (!(tp->t_state & CARR_ON)) {
			tp->t_state |= WOPEN;
			sleep(&tp->t_canq, TTIPRI);
		}
	rvi(s);
	(*linesw[tp->t_line].l_open)(tp);
}

sioclose(dev, flag)
dev_t dev;
{
	register struct tty *tp;
	register addr, d;
	char sccflg, unit;

	tp = &sio[(d = minor(dev))];
	unit = UNIT(d);
	addr = sioaddrs[unit].sio;
	sccflg = SCC(minor(dev));
	ttchkclose();
	(*linesw[tp->t_line].l_close)(tp);
	if (tp->t_cflag & HUPCL) {
		outb(addr|CTL, RSTEXT);
		outb(addr|CTL, SPR5);
		outb(addr|CTL, TX8BITS|TXEN);
		outb(addr|CTL, RSTEXT);
		outb(addr|CTL, SPR1);
		outb(addr|CTL, into[sccflg]);
	}
}

sioread(dev)
dev_t dev;
{
	register struct tty *tp;

	tp = &sio[minor(dev)];
	(*linesw[tp->t_line].l_read)(tp);
}

siowrite(dev)
dev_t dev;
{
	register struct tty *tp;

	tp = &sio[minor(dev)];
	(*linesw[tp->t_line].l_write)(tp);
}

#ifdef INET
sioselect(dev, rw)
dev_t dev;
{
	return(ttselect(&sio[minor(dev)], rw));
}
#endif

sioioctl(dev, cmd, addr, flag)
dev_t dev;
caddr_t addr;
{
	register struct tty *tp;
	int ret;
	long set;
	int y;

	dev = minor(dev);
	tp = &sio[dev];
	switch (cmd) {
	case TIOCMCG:
		if (copyout(&sioset, addr, 4)) {
			u.u_error = EFAULT;
			return;
		}
		return(0);
	case TIOCMCS:
		if (copyin(addr, &set, 4)) {
			u.u_error = EFAULT;
			return;
		}
		siomset(set);
		return(0);
	default:
		ret = ttiocom(tp, cmd, addr, flag);
		if (sioset & (1L<<(tp-sio)))
			tp->t_cflag &= ~CLOCAL;
		else
			tp->t_cflag |= CLOCAL;
		if (ret)
			sioparam(dev);
	}
}

long siogcr;
#ifdef INET
extern int slrgot;
#endif

/*
 * receiver: the characters go into sio_buff, sio_procin hands them on
 */
siorint(state)
struct state *state;
{
	register d, c;
	register struct tty *tp;
	register addr;
	long mask;
	char sccflg, unit;

	last_int_serv = SIORINT;
	d = ((minor(state->s_eventid) - siovec) / 8) ^ 1;
	unit = UNIT(d);
	tp = &sio[d];
	addr = sioaddrs[unit].sio;
	sccflg = SCC(d);
	mask = 1L << d;
	if (panicstr == 0) {
#ifdef INET
		while ((c = slrgot) || (inb(addr|CTL) & RCVRDY)) {
			if (c) {		/* slfast.s has fetched it */
				slrgot = 0;
				c &= 0xff;
			} else
				c = inb(addr);
#else
		while (inb(addr|CTL) & RCVRDY) {
			c = inb(addr);
#endif
			if (!(tp->t_state & (WOPEN|ISOPEN)))
				continue;
			if (sio_cfree == 0) {
				ovrflag |= mask;
				siosor++;
				continue;
			}
			if (sio_cnt[d] == SIOMAX) {
				ovrflag |= mask;
				siosor++;
				continue;
			}
			sio_cnt[d]++;
			if (brkpend & mask) {
				sio_buff[sio_inx] = (d << 10) | CHERROR;
				sio_inx++;
				sio_inx &= SIOBUF-1;
				sio_cfree--;
				brkpend &= ~mask;
				if (sio_cfree == 0) {
					ovrflag |= mask;
					siosor++;
					continue;
				}
				if (sio_cnt[d] == SIOMAX) {
					ovrflag |= mask;
					siosor++;
					continue;
				}
				sio_cnt[d]++;
			}
			if (ovrflag & mask) {
				c |= CHERROR;
				ovrflag &= ~mask;
			}
			sio_buff[sio_inx] = (d << 10) | c;
			sio_inx++;
			sio_inx &= SIOBUF-1;
			sio_cfree--;
		}
	}
	RETI(addr, sccflg);
	if (sio_inproc == 0)
		sio_procin();
}

/*
 * transmitter; state 0: called by putchar
 */
sioxint(state)
struct state *state;
{
	register d, addr;
	register struct tty *tp;
	register dev;
	char sccflg, unit;

	last_int_serv = SIOXINT;
	if (state == 0) {
		dev = console;
		tp = &sio[(d = minor(dev))];
		unit = UNIT(d);
		addr = sioaddrs[unit].sio;
	} else {
		d = ((minor(state->s_eventid) - siovec) / 8) ^ 1;
		unit = UNIT(d);
		tp = &sio[d];
		addr = sioaddrs[unit].sio;
	}
	sccflg = SCC(d);
	outb(addr|CTL, RSTTXI);
	if (!panicstr) {
		if (tp->t_state & TTXON) {
			outb(addr, CSTART);
			tp->t_state &= ~TTXON;
		}
		if (tp->t_state & TTXOFF) {
			outb(addr, CSTOP);
			tp->t_state &= ~TTXOFF;
		}
		if (tp->t_state & BUSY) {
			tp->t_state &= ~BUSY;
			sioproc(tp, T_OUTPUT);
		}
	}
	RETI(addr, sccflg);
}

/*
 * special receive condition
 */
siosint(state)
struct state *state;
{
	register c, d;
	register struct tty *tp;
	register addr;
	char rr1, sccflg, unit;
	long mask;

	last_int_serv = SIOSINT;
	d = ((minor(state->s_eventid) - siovec) / 8) ^ 1;
	unit = UNIT(d);
	tp = &sio[d];
	addr = sioaddrs[unit].sio;
	sccflg = SCC(d);
	c = d << 10;
	outb(addr|CTL, RSTEXT);
	outb(addr|CTL, SPR1);
	rr1 = inb(addr|CTL);
	if (rr1 & 0x20) {
		c |= CHERROR;
		siohor++;
	} else {
		if (rr1 & 0x10)
			c |= PERROR;
		if (rr1 & 0x40)
			c |= CHERROR;
	}
	mask = 1L << d;
	if (sio_cfree == 0) {
		ovrflag |= mask;
		siosor++;
	} else if (sio_cnt[d] == SIOMAX) {
		ovrflag |= mask;
		siosor++;
	} else {
		sio_cnt[d]++;
		if (ovrflag & mask) {
			ovrflag &= ~mask;
			c |= CHERROR;
		}
		sio_buff[sio_inx] = inb(addr) | c;
		sio_inx++;
		sio_inx &= SIOBUF-1;
		sio_cfree--;
	}
	RETI(addr, sccflg);
	outb(addr|CTL, ERRRST);
	if (sio_inproc == 0)
		sio_procin();
}

/*
 * external/status interrupt: the modem lines, break
 */
sioeint(state)
struct state *state;
{
	register d, addr;
	register struct tty *tp;
	char rr0;
	long mask;
	char sccflg, unit;

	last_int_serv = SIOEINT;
	d = ((minor(state->s_eventid) - siovec) / 8) ^ 1;
	unit = UNIT(d);
	tp = &sio[d];
	addr = sioaddrs[unit].sio;
	sccflg = SCC(d);
	rr0 = inb(addr|CTL);
	outb(addr|CTL, RSTEXT);
	mask = 1L << d;
	if (rr0 & BREAK)
		brkflag |= mask;
	else if (brkflag & mask) {
		inb(addr);
		brkflag &= ~mask;
		if (sio_cfree == 0) {
			brkpend |= mask;
			siosor++;
		} else if (sio_cnt[d] == SIOMAX) {
			ovrflag |= mask;
			siosor++;
		} else {
			sio_cnt[d]++;
			ovrflag &= ~mask;
			sio_buff[sio_inx] = (d << 10) | CHERROR;
			sio_inx++;
			sio_inx &= SIOBUF-1;
			sio_cfree--;
			if (sio_cnt[d] == SIOMAX) {
				ovrflag |= mask;
				siosor++;
			} else if ((brkpend & mask) && sio_cfree) {
				sio_buff[sio_inx] = (d << 10) | CHERROR;
				sio_inx++;
				sio_inx &= SIOBUF-1;
				sio_cfree--;
				brkpend &= ~mask;
				sio_cnt[d]++;
			}
		}
	}
	if (!(tp->t_cflag & CLOCAL)) {
		if ((rr0 & DCD) ^ (tp->t_state & CARR_ON)) {
			outb(addr|CTL, SPR1);
			outb(addr|CTL, intl[sccflg]);
			RETI(addr, sccflg);
			timeout(mdmchk, tp, 3);
			return;
		}
		if (!(rr0 & CTS))
			tp->t_state &= ~CLR_TS;
		else
			tp->t_state |= CLR_TS;
	}
	RETI(addr, sccflg);
}

sioproc(tp, cmd)
register struct tty *tp;
{
	register ch, d, s, addr;
	char cs, unit;

	d = tp - sio;
	unit = UNIT(d);
	addr = sioaddrs[unit].sio;
	switch (cmd) {

	case T_TIME:
		s = evi();
		switch (tp->t_cflag & CSIZE) {
		case CS5:
			cs = TX5BITS;
			break;
		case CS6:
			cs = TX6BITS;
			break;
		case CS7:
			cs = TX7BITS;
			break;
		case CS8:
			cs = TX8BITS;
			break;
		}
		outb(addr|CTL, RSTEXT);
		outb(addr|CTL, SPR5);
		outb(addr|CTL, cs|DTRON|TXEN|RTSON);
		dvi();
		tp->t_state &= ~TIMEOUT;
		rvi(s);
		goto start;

	case T_WFLUSH:
	case T_RESUME:
		tp->t_state &= ~TTSTOP;
		goto start;

	case T_OUTPUT:
start:
		if (!(inb(addr|CTL) & XMTRDY))
			return;
		s = dvi();
		if (tp->t_state & (TIMEOUT|BUSY)) {
			rvi(s);
			return;
		}
		if (tp->t_state & TTXOFF) {
			tp->t_state |= BUSY;
			tp->t_state &= ~TTXOFF;
			rvi(s);
			outb(addr, CSTOP);
			return;
		}
		if (tp->t_state & TTXON) {
			tp->t_state |= BUSY;
			tp->t_state &= ~TTXON;
			rvi(s);
			outb(addr, CSTART);
			return;
		}
		if (tp->t_state & TTSTOP) {
			rvi(s);
			return;
		}
		if ((tp->t_state & TTIOW) && tp->t_outq.c_cc == 0) {
			tp->t_state &= ~TTIOW;
			wakeup(&tp->t_oflag);
		}
		if ((ch = getc(&tp->t_outq)) >= 0) {
			if ((tp->t_oflag & OPOST) && ch == DELAYDEL) {
				if ((ch = getc(&tp->t_outq)) < 0) {
					rvi(s);
					return;
				}
				if (ch > DELAYDEL) {
					tp->t_state |= TIMEOUT;
					rvi(s);
					timeout(ttrstrt, tp, ch & 0x7f);
					return;
				}
			}
			tp->t_state |= BUSY;
			outb(addr, ch);
		}
		if (tp->t_outq.c_cc <= ttlowat[tp->t_cflag & CBAUD] && (tp->t_state & OASLP)) {
			tp->t_state &= ~OASLP;
			rvi(s);
			wakeup(&tp->t_outq);
#ifdef INET
			if (tp->t_wsel)
				ttwwake(tp);
#endif
			return;
		}
		rvi(s);
#ifdef INET
		if (tp->t_outq.c_cc <= ttlowat[tp->t_cflag & CBAUD]) {
			if (tp->t_wsel)
				ttwwake(tp);
			if (tp->t_line && (tp->t_outq.c_cc == 0 || tp->t_outq.c_cc == ttlowat[tp->t_cflag & CBAUD]))
				(*linesw[tp->t_line].l_start)(tp);
		}
#endif
		return;

	case T_SUSPEND:
		tp->t_state |= TTSTOP;
		return;

	case T_BLOCK:
		tp->t_state &= ~TTXON;
		tp->t_state |= TTXOFF|TBLOCK;
		if (!(tp->t_state & (TIMEOUT|BUSY))) {
			s = evi();
			sioproc(tp, T_OUTPUT);
			rvi(s);
		}
		return;

	case T_RFLUSH:
		if (!(tp->t_state & TBLOCK))
			return;

	case T_UNBLOCK:
		tp->t_state &= ~(TTXOFF|TBLOCK);
		tp->t_state |= TTXON;
		if (!(tp->t_state & (TIMEOUT|BUSY))) {
			s = evi();
			sioproc(tp, T_OUTPUT);
			rvi(s);
		}
		return;

	case T_BREAK:
		tp->t_state |= TIMEOUT;
		s = evi();
		switch (tp->t_cflag & CSIZE) {
		case CS5:
			cs = TX5BITS;
			break;
		case CS6:
			cs = TX6BITS;
			break;
		case CS7:
			cs = TX7BITS;
			break;
		case CS8:
			cs = TX8BITS;
			break;
		}
		outb(addr|CTL, RSTEXT);
		outb(addr|CTL, SPR5);
		outb(addr|CTL, cs|DTRON|SNDBK|TXEN|RTSON);
		timeout(ttrstrt, tp, 15);
		rvi(s);
		return;
	}
}

sioparam(d)
register unsigned d;
{
	register addr;
	register struct tty *tp;
	register i;
	unsigned char tab[24];
	char sccflg, unit;
	int ps;

	tp = &sio[d];
	unit = UNIT(d);
	addr = sioaddrs[unit].sio;
	sccflg = SCC(d);
	if (!(tp->t_cflag & CBAUD)) {	/* hang up */
		outb(addr|CTL, RSTEXT);
		outb(addr|CTL, SPR5);
		outb(addr|CTL, TX8BITS|TXEN);
		outb(addr|CTL, RSTEXT);
		outb(addr|CTL, SPR1);
		if (sccflg)
			outb(addr|CTL, 0);
		else
			outb(addr|CTL, PARSPL);
		if (tp->t_state & CARR_ON) {
			if (tp->t_state & ISOPEN) {
				signal(tp->t_pgrp, SIGHUP);
				ttyflush(tp, T_RESUME);
			}
			tp->t_state &= ~CARR_ON;
		}
		return;
	}
	if (sccflg)
		bcopy(scctab, tab, 24);
	else
		bcopy(siotab, tab, 24);
	if (tp->t_cflag & PARENB)
		tab[wr4[sccflg] | 0] |= PAREN;
	else
		tab[wr4[sccflg] | 0] &= ~PAREN;
	if (!(tp->t_cflag & PARODD))
		tab[wr4[sccflg] | 0] |= PEVEN;
	else
		tab[wr4[sccflg] | 0] &= ~PEVEN;
	if (tp->t_cflag & CSTOPB)
		tab[wr4[sccflg] | 0] = (tab[wr4[sccflg] | 0] & ~TWOSB) | TWOSB;
	else
		tab[wr4[sccflg] | 0] = (tab[wr4[sccflg] | 0] & ~TWOSB) | ONESB;
	if (tp->t_cflag & CREAD)
		tab[wr3[sccflg] | 0] |= RXEN;
	else
		tab[wr3[sccflg] | 0] &= ~RXEN;
	if (tp->t_cflag & CSIZE) {
		tab[wr3[sccflg] | 0] &= ~RX8BITS;
		tab[wr5[sccflg] | 0] &= ~TX8BITS;
	}
	switch (tp->t_cflag & CSIZE) {
	case CS5:
		tab[wr3[sccflg] | 0] |= RX5BITS;
		tab[wr5[sccflg] | 0] |= TX5BITS;
		break;
	case CS6:
		tab[wr3[sccflg] | 0] |= RX6BITS;
		tab[wr5[sccflg] | 0] |= TX6BITS;
		break;
	case CS7:
		tab[wr3[sccflg] | 0] |= RX7BITS;
		tab[wr5[sccflg] | 0] |= TX7BITS;
		break;
	case CS8:
		tab[wr3[sccflg] | 0] |= RX8BITS;
		tab[wr5[sccflg] | 0] |= TX8BITS;
		break;
	}
	i = d >> 1;
	tab[wr2[sccflg] | 0] = (i << 4) + siovec;
	if ((tp->t_cflag & CLOCAL) && (sioset & (1L<<d)))
		sioset &= ~(1L<<d);
	else if (!(tp->t_cflag & CLOCAL) && (sioset & (1L<<d)) == 0)
		sioset |= 1L<<d;
	if ((tp->t_cflag & CLOCAL) && (tp->t_iflag & IGNBRK))
		tab[wr1[sccflg] | 0] = intl[sccflg];
	else
		tab[wr1[sccflg] | 0] = intm[sccflg];
	if (sccflg) {
		tab[13] = speed[tp->t_cflag&CBAUD][sccflg] & 0xff;
		tab[15] = (speed[tp->t_cflag&CBAUD][sccflg] >> 8) & 0xff;
	}
	ps = dvi();
	tp->t_state &= ~BUSY;
	outb(addr|CTL, RSTEXT);
	otirb(addr|CTL, tab, 24);
	outb(addr|CTL, RSTEXT);
	outb(addr|CTL, RSTEXT);
	rvi(ps);
	if ((d & 1) == 0) {
		tp++;
		if (!(tp->t_state & (ISOPEN|WOPEN))) {
			tab[wr1[sccflg] | 0] = into[sccflg];
			tab[wr5[sccflg] | 0] &= ~(DTRON|RTSON);
			ps = dvi();
			outb(addr|CTL|CHB, rstb[sccflg]);
			otirb(addr|CTL|CHB, tab, 24);
			outb(addr|CTL|CHB, RSTEXT);
			outb(addr|CTL|CHB, RSTEXT);
			rvi(ps);
		}
	}
	if (sccflg == 0)
		sioctcinit(d);
}

sioctcinit(d)
register unsigned d;
{
	register addr;
	register struct tty *tp;
	char sccflg, unit;

	unit = UNIT(d);
	addr = sioaddrs[unit].ctc;
	tp = &sio[d];
	outb(addr, 0x47);
	outb(addr, speed[tp->t_cflag&CBAUD][0]);
}

siomset(set)
long set;
{
	register i;
	register struct tty *tp;
	long change;
	int addr;
	char on;
	long m;
	char sccflg, unit;

	change = sioset ^ set;
	for (i = 0; i < nsiochan; i++) {
		tp = &sio[i];
		unit = UNIT(i);
		addr = sioaddrs[unit].sio;
		sccflg = SCC(i);
		m = 1L << i;
		if ((change & m) == 0)
			continue;
		on = ((set & m) == 0) ? 0 : 1;
		if (on)
			sioset |= m;
		else
			sioset &= ~m;
		if (!(tp->t_state & ISOPEN) && !(tp->t_state & WOPEN))
			continue;
		if (on)
			tp->t_cflag &= ~CLOCAL;
		else
			tp->t_cflag |= CLOCAL;
		if (on == 0 && (tp->t_iflag & IGNBRK)) {
			outb(addr|CTL, RSTEXT);
			outb(addr|CTL, SPR1);
			outb(addr|CTL, intl[sccflg]);
		} else {
			outb(addr|CTL, RSTEXT);
			outb(addr|CTL, SPR1);
			outb(addr|CTL, intm[sccflg]);
		}
		if ((tp->t_state & WOPEN) && on == 0) {
			tp->t_state |= CARR_ON;
			wakeup(&tp->t_canq);
		} else if ((tp->t_state & ISOPEN) && on)
			mdmchk(tp);
	}
}

static int first = 1;

putchar(c)
register c;
{
	register addr, x, timo, s;
	struct tty *tp;
	unsigned char tab[24];

	s = dvi();
	tp = &sio[console];
	addr = sioaddrs[console].sio;
	if (first) {
		x = (in(0xffc1) >> 4) & 3;
		if (hpcpu) {
			bcopy(scctab, tab, 24);
			tab[13] = speed[bauds[x]][hpcpu] & 0xff;
			tab[15] = (speed[bauds[x]][hpcpu] >> 8) & 0xff;
			tab[wr2[hpcpu]] = (((unsigned)console >> 1) << 4) + siovec;
			outb(addr|CTL, SPR9);
			outb(addr|CTL, RSTCHA|RSTCHB);
		} else {
			bcopy(siotab, tab, 24);
			x = ~x & 3;
			tab[wr2[hpcpu]] = (((unsigned)console >> 1) << 4) + siovec;
			outb(addr|CTL, 0x18);
		}
		otirb(addr|CTL, tab, 24);
		first = 0;
	}
	if (c != 0 && c != '\r' && c != 0x7f) {
		*msgbufp++ = c;
		if (msgbufp >= &msgbuf[MSGBUFS])
			msgbufp = msgbuf;
	}
	outb(addr|CTL, RSTEXT);
	outb(addr|CTL, SPR1);
	if (hpcpu)
		outb(addr|CTL, 0);
	else
		outb(addr|CTL, PARSPL);
	timo = 30000;
	while ((inb(addr|CTL) & XMTRDY) == 0) {
		if (timo == 0)
			break;
		timo--;
	}
	if (c == 0) {
		outb(addr|CTL, RSTEXT);
		outb(addr|CTL, SPR1);
		if (tp->t_state & (WOPEN|ISOPEN)) {
			if ((tp->t_cflag & CLOCAL) && (tp->t_iflag & IGNBRK))
				outb(addr|CTL, intl[hpcpu]);
			else
				outb(addr|CTL, intm[hpcpu]);
			if (hpcpu) {
				outb(addr|CTL, SPR9);
				outb(addr|CTL, SCCMIE|SCCVIS);
			}
		}
		if (tp->t_state & BUSY)
			sioxint((struct state *)0);
		rvi(s);
		return;
	}
	outb(addr, c);
	if (c == '\n') {
		putchar('\r');
		putchar(0x7f);
		putchar(0x7f);
	}
	putchar(0);			/* no rvi(s): issue #712 */
}

getchar()
{
	register addr, s;
	register struct tty *tp;
	int x1;			/* not used: only the frame shows it */
	char c;

	s = dvi();
	tp = &sio[console];
	addr = sioaddrs[console].sio;
	putchar('?');
	putchar('\b');
	outb(addr|CTL, RSTEXT);
	outb(addr|CTL, SPR1);
	if (hpcpu)
		outb(addr|CTL, 0);
	else
		outb(addr|CTL, PARSPL);
	while (!(inb(addr|CTL) & RCVRDY))
		;
	c = inb(addr);
	putchar(c);
	putchar(0);
	rvi(s);
	return(c & 0x7f);
}

mdmchk(tp)
register struct tty *tp;
{
	register i, addr;
	unsigned char x;
	char sccflg, unit;

	i = tp - sio;
	unit = UNIT(i);
	addr = sioaddrs[unit].sio;
	x = inb(addr|CTL);
	sccflg = SCC(i);
	if (x & DCD) {
		if (!(tp->t_state & CARR_ON)) {
			tp->t_state |= CARR_ON;
			wakeup(&tp->t_canq);
		}
	} else if (tp->t_state & CARR_ON) {
		if (tp->t_state & ISOPEN) {
			signal(tp->t_pgrp, SIGHUP);
			ttyflush(tp, T_RESUME);
		}
		tp->t_state &= ~CARR_ON;
	}
	outb(addr|CTL, RSTEXT);
	outb(addr|CTL, SPR1);
	outb(addr|CTL, intm[sccflg]);
	RETI(addr, sccflg);
}

/*
 * the characters of sio_buff to the line discipline
 */
sio_procin()
{
	register struct tty *tp;
	register c, d;

	sio_inproc++;
	while (sio_cfree < SIOBUF) {
		c = sio_buff[sio_outx];
		sio_outx++;
		d = (c >> 10) & 0x3f;
		tp = &sio[d];
		sio_cnt[d]--;
		c &= 0x3ff;
		sio_outx &= SIOBUF-1;
		sio_cfree++;
		evi();
		(*linesw[tp->t_line].l_input)(tp, (long)c, 0);
		dvi();
	}
	sio_inproc = 0;
}
