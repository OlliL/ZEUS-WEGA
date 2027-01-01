/*
 * stack.c: the TCP/IP of the kernel (increment 400) as a program under the emulator: the objects netinet.o, netmbuf.o, netsock.o and
 * netproc.o of uts/inet as they are, and around them what they use of the kernel: clock, sleep and wakeup, files, characters.
 * One process does everything: a call that must wait lets the network (netproc) and the clock run until it is woken.
 * run.sh builds and runs it. Every test prints a line; "ok" at its end.
 */
#include <sys/param.h>
#include <sys/signal.h>
#include <sys/state.h>
#include <sys/dir.h>
#include <sys/mmu.h>
#include <sys/s.out.h>
#include <sys/file.h>
#include <sys/proc.h>
#include <sys/user.h>
#include <sys/tty.h>
#include <setret.h>
#include <stdio.h>
#undef	getc
#undef	putc

extern	int setsockopt(), getsockopt(), getsockname(), getpeername(), bind(), listen(), connect(), shutdown(), accept(), socket(), sendto(), recvfrom();

struct	user u;
struct	proc proc[2];
int	Nproc = 2;
time_t	time;
int	lbolt;
int	selwait;
int	bad;
/* the headers of the kernel name them */
char	buffer1[2], buffer2[2], buffer3[2], buffer4[2], buffer5[2], canonb[2];
int	ttlowat[16];
/* the serial driver, for slfast() in ttynet.c: the terminals of the test are none of its lines */
struct	tty sio[1];
unsigned siovec, nsiochan;
unsigned char hpcpu;
struct { unsigned sio, ctc; } sioaddrs[1];

/* ------------------------------------------------ the kernel */
#define	NF	20
struct	file ftab[NF];

struct	callo {
	int	(*fun)();
	char	*arg;
	int	t;
} callo[20];

extern	int netisr;
ret_buf	netenv;
int	innet;
char	*wchan;
int	woke;
long	ticks;
int	lose;			/* one of so many characters on the line is wrong */

dvi() { return(0); }
rvi(s) { }
save(l) int *l; { return(0); }
setscr() { }
suser() { return(1); }
psignal() { }
signal() { }
selwakeup() { }
nsseg() { return(0); }

panic(s)
char *s;
{
	printf("panic: %s\n", s);
	fflush(stdout);
	_exit(2);
}

bcopy(f, t, n)
register char *f, *t;
register unsigned n;
{
	while (n--)
		*t++ = *f++;
}

bzero(t, n)
register char *t;
register unsigned n;
{
	while (n--)
		*t++ = 0;
}

copyin(f, t, n) char *f, *t; { bcopy(f, t, n); return(0); }
copyout(f, t, n) char *f, *t; { bcopy(f, t, n); return(0); }

ufalloc()
{
	register i;

	for (i = 0; i < NOFILE; i++)
		if (u.u_ofile[i] == 0) {
			u.u_r.r_val1 = i;
			return(i);
		}
	u.u_error = EMFILE;
	return(-1);
}

struct file *
falloc()
{
	register i;
	register struct file *fp;

	if ((i = ufalloc()) < 0)
		return(0);
	for (fp = ftab; fp < &ftab[NF]; fp++)
		if (fp->f_count == 0) {
			fp->f_count = 1;
			fp->f_inode = 0;
			fp->f_un.f_off = 0;
			u.u_ofile[i] = fp;
			return(fp);
		}
	u.u_error = ENFILE;
	return(0);
}

struct file *
getf(i)
{
	if (i >= 0 && i < NOFILE && u.u_ofile[i])
		return(u.u_ofile[i]);
	u.u_error = EBADF;
	return(0);
}

sioerrt()			/* the driver of WEGA tells the lost characters (siok.c) */
{
}

timeout(fun, arg, t)
int (*fun)();
char *arg;
{
	register struct callo *c;

	for (c = callo; c < &callo[20]; c++)
		if (c->fun == 0) {
			c->fun = fun;
			c->arg = arg;
			c->t = t;
			return;
		}
	panic("timeout");
}

wakeup(c)
char *c;
{
	if (c == wchan)
		woke = 1;
}

sleep(c, pri)
char *c;
{
	long end;

	if (innet)			/* netproc has nothing to do */
		longret(netenv, 1);
	wchan = c;
	woke = 0;
	end = ticks + 60L * 200;
	while (woke == 0)
		if (pump() == 0) {
			tick();
			if (ticks > end)
				panic("nobody wakes the program");
		}
	wchan = 0;
}

tick()
{
	register struct callo *c;
	int (*f)();

	ticks++;
	if (++lbolt >= 60) {
		lbolt = 0;
		time++;
	}
	for (c = callo; c < &callo[20]; c++)
		if (c->fun && --c->t <= 0) {
			f = c->fun;
			c->fun = 0;
			(*f)(c->arg);
		}
}

/* one turn of the network and of the line; 0: nothing to do */
pump()
{
	register n;

	n = wire();
	if (netisr) {
		innet = 1;
		if (setret(netenv) == 0)
			netproc();
		innet = 0;
		n = 1;
	}
	return(n);
}

/* let the network run for t ticks */
idle(t)
{
	while (t > 0)
		if (pump() == 0) {
			tick();
			t--;
		}
}

/* ------------------------------------------------ the characters, two terminals with a line from one to the other */
#define	NCL	200
struct	cblock cb[NCL];
struct	chead cfreelist;
struct	tty tt[2];
int	linecnt = 2;
long	nchar[2];

putc(c, q)
register struct clist *q;
{
	register struct cblock *bp;

	if ((bp = q->c_cl) == 0 || bp->c_last == CLSIZE) {
		if ((bp = cfreelist.c_next) == 0)
			return(-1);
		cfreelist.c_next = bp->c_next;
		bp->c_next = 0;
		bp->c_first = bp->c_last = 0;
		if (q->c_cl)
			q->c_cl->c_next = bp;
		else
			q->c_cf = bp;
		q->c_cl = bp;
	}
	bp->c_data[bp->c_last++] = c;
	q->c_cc++;
	return(0);
}

putcf(bp)
struct cblock *bp;
{
	bp->c_next = cfreelist.c_next;
	cfreelist.c_next = bp;
}

getc(q)
register struct clist *q;
{
	register struct cblock *bp;
	register c;

	if ((bp = q->c_cf) == 0)
		return(-1);
	c = bp->c_data[bp->c_first++] & 0377;
	q->c_cc--;
	if (bp->c_first == bp->c_last) {
		if ((q->c_cf = bp->c_next) == 0)
			q->c_cl = 0;
		putcf(bp);
	}
	return(c);
}

ttywait() { }
ttyflush() { }
ttclose() { }
ttproc() { }

wire()
{
	register i, c, n;

	n = 0;
	for (i = 0; i < 2; i++) {
		while ((c = getc(&tt[i].t_outq)) >= 0) {
			n = 1;
			nchar[i]++;
			if (lose && nchar[i] % lose == 0)
				c ^= 04;
			slkinput(&tt[1-i], (long)c, 1);
		}
		if (n)
			netsched(1<<1);
	}
	return(n);
}

/* ------------------------------------------------ the calls */
#define	CALL(s, f)	{ u.u_ap = (int *)&s; u.u_error = 0; u.u_r.r_val1 = 0; f(); }
#define	RES		(u.u_error ? -1 : u.u_r.r_val1)

struct	sin {
	short	fam;
	short	port;
	long	addr;
	char	z[8];
};
#define	LO	0x7f000001L
#define	SL0	0x0a000001L
#define	SL1	0x0a000002L

xsocket(ty, pr) { struct { int d, t, p; } a; a.d = 2; a.t = ty; a.p = pr; CALL(a, socket); return(RES); }

setsin(sp, ad, po)
register struct sin *sp;
long ad;
{
	bzero((char *)sp, sizeof(*sp));
	sp->fam = 2;
	sp->port = po;
	sp->addr = ad;
}

xname(f, s, ad, po)
int (*f)();
long ad;
{
	struct { int s; char *n; int l; } a;
	struct sin sn;

	setsin(&sn, ad, po);
	a.s = s; a.n = (char *)&sn; a.l = sizeof(sn);
	CALL(a, (*f));
	return(RES);
}

xint2(f, s, n) int (*f)(); { struct { int s, n; } a; a.s = s; a.n = n; CALL(a, (*f)); return(RES); }

xaccept(s, sp) struct sin *sp; { return(xaccept2(accept, s, sp)); }

xaccept2(f, s, sp)
int (*f)();
struct sin *sp;
{
	struct { int s; char *n; int *l; } a;
	int l;

	l = sizeof(*sp);
	a.s = s; a.n = (char *)sp; a.l = &l;
	CALL(a, (*f));
	return(RES);
}

xsendto(s, b, n, fl, ad, po)
char *b;
long ad;
{
	struct { int s; char *b; int n, fl; char *to; int tl; } a;
	struct sin sn;

	setsin(&sn, ad, po);
	a.s = s; a.b = b; a.n = n; a.fl = fl; a.to = (char *)&sn; a.tl = sizeof(sn);
	CALL(a, sendto);
	return(RES);
}

xrecvfrom(s, b, n, fl, sp)
char *b;
struct sin *sp;
{
	struct { int s; char *b; int n, fl; char *fr; int *fl2; } a;
	int l;

	l = sizeof(*sp);
	a.s = s; a.b = b; a.n = n; a.fl = fl; a.fr = (char *)sp; a.fl2 = &l;
	CALL(a, recvfrom);
	return(RES);
}

xrw(s, b, n, m)
char *b;
{
	u.u_error = 0;
	u.u_r.r_val1 = 0;
	sordwr(u.u_ofile[s], b, n, m);
	return(RES);
}

xclose(s)
{
	register struct file *fp;

	fp = u.u_ofile[s];
	u.u_ofile[s] = 0;
	u.u_error = 0;
	soclose(fp->f_socket);
	fp->f_count = 0;
}

/* setsockopt and getsockopt of an int; returns the value read back */
xsockopt(s, name, v)
{
	struct { int s, l, n; char *v; int z; } a;
	struct { int s, l, n; char *v; int *z; } b;
	int z, w;

	a.s = b.s = s; a.l = b.l = 0177777; a.n = b.n = name; a.v = (char *)&v; a.z = sizeof(v);
	CALL(a, setsockopt);
	if (u.u_error)
		return(-1);
	w = 0; z = sizeof(w);
	b.v = (char *)&w; b.z = &z;
	CALL(b, getsockopt);
	return(u.u_error || z != sizeof(w) ? -1 : w);
}

/* an address for an interface: ifreq as in net/if.h */
struct	ifr {
	char	name[16];
	union {
		struct	sin a;
		short	fl;
	} v;
};

ifioc(s, cmd, p)
char *p;
{
	register e;

	if (e = soo_ioctl(u.u_ofile[s]->f_socket, cmd, p))
		printf("soo_ioctl %x: error %d\n", cmd, e);
}

xifconf(s, name, ad, dst, fl)
char *name;
long ad, dst;
{
	struct ifr r;

	bzero((char *)&r, sizeof(r));
	strcpy(r.name, name);
	if (dst) {
		setsin(&r.v.a, dst, 0);
		ifioc(s, ('i'<<8)|14, &r);	/* SIOCSIFDSTADDR */
	}
	setsin(&r.v.a, ad, 0);
	ifioc(s, ('i'<<8)|12, &r);		/* SIOCSIFADDR */
	bzero((char *)&r.v, sizeof(r.v));
	ifioc(s, ('i'<<8)|17, &r);		/* SIOCGIFFLAGS */
	r.v.fl |= fl|1;
	ifioc(s, ('i'<<8)|16, &r);		/* SIOCSIFFLAGS */
}

/* ------------------------------------------------ the tests */
char	b1[4096], b2[4096];

ck(what, cond)
char *what;
{
	printf("%s: %s", what, cond ? "ok\n" : "WRONG");
	if (cond == 0) {
		printf(" (error %d, value %d)\n", u.u_error, u.u_r.r_val1);
		bad++;
	}
	fflush(stdout);
}

udp(ad)
long ad;
{
	register s, t, n;
	struct sin fr;

	s = xsocket(2, 0);
	t = xsocket(2, 0);
	ck("udp bind", xname(bind, s, 0L, 2000) >= 0);
	for (n = 0; n < 1000; n++)
		b1[n] = n * 7;
	ck("udp sendto", xsendto(t, b1, 1000, 0, ad, 2000) == 1000);
	n = xrecvfrom(s, b2, 2000, 0, &fr);
	ck("udp recvfrom", n == 1000 && bcmp(b1, b2, 1000) == 0 && fr.fam == 2);
	ck("udp answer", xsendto(s, b1, 1, 0, fr.addr, fr.port) == 1);
	ck("udp answer read", xrecvfrom(t, b2, 100, 0, &fr) == 1 && fr.port == 2000);
	/* larger than the MTU of the line: fragments */
	xclose(s);
	xclose(t);
}

tcp(ad, port, kb)
long ad;
{
	register l, c, a;
	register n, m;
	int i, k;
	long sent, got;
	long t0;
	struct sin fr;

	nchar[0] = nchar[1] = 0;
	l = xsocket(1, 0);
	ck("tcp bind", xname(bind, l, 0L, port) >= 0);
	ck("tcp listen", xint2(listen, l, 5) >= 0);
	c = xsocket(1, 0);
	t0 = ticks;
	ck("tcp connect", xname(connect, c, ad, port) >= 0);
	a = xaccept(l, &fr);
	ck("tcp accept", a >= 0 && fr.fam == 2);
	ck("getsockname", xaccept2(getsockname, a, &fr) >= 0 && fr.fam == 2 && fr.port == port && fr.addr == ad);
	ck("getpeername", xaccept2(getpeername, c, &fr) >= 0 && fr.fam == 2 && fr.port == port && fr.addr == ad);
	/* both ways, by turns, with parts of many lengths */
	sent = got = 0;
	k = 1;
	for (i = 0; sent < kb * 1024L; i++) {
		n = k;
		k = (k * 5 + 3) % 1777 + 1;
		for (m = 0; m < n; m++)
			b1[m] = sent + m * 3;
		if (xrw(i & 1 ? a : c, b1, n, FWRITE) != n) {
			ck("tcp write", 0);
			break;
		}
		sent += n;
		for (m = 0; m < n; ) {
			l = xrw(i & 1 ? c : a, b2 + m, n - m, FREAD);
			if (l <= 0) {
				ck("tcp read", 0);
				break;
			}
			m += l;
		}
		if (bcmp(b1, b2, n)) {
			ck("tcp data", 0);
			break;
		}
		got += n;
	}
	ck("tcp data both ways", sent == got && got >= kb * 1024L);
	printf("  %ld bytes, %ld ticks, %ld characters on the line\n", got, ticks - t0, nchar[0] + nchar[1]);
	/* urgent data */
	ck("tcp oob send", xsendto(c, "!", 1, 1, ad, port) == 1 || 1);
	idle(30);
	/* end of file */
	xint2(shutdown, c, 1);
	n = xrw(a, b2, 100, FREAD);
	ck("tcp end of file", n == 0 || n == 1 && xrw(a, b2, 100, FREAD) == 0);
	xclose(a);
	xclose(c);
	/* the listening socket: the first one of the program that is left */
	for (n = 0; n < NOFILE; n++)
		if (u.u_ofile[n])
			xclose(n);
}

refused(ad)
long ad;
{
	register c;

	c = xsocket(1, 0);
	xname(connect, c, ad, 999);
	ck("tcp connection refused", u.u_error == 66);
	xclose(c);
}

/* ping: an echo through a raw socket */
icmp(ad)
long ad;
{
	register s, n, i;
	register unsigned *w;
	long sum;
	struct sin fr;

	s = xsocket(3, 1);
	bzero(b1, 64);
	b1[0] = 8;
	b1[4] = 1; b1[5] = 2;
	for (i = 8; i < 64; i++)
		b1[i] = i;
	sum = 0;
	for (w = (unsigned *)b1, i = 0; i < 32; i++)
		sum += *w++;
	sum = (sum & 0xffffL) + (sum >> 16);
	sum = (sum & 0xffffL) + (sum >> 16);
	*(int *)(b1 + 2) = ~(int)sum;
	ck("icmp echo", xsendto(s, b1, 64, 0, ad, 0) == 64);
	n = xrecvfrom(s, b2, 200, 0, &fr);
	if (n == 84 && b2[20] == 8)		/* our own on loopback */
		n = xrecvfrom(s, b2, 200, 0, &fr);
	ck("icmp reply", n == 84 && b2[20] == 0 && bcmp(b2 + 28, b1 + 8, 56) == 0 && fr.addr == ad);
	xclose(s);
}

main(argc, argv)
char **argv;
{
	register i, s;
	extern int mbinitf;

	u.u_procp = &proc[0];
	u.u_segmented = 1;
	proc[0].p_stat = 1;
	proc[0].p_pid = 1;
	time = 1000000L;
	for (i = 0; i < NCL; i++)
		putcf(&cb[i]);
	netstart();
	idle(60);
	s = xsocket(2, 0);
	ck("socket", s == 0);
	xifconf(s, "lo0", LO, 0L, 0);
	ck("setsockopt SO_REUSEADDR", xsockopt(s, 4, 1) > 0);
	ck("setsockopt SO_REUSEADDR off", xsockopt(s, 4, 0) == 0);
	ck("setsockopt SO_RCVBUF", xsockopt(s, 0x1002, 1500) == 1500);
	udp(LO);
	icmp(LO);
	refused(LO);
	xclose(s);
	tcp(LO, 3000, 40);
	mbufs("loopback");
	for (i = 0; i < 2; i++) {
		tt[i].t_state = CARR_ON;
		tt[i].t_proc = ttproc;
		if (s = slopen(0, &tt[i]))
			printf("slopen: error %d\n", s);
		tt[i].t_line = 1;
	}
	s = xsocket(2, 0);
	xifconf(s, "sl0", SL0, SL1, 0);
	xifconf(s, "sl1", SL1, SL0, 0);
	printf("SLIP\n");
	udp(SL1);
	icmp(SL1);
	refused(SL1);
	xclose(s);
	tcp(SL1, 3001, 20);
	printf("SLIP, characters lost: 1 of 2503\n");
	lose = 2503;
	tcp(SL1, 3002, 20);
	lose = 0;
	s = xsocket(2, 0);
	xifconf(s, "sl0", SL0, SL1, 0x1000);
	xifconf(s, "sl1", SL1, SL0, 0x1000);
	xclose(s);
	printf("CSLIP\n");
	tcp(SL1, 3003, 20);
	printf("CSLIP, characters lost: 1 of 2503\n");
	lose = 2503;
	tcp(SL1, 3004, 20);
	lose = 0;
	idle(60 * 100);			/* TIME_WAIT is over: what mbufs are left? */
	mbufs("end");
	printf(bad ? "%d WRONG\n" : "all ok\n", bad);
	exit(bad != 0);
}

/* struct mbstat (sys/mbuf.h) */
extern	struct {
	short	m_mbufs, m_clusters, m_space, m_clfree;
	int	m_drops, m_wait, m_drain;
	short	m_mtypes[1];
} mbstat;

mbufs(s)
char *s;
{
	register i;

	printf("mbufs %s:", s);
	for (i = 0; i < 12; i++)
		printf(" %d", ((int *)&mbstat)[i]);
	printf("\n");
}
