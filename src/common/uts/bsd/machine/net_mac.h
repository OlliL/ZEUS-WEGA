/*
 * net_mac.h: the calls from the network into the kernel and back. On the PDP-11 each one leads from one address space
 * into another (pdp/net_mac.h); here they are plain calls. The names are those of 2.11BSD.
 */

struct	file *getf(), *falloc();

struct	socket *asoqremque();
#define	ASOQREMQUE(so, n)		asoqremque(so, n)
#define	B_TO_Q(cp, cc, q)		slbtoq(cp, cc, q)
#define	CONNWHILE(so)			connwhile(so)
#define	FPFETCH(fp, fpp)		(*(fpp) = *(fp), (fp)->f_count)
#define	FPFLAGS(fp, set, clear)		((fp)->f_flag = ((fp)->f_flag | (set)) & ~(clear))
#define	GSIGNAL(pgrp, sig)		signal(pgrp, sig)
struct	mbuf *m_free();
#define	M_FREE(m)			m_free(m)
#define	M_FREEM(m)			m_freem(m)
#define	NETCOPYOUT(from, to, len)	netcopyout(from, to, len)
struct	proc *netpfind();
#define	NETPFIND(pid)			netpfind(pid)
#define	NETPSIGNAL(p, sig)		psignal(p, sig)
#define	NETSTART()			netstart()
#define	PUTC(c, p)			putc((char)(c), p)
#define	SELWAKEUP(p, coll)		selwakeup(p, (long)(coll))
#define	SLEEP(chan, pri)		sleep((caddr_t)(chan), pri)
#define	SOACC1(so)			soacc1(so)
#define	SOACCEPT(so, nam)		soaccept(so, nam)
#define	SOBIND(so, nam)			sobind(so, nam)
#define	SOCLOSE(so)			soclose(so)
#define	SOCON1(so, nam)			soconnect(so, nam)
#define	SOCON2(so1, so2)		soconnect2(so1, so2)
#define	SOCREATE(dom, aso, type, proto)	socreate(dom, aso, type, proto)
#define	SOGETNAM(so, m)			sogetnam(so, m)
#define	SOGETOPT(so, level, name, mp)	sogetopt(so, level, name, mp)
#define	SOGETPEER(so, m)		sogetpeer(so, m)
#define	SOLISTEN(so, backlog)		solisten(so, backlog)
#define	SOO_IOCTL(fp, cmd, data)	soo_ioctl((fp)->f_socket, cmd, data)
#define	SOO_SELECT(fp, which)		soo_select((fp)->f_socket, which)
#define	SOO_STAT(so, ub)		soo_stat(so, ub)
#define	SORECEIVE(so, aname, uiop, flags, rightsp)	soreceive(so, aname, uiop, flags, rightsp)
#define	SOSEND(so, nam, uiop, flags, rights)	sosend(so, nam, uiop, flags, rights)
#define	SOSETOPT(so, level, name, m0)	sosetopt(so, level, name, m0)
#define	SOSHUTDOWN(so, how)		soshutdown(so, how)
#define	TIMEOUT(fun, arg, t)		nettimeo(fun, (caddr_t)(arg), t)
#define	TTSTART(tp)			(*(tp)->t_proc)(tp, T_OUTPUT)
#define	UNPUTC(p)			slunput(p)
#define	WAKEUP(chan)			wakeup((caddr_t)(chan))
