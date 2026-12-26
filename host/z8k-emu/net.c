/* net.c - the system calls of the network, 128 to 153 (ZEUS/WEGA 4.0, src/common/uts/net/netsys.c, sigbsd.c), on the sockets of the
 * host: the arguments stand in the memory of the guest, their address is in r0 (rr0). Also the signals of sigaction (sig.c) and
 * /dev/ptypN, /dev/ttypN on a pseudo terminal of the host. Not here: what looks at the interfaces and routes (EADDRNOTAVAIL), raw
 * sockets as far as the host refuses them. */
#include "wega.h"
#include <sys/socket.h>
#include <sys/select.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#ifdef __linux__
#include <termio.h>
#endif

int net_on;				/* a call of the network was made, or Z8K_NET is set: signals up to 26, the numbers of its errors */
static unsigned char nbio[256];		/* FIONBIO is set: EWOULDBLOCK instead of EAGAIN */

/* the errors from 40 on (sys/neterr.h) */
int net_errno(int fd, int e)
{
	static const int tab[] = { EINPROGRESS, 41, EALREADY, 42, ENOTSOCK, 43, EDESTADDRREQ, 44, EMSGSIZE, 45, EPROTOTYPE, 46,
		ENOPROTOOPT, 47, EPROTONOSUPPORT, 48, ESOCKTNOSUPPORT, 49, EOPNOTSUPP, 50, EPFNOSUPPORT, 51, EAFNOSUPPORT, 52,
		EADDRINUSE, 53, EADDRNOTAVAIL, 54, ENETDOWN, 55, ENETUNREACH, 56, ENETRESET, 57, ECONNABORTED, 58, ECONNRESET, 59,
		ENOBUFS, 60, EISCONN, 61, ENOTCONN, 62, ESHUTDOWN, 63, ETOOMANYREFS, 64, ETIMEDOUT, 65, ECONNREFUSED, 66,
		EHOSTDOWN, 67, EHOSTUNREACH, 68, 0 };
	int i;
	if (!net_on) return e;
	if ((e == EAGAIN || e == EWOULDBLOCK) && fd >= 0 && fd < 256 && nbio[fd]) return 40;
	for (i = 0; tab[i]; i += 2) if (tab[i] == e) return tab[i + 1];
	return e;
}

static int res(Z8K *c, int fd, long v) { return v < 0 ? sc_err(c, net_errno(fd, errno)) : sc_ok(c, v); }

void net_dup(int from, int to) { if (from >= 0 && from < 256 && to >= 0 && to < 256) nbio[to] = nbio[from]; }
void net_close(int fd) { if (fd >= 0 && fd < 256) nbio[fd] = 0; }

/* ---------------------------------------------------------------- the arguments */
typedef struct { Z8K *c; Ad at; } Mem;

static int m_int(Mem *m) { int v = (int16_t)gw(m->c, m->at); m->at.off += 2; return v; }
static uint32_t gl(Z8K *c, Ad a) { uint32_t h = gw(c, a); a.off += 2; return h << 16 | gw(c, a); }
static uint32_t m_long(Mem *m) { uint32_t v = gl(m->c, m->at); m->at.off += 4; return v; }
static Ad m_ptr(Mem *m)
{
	Ad p = m->at;
	if (m->c->segmode) { uint32_t v = m_long(m); p.seg = v >> 24 & 0x7F; p.off = v & 0xFFFF; }
	else p.off = (uint16_t)m_int(m);
	return p;
}
static int isnull(Z8K *c, Ad p) { return p.off == 0 && (!c->segmode || p.seg == 0); }

/* struct sockaddr: the family is a number of 2 bytes */
static socklen_t addr_in(Z8K *c, Ad p, int n, struct sockaddr_in *s)
{
	uint8_t b[16];
	memset(s, 0, sizeof *s); memset(b, 0, sizeof b);
	gread(c, p, b, n < 16 ? n : 16);
	s->sin_family = b[0] << 8 | b[1];
	memcpy(&s->sin_port, b + 2, 2); memcpy(&s->sin_addr, b + 4, 4);
	return sizeof *s;
}
static void addr_out(Z8K *c, Ad p, Ad pl, const struct sockaddr_in *s)
{
	uint8_t b[16] = { 0 };
	int n;
	if (isnull(c, p) || isnull(c, pl)) return;
	b[0] = s->sin_family >> 8; b[1] = s->sin_family;
	memcpy(b + 2, &s->sin_port, 2); memcpy(b + 4, &s->sin_addr, 4);
	n = gw(c, pl);
	gwrite(c, p, b, n < 16 ? n : 16);
	gputw(c, pl, 16);
}

/* ---------------------------------------------------------------- pseudo terminals */
static char ptsn[16][64];

static int pty_no(const char *g)
{
	const char *d = "0123456789abcdef", *q;
	if ((strncmp(g, "/dev/ptyp", 9) && strncmp(g, "/dev/ttyp", 9)) || !g[9] || g[10] || !(q = strchr(d, g[9]))) return -1;
	return q - d;
}

/* stat of the name g, or fstat of a descriptor that is one of them (ttyname looks for the i-node): 1 and the i-node of the name */
int net_stat(const char *g, int fd, struct stat *st)
{
	char nm[24], b[1100], *t;
	int n = -1;
	if (!net_on) return 0;
	if (g) n = pty_no(g);
	else if (isatty(fd) && (t = ttyname(fd)) != NULL)
		for (n = 15; n >= 0 && strcmp(ptsn[n], t); n--) ;
	if (n < 0) return 0;
	snprintf(nm, sizeof nm, "/dev/%cty%c%x", g ? g[5] : 't', 'p', n);
	if (g && g[5] == 'p') snprintf(nm, sizeof nm, "/dev/ptyp%x", n);
	if (stat(hostpath(nm, b, sizeof b), st) < 0 && stat("/dev/null", st) < 0) return 0;
	st->st_mode = S_IFCHR | (st->st_mode & 07777);
	st->st_rdev = 0;
	return 1;
}

int net_open(const char *g)	/* -2: another file */
{
	int n = pty_no(g), fd;
	if (n < 0) return -2;
	if (g[5] == 'p') {
		if ((fd = posix_openpt(O_RDWR | O_NOCTTY)) < 0) return -errno;
		if (grantpt(fd) < 0 || unlockpt(fd) < 0) { close(fd); return -EIO; }
		snprintf(ptsn[n], sizeof ptsn[n], "%s", ptsname(fd));
		return fd;
	}
	if (!ptsn[n][0]) return -EIO;
	fd = open(ptsn[n], O_RDWR);
	return fd < 0 ? -errno : fd;
}

#define TC(n) ('t' << 8 | (n))
int net_ttyioctl(Z8K *c, int fd, unsigned cmd, Ad p)	/* the calls a program of the network makes on a pseudo terminal */
{
#ifdef __linux__
	struct termio t;
	uint8_t b[18];
	int i, fl;
	if (!net_on || !isatty(fd) || ioctl(fd, TCGETA, &t) < 0) return -ENOTTY;
	switch (cmd) {
	case 'T' << 8 | 1:	/* TCGETA */
		b[0] = t.c_iflag >> 8; b[1] = t.c_iflag; b[2] = t.c_oflag >> 8; b[3] = t.c_oflag;
		b[4] = t.c_cflag >> 8; b[5] = t.c_cflag; b[6] = t.c_lflag >> 8; b[7] = t.c_lflag; b[8] = 0;
		memcpy(b + 9, t.c_cc, 8); b[17] = 0;
		gwrite(c, p, b, 18);
		return 0;
	case 'T' << 8 | 2: case 'T' << 8 | 3: case 'T' << 8 | 4:	/* TCSETA, W, F */
		gread(c, p, b, 18);
		t.c_iflag = b[0] << 8 | b[1]; t.c_oflag = b[2] << 8 | b[3]; t.c_lflag = b[6] << 8 | b[7];
		memcpy(t.c_cc, b + 9, 8);
		return ioctl(fd, cmd == ('T' << 8 | 2) ? TCSETA : cmd == ('T' << 8 | 3) ? TCSETAW : TCSETAF, &t) < 0 ? -errno : 0;
	case TC(8):	/* TIOCGETP */
		fl = 0;
		if (t.c_lflag & ECHO) fl |= 010;
		if (t.c_iflag & ICRNL) fl |= 020;
		if (!(t.c_lflag & ICANON)) fl |= t.c_lflag & ISIG ? 02 : 040;
		b[0] = b[1] = 13; b[2] = t.c_cc[2]; b[3] = t.c_cc[3]; b[4] = 0; b[5] = fl | 0300;
		gwrite(c, p, b, 6);
		return 0;
	case TC(9): case TC(10):	/* TIOCSETP, TIOCSETN */
		gread(c, p, b, 6);
		fl = b[4] << 8 | b[5];
		t.c_iflag = fl & 040 ? 0 : IXON | IGNBRK | (fl & 020 ? ICRNL : 0);
		t.c_oflag = fl & 040 ? 0 : OPOST | (fl & 020 ? ONLCR : 0);
		t.c_lflag = (fl & 010 ? ECHO : 0) | (fl & 040 ? 0 : ISIG | ECHOE | ECHOK | (fl & 02 ? 0 : ICANON));
		t.c_cc[2] = b[2]; t.c_cc[3] = b[3];
		if (fl & 042) { t.c_cc[4] = 1; t.c_cc[5] = 0; } else { t.c_cc[4] = 4; t.c_cc[5] = 0; }
		return ioctl(fd, cmd == TC(9) ? TCSETAF : TCSETA, &t) < 0 ? -errno : 0;
	case TC(17):	/* TIOCSETC */
		gread(c, p, b, 6);
		t.c_cc[0] = b[0]; t.c_cc[1] = b[1];
		return ioctl(fd, TCSETA, &t) < 0 ? -errno : 0;
	case TC(18):	/* TIOCGETC */
		b[0] = t.c_cc[0]; b[1] = t.c_cc[1]; b[2] = 021; b[3] = 023; b[4] = 4; b[5] = 0377;
		gwrite(c, p, b, 6);
		return 0;
	case TC(0): gputw(c, p, 0); return 0;	/* TIOCGETD */
	case TC(1): return gw(c, p) ? -ENXIO : 0;	/* TIOCSETD */
	case TC(16): return ioctl(fd, TCFLSH, 2) < 0 ? -errno : 0;	/* TIOCFLUSH */
	case TC(112): i = gw(c, p); return ioctl(fd, TIOCPKT, &i) < 0 ? -errno : 0;
	case TC(103): case TC(104): {
		struct winsize w;
		if (cmd == TC(103)) {
			gread(c, p, b, 8);
			w.ws_row = b[0] << 8 | b[1]; w.ws_col = b[2] << 8 | b[3]; w.ws_xpixel = w.ws_ypixel = 0;
			return ioctl(fd, TIOCSWINSZ, &w) < 0 ? -errno : 0;
		}
		if (ioctl(fd, TIOCGWINSZ, &w) < 0) return -errno;
		memset(b, 0, 8);
		b[0] = w.ws_row >> 8; b[1] = w.ws_row; b[2] = w.ws_col >> 8; b[3] = w.ws_col;
		gwrite(c, p, b, 8);
		return 0; }
	}
#endif
	return -ENOTTY;
}

/* ---------------------------------------------------------------- the calls */
static int n_select(Z8K *c, Mem *m)
{
	int n = m_int(m), i, k, r, tmo;
	Ad p[3], pt;
	fd_set s[3];
	uint32_t w[3];
	struct timeval tv;
	for (i = 0; i < 3; i++) p[i] = m_ptr(m);
	pt = m_ptr(m);
	if (n > 32) n = 32;
	for (i = 0; i < 3; i++) {
		FD_ZERO(&s[i]);
		w[i] = isnull(c, p[i]) ? 0 : gl(c, p[i]);
		for (k = 0; k < n; k++) if (w[i] >> k & 1) FD_SET(k, &s[i]);
	}
	tmo = !isnull(c, pt);
	if (tmo) { tv.tv_sec = (int32_t)gl(c, pt); pt.off += 4; tv.tv_usec = (int32_t)gl(c, pt); }
	r = select(n, &s[0], &s[1], &s[2], tmo ? &tv : NULL);
	if (r < 0) return res(c, -1, r);
	for (i = 0; i < 3; i++) {
		if (isnull(c, p[i])) continue;
		for (w[i] = k = 0; k < n; k++) if (FD_ISSET(k, &s[i])) w[i] |= (uint32_t)1 << k;
		gputl(c, p[i], w[i]);
	}
	return sc_ok(c, r);
}

static int n_ioctl(Z8K *c, Mem *m)
{
	int fd = m_int(m), v, k;
	uint32_t cmd = m_long(m);
	Ad p = m_ptr(m);
	if (fcntl(fd, F_GETFD) < 0) return sc_err(c, EBADF);
	switch (cmd & 0xFFFF) {
	case 'f' << 8 | 1: fcntl(fd, F_SETFD, FD_CLOEXEC); return sc_ok(c, 0);
	case 'f' << 8 | 2: fcntl(fd, F_SETFD, 0); return sc_ok(c, 0);
	case 'f' << 8 | 126:	/* FIONBIO */
		v = gw(c, p);
		if (fd < 256) nbio[fd] = v != 0;
		k = fcntl(fd, F_GETFL);
		fcntl(fd, F_SETFL, v ? k | O_NONBLOCK : k & ~O_NONBLOCK);
		return sc_ok(c, 0);
	case 'f' << 8 | 127:	/* FIONREAD: a long */
		if (ioctl(fd, FIONREAD, &v) < 0) return res(c, fd, -1);
		gputl(c, p, v);
		return sc_ok(c, 0);
	case 's' << 8 | 7:	/* SIOCATMARK */
		if ((v = sockatmark(fd)) < 0) return res(c, fd, -1);
		gputw(c, p, v);
		return sc_ok(c, 0);
	case 's' << 8 | 8:	/* SIOCSPGRP */
		v = (int16_t)gw(c, p);
		return res(c, fd, fcntl(fd, F_SETOWN, v == gpid(getpid()) ? getpid() : v < 0 ? -hostpid(-v) : hostpid(v)));
	}
	if ((cmd >> 8 & 0xFF) == 'i' || (cmd >> 8 & 0xFF) == 'r') return sc_err(c, 54);
	k = devioctl(c, fd, cmd & 0xFFFF, p);
	if (k == -ENOTTY) k = net_ttyioctl(c, fd, cmd & 0xFFFF, p);
	return k < 0 ? sc_err(c, -k) : sc_ok(c, k);
}

static int n_sockopt(Z8K *c, Mem *m, int set)
{
	static const int tab[] = { 1, SO_DEBUG, 4, SO_REUSEADDR, 8, SO_KEEPALIVE, 16, SO_DONTROUTE, 32, SO_BROADCAST, 0x100, SO_OOBINLINE,
		0x1001, SO_SNDBUF, 0x1002, SO_RCVBUF, 0x1007, SO_ERROR, 0x1008, SO_TYPE, 0 };
	int fd = m_int(m), lev = (uint16_t)m_int(m), op = (uint16_t)m_int(m), i, v = 0;
	Ad p = m_ptr(m), pl = p;
	socklen_t l = sizeof v;
	if (!set) pl = m_ptr(m);
	if (lev == 0xFFFF) {
		if (op == 0x80) return sc_ok(c, 0);	/* SO_LINGER */
		for (i = 0; tab[i] && tab[i] != op; i += 2) ;
		if (!tab[i]) return sc_err(c, 47);
		lev = SOL_SOCKET; op = tab[i + 1];
	} else if (lev == 6)
		lev = IPPROTO_TCP;
	else
		return sc_err(c, 47);
	if (set) {
		v = isnull(c, p) ? 0 : (int16_t)gw(c, p);
		i = setsockopt(fd, lev, op, &v, sizeof v);
		if (i < 0 && op == SO_DEBUG && errno == EACCES) i = 0;	/* the host wants the super-user for it */
		return res(c, fd, i);
	}
	if (getsockopt(fd, lev, op, &v, &l) < 0) return res(c, fd, -1);
	if (op == SO_ERROR) v = net_errno(-1, v);
	gputw(c, p, v); gputw(c, pl, 2);
	return sc_ok(c, 0);
}

int net_call(Z8K *c, unsigned n)
{
	static unsigned char buf[65536];
	Mem m;
	struct sockaddr_in s;
	socklen_t l = sizeof s;
	int fd, len, fl, k, st;
	Ad p, q, r;

	net_on = 1;
	m.c = c;
	if (c->segmode) { m.at.seg = c->r[0] >> 8 & 0x7F; m.at.off = c->r[1]; }
	else { Args a = { c, 0 }; m.at = a_ptr(&a); }
	memset(&s, 0, sizeof s);
	switch (n) {
	case 128:	/* socket */
		fd = m_int(&m); k = m_int(&m); len = m_int(&m);
		if (fd != 2) return sc_err(c, 48);
		return res(c, -1, socket(AF_INET, k, len));
	case 129: case 132:	/* bind, connect */
		fd = m_int(&m); p = m_ptr(&m); len = m_int(&m);
		l = addr_in(c, p, len, &s);
		if (n == 129) return res(c, fd, bind(fd, (struct sockaddr *)&s, l));
		if ((k = connect(fd, (struct sockaddr *)&s, l)) < 0 && errno == EAGAIN) errno = EINPROGRESS;
		return res(c, fd, k);
	case 130: fd = m_int(&m); return res(c, fd, listen(fd, m_int(&m)));
	case 131:	/* accept */
		fd = m_int(&m); p = m_ptr(&m); q = m_ptr(&m);
		k = accept(fd, (struct sockaddr *)&s, &l);
		if (k >= 0) addr_out(c, p, q, &s);
		return res(c, fd, k);
	case 133: fd = m_int(&m); return res(c, fd, shutdown(fd, m_int(&m)));
	case 135: case 136:	/* send, sendto */
		fd = m_int(&m); p = m_ptr(&m); len = (uint16_t)m_int(&m); fl = m_int(&m);
		gread(c, p, buf, len);
		if (c->efault) return sc_err(c, EFAULT);
		fl = (fl & 1 ? MSG_OOB : 0) | (fl & 2 ? MSG_PEEK : 0);
		if (n == 135) return res(c, fd, send(fd, buf, len, fl));
		q = m_ptr(&m);
		l = addr_in(c, q, m_int(&m), &s);
		return res(c, fd, sendto(fd, buf, len, fl, (struct sockaddr *)&s, l));
	case 138: case 139:	/* recv, recvfrom */
		fd = m_int(&m); p = m_ptr(&m); len = (uint16_t)m_int(&m); fl = m_int(&m);
		q = r = p;
		if (n == 139) { q = m_ptr(&m); r = m_ptr(&m); }
		k = recvfrom(fd, buf, len, (fl & 1 ? MSG_OOB : 0) | (fl & 2 ? MSG_PEEK : 0), (struct sockaddr *)&s, &l);
		if (k < 0) return res(c, fd, k);
		gwrite(c, p, buf, k);
		if (n == 139) addr_out(c, q, r, &s);
		return sc_ok(c, k);
	case 141: return n_sockopt(c, &m, 1);
	case 142: return n_sockopt(c, &m, 0);
	case 143: case 144:	/* getsockname, getpeername */
		fd = m_int(&m); p = m_ptr(&m); q = m_ptr(&m);
		k = n == 143 ? getsockname(fd, (struct sockaddr *)&s, &l) : getpeername(fd, (struct sockaddr *)&s, &l);
		if (k >= 0) addr_out(c, p, q, &s);
		return res(c, fd, k);
	case 145: return n_select(c, &m);
	case 146: {	/* sigaction */
		uint32_t h = 0, mask = 0, oh, om;
		k = m_int(&m); p = m_ptr(&m); q = m_ptr(&m);
		if (!isnull(c, p)) { h = gl(c, p); p.off += 4; mask = gl(c, p); p.off += 4; }
		if ((k = sig_action(k, isnull(c, p) ? -1 : 1, h, mask, &oh, &om))) return sc_err(c, k);
		if (!isnull(c, q)) { gputl(c, q, oh); q.off += 4; gputl(c, q, om); q.off += 4; gputw(c, q, 0); }
		return sc_ok(c, 0); }
	case 147: {	/* sigprocmask */
		uint32_t old;
		k = m_int(&m); p = m_ptr(&m); q = m_ptr(&m);
		old = sig_procmask(isnull(c, p) ? 0 : k, isnull(c, p) ? 0 : gl(c, p));
		if (!isnull(c, q)) gputl(c, q, old);
		return sc_ok(c, 0); }
	case 149: p = m_ptr(&m); sig_suspend(gl(c, p)); return sc_err(c, EINTR);
	case 150: return n_ioctl(c, &m);
	case 151: {	/* wait3 */
		pid_t pid;
		p = m_ptr(&m); fl = m_int(&m);
		pid = waitpid(-1, &st, fl & 1 ? WNOHANG : 0);
		if (pid < 0) return res(c, -1, -1);
		if (pid == 0) return sc_ok(c, 0);
		kiddel(pid);
		if (!isnull(c, p)) gputw(c, p, wstat(st));
		return sc_ok(c, gpid(pid)); }
	case 152: case 153: return sc_ok(c, 0);	/* seteuid, setegid: the guest stays who it is */
	}
	return sc_err(c, EINVAL);
}
