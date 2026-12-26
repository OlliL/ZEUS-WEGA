/*
 * Copyright (c) 1987 Regents of the University of California.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms are permitted
 * provided that this notice is preserved and that due credit is given
 * to the University of California at Berkeley. The name of the University
 * may not be used to endorse or promote products derived from this
 * software without specific prior written permission. This software
 * is provided ``as is'' without express or implied warranty.
 *
 *	@(#)if_sl.c	7.6.1.1 (Berkeley) 3/15/88
 */

/*
 * Serial Line interface
 *
 * Rick Adams
 * Center for Seismic Studies
 * 1300 N 17th Street, Suite 1450
 * Arlington, Virginia 22209
 * (703)276-7900
 * rick@seismo.ARPA
 * seismo!rick
 *
 * Pounded on heavily by Chris Torek (chris@mimsy.umd.edu, umcp-cs!chris).
 * N.B.: this belongs in netinet, not net, the way it stands now.
 * Should have a link-layer type designation, but wouldn't be
 * backwards-compatible.
 *
 * Converted to 4.3BSD Beta by Chris Torek.
 * Other changes made at Berkeley, based in part on code by Kirk Smith.
 */

/* $Header: /usr/src/sys/net/RCS/if_sl.c,v 1.1 88/08/18 00:28:00 bin Exp Locker: bin $ */
/* from if_sl.c,v 1.11 84/10/04 12:54:47 rick Exp */

#include "sl.h"
#if NSL > 0

#include "param.h"
#include "mbuf.h"
#include "buf.h"
#include "dk.h"
#include "domain.h"
#include "protosw.h"
#include "socket.h"
#include "ioctl.h"
#include "file.h"
#include "tty.h"
#include "errno.h"

#include "if.h"
#include "netisr.h"
#include "route.h"
#if INET
#include "../netinet/in.h"
#include "../netinet/in_systm.h"
#include "../netinet/in_var.h"
#include "../netinet/ip.h"
#endif
#ifdef Z8000
#include "slcompress.h"
#endif

/*
 * N.B.: SLMTU is now a hard limit on input packet size.
 * SLMTU must be <= CLBYTES - sizeof(struct ifnet *).
 */
#define	SLMTU	1006
#define	SLIP_HIWAT	500	/* don't start a new packet if HIWAT on queue */
#define	CLISTRESERVE	200	/* Can't let clists get too low */

struct sl_softc {
	struct	ifnet sc_if;	/* network-visible interface */
	short	sc_flags;	/* see below */
	short	sc_ilen;	/* length of input-packet-so-far */
	struct	tty *sc_ttyp;	/* pointer to tty structure */
	char	*sc_mp;		/* pointer to next available buf char */
	char	*sc_buf;	/* input buffer */
#ifdef Z8000
	char	*sc_beg;	/* where a packet begins in it: with IFF_LINK0 there is room for a head in front */
#endif
} sl_softc[NSL];

/* flags */
#define	SC_ESCAPED	0x0001	/* saw a FRAME_ESCAPE */

#define FRAME_END	 	0300		/* Frame End */
#define FRAME_ESCAPE		0333		/* Frame Esc */
#define TRANS_FRAME_END	 	0334		/* transposed frame end */
#define TRANS_FRAME_ESCAPE 	0335		/* transposed frame esc */

#ifdef Z8000
#define	TS_CARR_ON	CARR_ON
#define	SLHEAD		128	/* the largest head of IP and TCP, MAX_HDR */
#define	SLSTART(sc)	((sc)->sc_buf + sizeof(struct ifnet *) + ((sc)->sc_if.if_flags&IFF_LINK0 ? SLHEAD : 0))

static struct slcompress sl_comp[NSL];	/* CSLIP; 4 KB each */

#define	SLIPMTU		296	/* the largest we send: a third of a second at 9600 baud */
#else
#define t_sc T_LINEP
#endif

int sloutput(), slioctl(), slopen(), sltioctl();

/*
 * Called from boot code to establish sl interfaces.
 */
slattach()
{
	register struct sl_softc *sc;
	register int i = 0;

	for (sc = sl_softc; i < NSL; sc++) {
		sc->sc_if.if_name = "sl";
		sc->sc_if.if_unit = i++;
#ifdef Z8000
		sc->sc_if.if_mtu = SLIPMTU;
#else
		sc->sc_if.if_mtu = SLMTU;
#endif
		sc->sc_if.if_flags = IFF_POINTOPOINT;
		sc->sc_if.if_ioctl = slioctl;
		sc->sc_if.if_output = sloutput;
		sc->sc_if.if_snd.ifq_maxlen = IFQ_MAXLEN;
		if_attach(&sc->sc_if);
	}
}

/*
 * Line specific open routine.
 * Attach the given tty to the first available sl unit.
 */
/* ARGSUSED */
slopen(dev, tp)
	dev_t dev;
	register struct tty *tp;
{
	struct sl_softc *sc;
	register int nsl;

#ifdef DONE_IN_KERNEL_STUB
	if (!suser())
		return (EPERM);
	if (tp->t_line == SLIPDISC)
		return (EBUSY);
#endif

	for (nsl = 0, sc = sl_softc; nsl < NSL; nsl++, sc++)
		if (sc->sc_ttyp == NULL) {
			sc->sc_flags = 0;
			sc->sc_ilen = 0;
			if (slinit(sc) == 0)
				return (ENOBUFS);
#ifdef Z8000
			sc->sc_mp = sc->sc_beg = SLSTART(sc);
			sl_compress_init(&sl_comp[nsl]);
#endif
#ifdef Z8000
			tp->t_sc = (caddr_t)sc;
#else
			mtkd(&tp->t_sc, sc);
#endif
			sc->sc_ttyp = tp;
#ifdef DONE_IN_KERNEL_STUB
			ttyflush(tp, FREAD | FWRITE);
#endif
			return (0);
		}

	return (ENXIO);
}

/*
 * Line specific close routine.
 * Detach the tty from the sl unit.
 * Mimics part of ttyclose().
 */
slclose(tp)
	struct tty *tp;
{
	register struct sl_softc *sc;
	int s;

#ifdef DONE_IN_KERNEL_STUB
	ttywflush(tp);
	tp->t_line = 0;
#endif
	s = splimp();		/* paranoid; splnet probably ok */
	sc = (struct sl_softc *)mfkd(&tp->t_sc);
	if (sc != NULL) {
		if_down(&sc->sc_if);
		sc->sc_ttyp = NULL;
#ifdef Z8000
		tp->t_sc = NULL;
#else
		mtkd(&tp->t_sc, 0);
#endif
		MCLFREE((struct mbuf *)sc->sc_buf);
		sc->sc_buf = 0;
	}
	splx(s);
}

/*
 * Line specific (tty) ioctl routine.
 * Provide a way to get the sl unit number.
 */
/* ARGSUSED */
sltioctl(tp, cmd, data, flag)
	struct tty *tp;
	caddr_t data;
{

	if (cmd == TIOCGETD) {
#ifdef Z8000
		*(int *)data = ((struct sl_softc *)tp->t_sc)->sc_if.if_unit;
#else
		mtkd(data,
		    ((struct sl_softc *)mfkd(&tp->t_sc))->sc_if.if_unit);
#endif
		return (0);
	}
	return (-1);
}

/*
 * Queue a packet.  Start transmission if not active.
 */
sloutput(ifp, m, dst)
	register struct ifnet *ifp;
	register struct mbuf *m;
	struct sockaddr *dst;
{
	register struct sl_softc *sc;
	long lval;
	int s;

	/*
	 * `Cannot happen' (see slioctl).  Someday we will extend
	 * the line protocol to support other address families.
	 */
	if (dst->sa_family != AF_INET) {
		printf("sl%d: af%d not supported\n", ifp->if_unit,
			dst->sa_family);
		m_freem(m);
		return (EAFNOSUPPORT);
	}

	sc = &sl_softc[ifp->if_unit];
	if (sc->sc_ttyp == NULL) {
		m_freem(m);
		return (ENETDOWN);	/* sort of */
	}
#ifdef Z8000
	lval = sc->sc_ttyp->t_state;
#else
	cpfromkern(&sc->sc_ttyp->t_state, &lval, 4);
#endif
	if ((lval & TS_CARR_ON) == 0) {
		m_freem(m);
		return (EHOSTUNREACH);
	}
	s = splimp();
	if (IF_QFULL(&ifp->if_snd)) {
		IF_DROP(&ifp->if_snd);
		splx(s);
		m_freem(m);
		sc->sc_if.if_oerrors++;
		return (ENOBUFS);
	}
	IF_ENQUEUE(&ifp->if_snd, m);
	if (mfkd(&sc->sc_ttyp->t_outq.c_cc) == 0) {
		splx(s);
		slstart(sc->sc_ttyp);
	} else
		splx(s);
	return (0);
}

/*
 * Start output on interface.  Get another datagram
 * to send from the interface queue and map it to
 * the interface before starting output.
 */
slstart(tp)
	register struct tty *tp;
{
	register struct sl_softc *sc;
	register struct mbuf *m;
	register int len;
	register u_char *cp;
	int nd, np, n, s, t, c_cc;
#ifndef Z8000
	char sup_clist[MLEN];
#endif
	struct mbuf *m2;
#ifndef Z8000
	extern int cfreecount;
#endif

	sc = (struct sl_softc *)mfkd(&tp->t_sc);
	for (;;) {
		/*
		 * If there is more in the output queue, just send it now.
		 * We are being called in lieu of ttstart and must do what
		 * it would.
		 */
		if ((c_cc = mfkd(&tp->t_outq.c_cc)) > 0)
			TTSTART(tp);
		if (c_cc > SLIP_HIWAT)
			return;

		/*
		 * This happens briefly when the line shuts down.
		 */
		if (sc == NULL)
			return;

		/*
		 * If system is getting low on clists
		 * and we have something running already, stop here.
		 */
#ifdef Z8000
		if (c_cc && cbavail(CLISTRESERVE + SLMTU) == 0)
#else
		if (mfkd(&cfreecount) < CLISTRESERVE + SLMTU && c_cc)
#endif
			return;

		/*
		 * Get a packet and send it to the interface.
		 */
		s = splimp();
		IF_DEQUEUE(&sc->sc_if.if_snd, m);
		splx(s);
		if (m == NULL)
			return;
#ifdef Z8000
		if ((sc->sc_if.if_flags & IFF_LINK0) && mtod(m, struct ip *)->ip_p == IPPROTO_TCP) {
			t = sl_compress_tcp(m, mtod(m, struct ip *), &sl_comp[sc - sl_softc], 1);
			*mtod(m, u_char *) |= t;
		}
#endif

		/*
		 * The extra FRAME_END will start up a new packet, and thus
		 * will flush any accumulated garbage.  We do this whenever
		 * the line may have been idle for some time.
		 */
		if (c_cc == 0)
			(void) PUTC(FRAME_END, &tp->t_outq);

		while (m) {
			cp = mtod(m, u_char *);
			len = m->m_len;
			while (len > 0) {
				/*
				 * Find out how many bytes in the string we can
				 * handle without doing something special.
				 */
				nd = locc(FRAME_ESCAPE, len, cp);
				np = locc(FRAME_END, len, cp);
				n = len - MAX(nd, np);
				/*
				 * Put n characters into the tty output
				 * queue.  We do it in chunks of MLEN, using
				 * the supervisor stack to copy into kernel
				 * space.
				 */
#ifdef Z8000
				if (n) {
					if (B_TO_Q((char *)cp, n, &tp->t_outq))
						break;
					len -= n;
					cp += n;
					n = 0;
				}
#else
				while (n) {
					t = n > MLEN ? MLEN : n;
					bcopy((char *)cp, sup_clist, t);
					if (B_TO_Q(sup_clist, t, &tp->t_outq))
						break;
					len -= t;
					cp += t;
					n -= t;
				}
#endif
				if (n)
					break;
				/*
				 * If there are characters left in the mbuf,
				 * the first one must be special..
				 * Put it out in a different form.
				 */
				if (len) {
					if (PUTC(FRAME_ESCAPE, &tp->t_outq))
						break;
					if (PUTC(*cp == FRAME_ESCAPE ?
					   TRANS_FRAME_ESCAPE : TRANS_FRAME_END,
					   &tp->t_outq)) {
						(void) UNPUTC(&tp->t_outq);
						break;
					}
					cp++;
					len--;
				}
			}
			MFREE(m, m2);
			m = m2;
		}

		if (PUTC(FRAME_END, &tp->t_outq)) {
			/*
			 * Not enough room.  Remove a char to make room
			 * and end the packet normally.
			 * If you get many collisions (more than one or two
			 * a day) you probably do not have enough clists
			 * and you should increase "nclist" in param.c.
			 */
			(void) UNPUTC(&tp->t_outq);
			(void) PUTC(FRAME_END, &tp->t_outq);
			sc->sc_if.if_collisions++;
		} else
			sc->sc_if.if_opackets++;
	}
}

#ifdef Z8000
/*
 * Called by netproc: the queue of a line runs low. In 2.11BSD the transmitter interrupt calls slstart itself; here it would
 * hold off the receivers too long, and could meet a slstart of a system call.
 */
slrun()
{
	register struct sl_softc *sc;

	for (sc = sl_softc; sc < &sl_softc[NSL]; sc++)
		if (sc->sc_ttyp != NULL)
			slstart(sc->sc_ttyp);
}

#endif
#ifdef Z8000
/*
 * Where slfast.s finds sc_flags, sc_ilen and sc_mp of this line.
 */
caddr_t
slfields(tp)
	struct tty *tp;
{

	return ((caddr_t)&((struct sl_softc *)tp->t_sc)->sc_flags);
}

#endif
slinit(sc)
	register struct sl_softc *sc;
{
	struct mbuf *p;

	if (sc->sc_buf == (char *) 0) {
		MCLALLOC(p, 1);
		if (p) {
			sc->sc_buf = (char *)p;
			sc->sc_mp = sc->sc_buf + sizeof(struct ifnet *);
		} else {
			printf("sl%d: can't allocate buffer\n", sc - sl_softc);
			sc->sc_if.if_flags &= ~IFF_UP;
			return (0);
		}
	}
	return (1);
}

/*
 * Copy data buffer to mbuf chain; add ifnet pointer ifp.
 */
struct mbuf *
sl_btom(sc, len, ifp)
	struct sl_softc *sc;
	register int len;
	struct ifnet *ifp;
{
	register caddr_t cp;
	register struct mbuf *m, **mp;
	register unsigned count;
	struct mbuf *top = NULL;

#ifdef Z8000
	cp = sc->sc_mp;			/* slinput has put it to the begin of the packet */
#else
	cp = sc->sc_buf + sizeof(struct ifnet *);
#endif
	mp = &top;
	while (len > 0) {
		MGET(m, M_DONTWAIT, MT_DATA);
		if ((*mp = m) == NULL) {
			m_freem(top);
			return (NULL);
		}
		if (ifp)
			m->m_off += sizeof(ifp);
		/*
		 * If we have at least NBPG bytes,
		 * allocate a new page.  Swap the current buffer page
		 * with the new one.  We depend on having a space
		 * left at the beginning of the buffer
		 * for the interface pointer.
		 */
		if (len >= NBPG) {
			MCLGET(m);
			if (m->m_len == CLBYTES) {
				cp = mtod(m, char *);
				m->m_off = (caddr_t)sc->sc_buf - (caddr_t)m;
				sc->sc_buf = cp;
				if (ifp) {
					m->m_off += sizeof(ifp);
					count = MIN(len,
					    CLBYTES - sizeof(struct ifnet *));
				} else
					count = MIN(len, CLBYTES);
				goto nocopy;
			}
		}
		if (ifp)
			count = MIN(len, MLEN - sizeof(ifp));
		else
			count = MIN(len, MLEN);
		bcopy(cp, mtod(m, caddr_t), count);
nocopy:
		m->m_len = count;
		if (ifp) {
			m->m_off -= sizeof(ifp);
			m->m_len += sizeof(ifp);
			*mtod(m, struct ifnet **) = ifp;
			ifp = NULL;
		}
		cp += count;
		len -= count;
		mp = &m->m_next;
	}
	return (top);
}

#ifdef Z8000
/*
 * A packet that does not begin like one of IP: with compressed heads make a normal one of it (as slinput of 4.4BSD).
 * Its length then; 0: nothing to use.
 */
slhead(sc)
	register struct sl_softc *sc;
{
	register int c;

	/* sc_beg: IFF_LINK0 has just been set, no room for the head yet */
	if ((sc->sc_if.if_flags & IFF_LINK0) == 0 || sc->sc_ilen < 3 || sc->sc_beg != SLSTART(sc))
		return (0);
	c = *sc->sc_mp & 0xf0;
	if (c & 0x80)
		c = TYPE_COMPRESSED_TCP;
	else if (c == TYPE_UNCOMPRESSED_TCP) {
		*sc->sc_mp &= 0x4f;
		if (sc->sc_ilen < 40)
			return (0);
	}
	return (sl_uncompress_tcp((u_char **)&sc->sc_mp, sc->sc_ilen, c, &sl_comp[sc - sl_softc]));
}

#endif
/*
 * tty interface receiver interrupt.
 */
slinput(c, tp)
	register int c;
	register struct tty *tp;
{
	register struct sl_softc *sc;
	register struct mbuf *m;
	int s;

#ifdef notdef
	tk_nin++;
#endif
	sc = (struct sl_softc *)mfkd(&tp->t_sc);
	if (sc == NULL)
		return;

	c &= 0xff;
	if (sc->sc_flags & SC_ESCAPED) {
		sc->sc_flags &= ~SC_ESCAPED;
		switch (c) {

		case TRANS_FRAME_ESCAPE:
			c = FRAME_ESCAPE;
			break;

		case TRANS_FRAME_END:
			c = FRAME_END;
			break;

		default:
			sc->sc_if.if_ierrors++;
#ifdef Z8000
			sl_comp[sc - sl_softc].flags |= SLF_TOSS;
			goto newpack;
#else
			sc->sc_mp = sc->sc_buf + sizeof(struct ifnet *);
			sc->sc_ilen = 0;
			return;
#endif
		}
	} else {
		switch (c) {

		case FRAME_END:
			if (sc->sc_ilen == 0)	/* ignore */
				return;
#ifdef Z8000
			sc->sc_mp = sc->sc_beg;
			if ((*sc->sc_mp & 0xf0) != TYPE_IP && (sc->sc_ilen = slhead(sc)) <= 0) {
				sc->sc_if.if_ierrors++;
				goto newpack;
			}
#endif
			m = sl_btom(sc, sc->sc_ilen, &sc->sc_if);
			if (m == NULL) {
				sc->sc_if.if_ierrors++;
#ifdef Z8000
				goto newpack;	/* the next one does not go behind it */
#else
				return;
#endif
			}
#ifndef Z8000
			sc->sc_mp = sc->sc_buf + sizeof(struct ifnet *);
			sc->sc_ilen = 0;
#endif
			sc->sc_if.if_ipackets++;
			s = splimp();
			if (IF_QFULL(&ipintrq)) {
				IF_DROP(&ipintrq);
				sc->sc_if.if_ierrors++;
				m_freem(m);
			} else {
				IF_ENQUEUE(&ipintrq, m);
				schednetisr(NETISR_IP);
			}
			splx(s);
#ifdef Z8000
		newpack:
			sc->sc_mp = sc->sc_beg = SLSTART(sc);
			sc->sc_ilen = 0;
#endif
			return;

		case FRAME_ESCAPE:
			sc->sc_flags |= SC_ESCAPED;
			return;
		}
	}
#ifdef Z8000
	if (++sc->sc_ilen > SLMTU || sc->sc_mp >= sc->sc_buf + CLBYTES) {
		sc->sc_if.if_ierrors++;
		sl_comp[sc - sl_softc].flags |= SLF_TOSS;
		sc->sc_mp = sc->sc_beg = SLSTART(sc);
#else
	if (++sc->sc_ilen > SLMTU) {
		sc->sc_if.if_ierrors++;
		sc->sc_mp = sc->sc_buf + sizeof(struct ifnet *);
#endif
		sc->sc_ilen = 0;
		return;
	}
	*sc->sc_mp++ = c;
}

/*
 * Process an ioctl request.
 */
slioctl(ifp, cmd, data)
	register struct ifnet *ifp;
	int cmd;
	caddr_t data;
{
	register struct ifaddr *ifa = (struct ifaddr *)data;
	int s = splimp(), error = 0;

	switch (cmd) {

	case SIOCSIFADDR:
		if (ifa->ifa_addr.sa_family == AF_INET)
			ifp->if_flags |= IFF_UP;
		else
			error = EAFNOSUPPORT;
		break;

	case SIOCSIFDSTADDR:
		if (ifa->ifa_addr.sa_family != AF_INET)
			error = EAFNOSUPPORT;
		break;

	default:
		error = EINVAL;
	}
	splx(s);
	return (error);
}
#endif
