/* sys.c - the system call entry: guest memory access, arguments, results, the table of the calls (split from wega.c, increment 162 step 0a) */
#include "wega.h"

static uint8_t *dblk(Z8K *c, unsigned seg);
static uint32_t a_long(Args *a);
static int sc_long(Z8K *c, uint32_t v);
static int sc_res(Z8K *c, long v);
static int sys_call_impl(Z8K *c, unsigned n);
static void sc_trace_open(const char *gp, const char *hp);

/* ---------------------------------------------------------------- memory */

static uint8_t *dblk(Z8K *c, unsigned seg) { return z8k_block(c, 1, seg); }

/* outside the memory of the process: the bytes are not moved, the call ends with EFAULT (sys_call). The stack does not grow here. */
static int kbad(Z8K *c, unsigned s, unsigned off, uint32_t hi)
{
	if (off < hi || off >= c->dlo[s]) return 0;
	if (!c->efault) c->segoff = (uint32_t)s << 16 | off;
	return c->efault = 1;
}
void gread(Z8K *c, Ad a, void *dst, size_t n)
{
	uint8_t *d = dst, *m = dblk(c, a.seg);
	unsigned s = a.seg & 127;
	while (n--) { *d++ = kbad(c, s, a.off, c->dhi[s]) ? 0 : m[a.off]; a.off++; }
}
void gwrite(Z8K *c, Ad a, const void *src, size_t n)
{
	const uint8_t *s = src;
	uint8_t *m = dblk(c, a.seg);
	unsigned g = a.seg & 127;
	while (n--) { if (!kbad(c, g, a.off, c->whi[g])) m[a.off] = *s; s++; a.off++; }
}
uint16_t gw(Z8K *c, Ad a) { uint8_t b[2]; gread(c, a, b, 2); return (b[0] << 8) | b[1]; }
void gputw(Z8K *c, Ad a, uint16_t v) { uint8_t b[2] = { v >> 8, v }; gwrite(c, a, b, 2); }
void gputl(Z8K *c, Ad a, uint32_t v) { gputw(c, a, v >> 16); a.off += 2; gputw(c, a, v); }

int gstr(Z8K *c, Ad a, char *buf, size_t max)
{
	size_t i = 0;
	uint8_t *m = dblk(c, a.seg);
	unsigned s = a.seg & 127;
	for (;;) {
		char ch = kbad(c, s, a.off, c->dhi[s]) ? 0 : m[a.off];
		a.off++;
		if (i + 1 < max) buf[i++] = ch;
		if (!ch) break;
	}
	buf[i < max ? i : max - 1] = 0;
	return i;
}

/* ---------------------------------------------------------------- syscalls */

uint16_t a_int(Args *a) { return a->c->r[a->i++]; }
static uint32_t a_long(Args *a) { uint32_t h = a->c->r[a->i++]; return (h << 16) | a->c->r[a->i++]; }
Ad a_ptr(Args *a)
{
	Ad p;
	if (a->c->segmode) { p.seg = (a->c->r[a->i] >> 8) & 0x7F; p.off = a->c->r[a->i + 1]; a->i += 2; }
	else { p.seg = 0; p.off = a->c->r[a->i++]; }
	return p;
}

int sc_ok(Z8K *c, uint32_t v) { c->r[4] = v; c->fl &= ~F_C; return 0; }
int sc_ok2(Z8K *c, uint16_t a, uint16_t b) { c->r[4] = a; c->r[5] = b; c->fl &= ~F_C; return 0; }
static int sc_long(Z8K *c, uint32_t v) { c->r[4] = v >> 16; c->r[5] = v; c->fl &= ~F_C; return 0; }
int sc_err(Z8K *c, int e) { c->r[4] = e; c->r[5] = u_deverr; u_deverr = 0; c->fl |= F_C; return 0; }
static int sc_res(Z8K *c, long v) { return v < 0 ? sc_err(c, errno) : sc_ok(c, v); }

/* Z8K_TMPLOG=FILE: one line per event, appended with one write (parallel processes): the pids the guest sees, its
   programs and what it does below /tmp, to find clashes of temporary files between parallel guest processes */
void tmplog(const char *fmt, ...)
{
	static int fd = -2;
	char line[1400];
	struct timespec ts;
	va_list ap;
	int n;

	if (fd == -2) {
		const char *f = getenv("Z8K_TMPLOG");
		fd = f ? open(f, O_WRONLY | O_CREAT | O_APPEND, 0644) : -1;
		if (fd >= 0) {	/* the guest's descriptor numbers are the host's: this one must not take a low number (csh counts on 3, 4, ...) */
			int hi = fcntl(fd, F_DUPFD_CLOEXEC, 500);
			close(fd);
			fd = hi;
		}
	}
	if (fd < 0)
		return;
	clock_gettime(CLOCK_REALTIME, &ts);
	n = snprintf(line, sizeof line, "%ld.%06ld %d ", (long)ts.tv_sec, ts.tv_nsec / 1000, (int)getpid());
	va_start(ap, fmt);
	n += vsnprintf(line + n, sizeof line - n - 1, fmt, ap);
	va_end(ap);
	if (n > (int)sizeof line - 2)
		n = sizeof line - 2;
	line[n++] = '\n';
	if (write(fd, line, n) < 0)
		return;
}

/* the counters of the kernel for a read or write of k bytes (sys2.c rdwr, bio.c: a block of a file is a logical read or write) */
static void rw_count(int fd, int wr, int k)
{
	off_t o;
	if (k <= 0) return;
	ktab_count(wr ? KI_WRITECH : KI_READCH, k);
	if (devfd(fd) >= 0 || (o = lseek(fd, 0, SEEK_CUR)) < k) return;	/* a device; a pipe */
	ktab_count(wr ? KI_LWRITE : KI_LREAD, (o - 1) / 512 - (o - k) / 512 + 1);
}

/* ... and for the names of a call (nami.c): a search per name, for each of its parts an i-node and a block of the directory */
static void name_count(Z8K *c, unsigned n)
{
	Args a = { c, 0 };
	char g[1024], *p;
	int k = n == 9 || n == 21 ? 2 : 1, parts = 0;
	if (!strchr("\005\010\011\012\013\014\016\017\020\022\025\026\036\041\063\073\075", n)) return;
	ktab_count(KI_NAMEI, k);
	while (k--) {
		gstr(c, a_ptr(&a), g, sizeof g);
		for (p = g; *p; p++) if (*p != '/' && (p == g || p[-1] == '/')) parts++;
	}
	ktab_count(KI_IGET, parts);
	ktab_count(KI_DIRBLK, parts);
}

static int sc_read(Z8K *c, int i, Ad p, int j)
{
	static unsigned char buf[65536];
	int k, e = 0;
	Dir *d;
	if (j > (int)sizeof buf) j = sizeof buf;
	if ((d = dirof(i)) != NULL) {	/* a directory: from its WEGA image */
		k = d->len - d->pos < j ? d->len - d->pos : j;
		if (k < 0) k = 0;
		memcpy(buf, d->buf + d->pos, k);
		d->pos += k;
	} else {
		if (j > 0 && (k = lk_wait(i, 0, j))) return sc_err(c, k);
		if ((k = fault_rw(i, 0, j, &e)) >= 0) {	/* up to the bad block, then the error */
			if (k > 0 && dev_rw(i, 0, buf, k) == -2 && read(i, buf, k) < 0) { /* the error is the same */ }
			return sc_err(c, e);
		}
		k = dev_rw(i, 0, buf, j);	/* a device whose driver reads itself (md) */
		if (k == -2 && run_tty() && con_is(i)) k = tty_read(-1, buf, j, 0);
		if (k == -2) k = read(conhost(i, 0), buf, j);
		else if (k < 0) { errno = -k; k = -1; }
	}
	if (k < 0) return sc_err(c, net_errno(i, errno));
	gwrite(c, p, buf, k);
	kc_count(k);
	rw_count(i, 0, k);
	return sc_ok(c, k);
}

static int sc_write(Z8K *c, int i, Ad p, int j)
{
	static unsigned char buf[65536];
	int k, e = 0;
	if (j > (int)sizeof buf) j = sizeof buf;
	gread(c, p, buf, j);
	if (c->efault) return sc_err(c, EFAULT);
	if (j > 0 && (k = lk_wait(i, 1, j))) return sc_err(c, k);
	if ((k = fault_rw(i, 1, j, &e)) >= 0) {	/* what fits, then the error */
		if (k > 0 && dev_rw(i, 1, buf, k) == -2 && write(i, buf, k) < 0) { /* the error is the same */ }
		return sc_err(c, e);
	}
	k = dev_rw(i, 1, buf, j);
	if (k == -2 && run_tty() && con_is(i)) k = tty_write(-1, buf, j);
	if (k == -2) k = write(conhost(i, 1), buf, j);
	else if (k < 0) { errno = -k; k = -1; }
	kc_count(k);
	rw_count(i, 1, k);
	return k < 0 ? sc_err(c, net_errno(i, errno)) : sc_ok(c, k);
}

/* sread, swrite (ZEUS 3.21, src/common/uts/sys/srdwr.c): the write of (wfd, wbuf, wcount), then the read or write of the second file; two processes
   that do so with one file follow each other: the second one waits before its write until the first one has moved its data */
static int sc_srdwr(Z8K *c, int wr, Args *a)
{
	int wfd = a_int(a), wn, fd, n, l, k;
	Ad wb = a_ptr(a), b;
	char nm[64], f[1200];
	struct stat st;
	wn = a_int(a); fd = a_int(a); b = a_ptr(a); n = a_int(a);
	if (fcntl(fd, F_GETFD) < 0) return sc_err(c, EBADF);
	l = -1;
	if (fstat(fd, &st) == 0) {
		snprintf(nm, sizeof nm, "seq.%lx.%lx", (unsigned long)st.st_dev, (unsigned long)st.st_ino);
		if (run_file(nm, f, sizeof f)) l = open(f, O_RDWR | O_CREAT | O_CLOEXEC, 0644);
	}
	if (l >= 0) while (flock(l, LOCK_EX) < 0 && errno == EINTR) ;
	c->fl &= ~F_C;
	k = sc_write(c, wfd, wb, wn);
	if (!(c->fl & F_C)) k = wr ? sc_write(c, fd, b, n) : sc_read(c, fd, b, n);
	if (l >= 0) close(l);
	return k;
}

static int sys_call_impl(Z8K *c, unsigned n)
{
	Args a = { c, 0 };
	char gp[1024], hb[1100], gp2[1024], hb2[1100], hbw[1100];	/* hbw: a name of ROOT moved into the layer (layer_cow) */
	const char *hp;
	Ad p, p2;
	int i, j, k;
	Dir *d;

	ktab_count(KI_SYSCALL, 1);
	if (n >= 128 && n < 154) return net_call(c, n);
	if (n) name_count(c, n);
	if ((k = fault_call(n))) {
		if (n == 2) c->pc += 2;	/* fork: the caller is the parent */
		return sc_err(c, k);
	}
	if (fault_space() && (n == 5 || n == 8 || n == 14)) {	/* a new file: an i-node for it */
		Args f = { c, 0 };
		p = a_ptr(&f);
		i = a_int(&f);
		if (n != 5 || (i & 0400)) {
			gstr(c, p, gp, sizeof gp);
			if ((k = fault_new(hostpath(gp, hb, sizeof hb)))) return sc_err(c, k);
		}
	}
	if (um_on && (k = um_call(c, n)) != -2)
		return k;
	if ((k = kcall(c, n)) != -2)
		return k;
	switch (n) {
	case 0: {	/* sysiret: the return of a signal handler (machdep.c) */
		Ad sp;
		sp.seg = c->segmode ? (c->r[14] >> 8) & 0x7F : 0;
		sp.off = c->r[15];
		i = gw(c, sp);
		sp.off += 2; c->pc = gw(c, sp);
		sp.off += 2; c->fl = gw(c, sp) & 0xFC;
		if (c->segmode) c->pcseg = (i >> 8) & 0x7F;
		c->r[15] += 6;
		return 0; }
	case 1:		/* exit */
		i = a_int(&a);
		tmplog("exit %d", i & 0xFF);
		kc_exit(i & 0xFF);
		ktab_exit();
		line_exit();
		exit(i & 0xFF);
	case 2: {	/* fork */
		int ng = 0, lps[2], trs[2];
		pid_t pid;
		if (piddir()) { gpid(getpid()); ng = pid_child(my_g, ++fork_k); }	/* the parent has its number, then the child's */
		lp_fork(0, lps);
		tr_fork(c, 0, 0, trs);
		pid = fork();
		lp_fork(pid == 0 ? 1 : 2, lps);
		tr_fork(c, pid == 0 ? 1 : 2, pid, trs);
		if (pid < 0) { c->pc += 2; return sc_err(c, errno); }	/* sys1.c out: skipped here too */
		if (pid == 0) {	/* the child: nothing pending (a new process) */
			if (ng) { my_g = ng; fork_k = 0; pid_set(getpid(), ng); }
			cover_fork(c);
			run_alive_pid();	/* the lock on DIR/alive is inherited: the run waits for this process too */
			kc_fork();
			if (kc_pgrp()) pid_setgroup(0, kc_pgrp());
			lk_fork();
			ktab_fork();	/* an entry of its own in the process table of the machine */
			for (i = 1; i < NSIGW; i++) sig_pend[i] = 0;
			sig_any = 0;
			memset(kids, 0, sizeof kids);
			return sc_ok(c, gpid(getppid())); }	/* child runs the following jr */
		c->pc += 2;						/* parent skips it */
		if (ng) { pid_set(pid, ng); pidlog("fork %d by %d", ng, gpid(getpid())); }
		kidadd(pid);
		tmplog("fork child %d guest %u", (int)pid, (unsigned)gpid(pid));
		return sc_ok(c, ng ? ng : gpid(pid)); }
	case 3:		/* read */
		i = a_int(&a); p = a_ptr(&a); j = a_int(&a);
		return sc_read(c, i, p, j);
	case 4:		/* write */
		i = a_int(&a); p = a_ptr(&a); j = a_int(&a);
		return sc_write(c, i, p, j);
	case 65: case 66:
		if (!kernel_321()) break;
		return sc_srdwr(c, n == 66, &a);
	case 5:		/* open */
		p = a_ptr(&a); i = a_int(&a);
		gstr(c, p, gp, sizeof gp);
		if (net_on && (k = net_open(gp)) != -2 && (sc_trace_open(gp, "pseudo terminal"), 1)) return k < 0 ? sc_err(c, -k) : sc_ok(c, k);
		hp = hostpath(gp, hb, sizeof hb);
		sc_trace_open(gp, hp);
		if ((k = dev_open_file(hp, i)) != -2)	/* a special file: its device through the switch */
			return k < 0 ? sc_err(c, -k) : sc_ok(c, k);
		if (((i & 3) != 0 || (i & 01400)) && !(hp = layer_cow(hp, hbw, sizeof hbw, LAYER_MOD)))	/* writing: the layer, not ROOT */
			return sc_err(c, errno);
#ifdef TXTBSY
		if ((i & 3) != 0 && txt_busy(hp)) return sc_err(c, ETXTBSY);
#endif
		if (i & 0400) {		/* FCREAT, FEXCL, FTRUNC of the kernel's open (sys2.c copen); the mode is the third argument */
			int cm = a_int(&a);
			k = open(hp, open_acc(i) | O_CREAT | ((i & 02000) ? O_EXCL : 0) | ((i & 01000) ? O_TRUNC : 0), cm & 0777);
		} else
			k = open(hp, open_acc(i) | ((i & 01000) ? O_TRUNC : 0));
		if (istmp(gp)) tmplog("open %s mode %d -> %d", gp, i & 3, k < 0 ? -errno : k);
		if (k < 0) return sc_err(c, errno);
		dirload(k, hp);
		return sc_ok(c, k);
	case 8:		/* creat */
		p = a_ptr(&a); i = a_int(&a);
		gstr(c, p, gp, sizeof gp);
		hp = hostpath(gp, hb, sizeof hb);
		if ((k = dev_open_file(hp, 1)) != -2)	/* a special file: its device opened for writing */
			return k < 0 ? sc_err(c, -k) : sc_ok(c, k);
		if (!(hp = layer_cow(hp, hbw, sizeof hbw, LAYER_MOD)))
			return sc_err(c, errno);
#ifdef TXTBSY
		if (txt_busy(hp)) return sc_err(c, ETXTBSY);
#endif
		if ((k = lk_wait_path(hp))) return sc_err(c, k);
		k = open(hp, O_WRONLY | O_CREAT | O_TRUNC, i & 07777);
		tmplog("creat %s -> %d", gp, k < 0 ? -errno : k);
		return sc_res(c, k);
	case 6: {	/* close */
		i = a_int(&a);
		dirclose(i);
		devclose(i);
		net_close(i);
		if (i >= 0 && i <= 2) stdcon[i] = 0;
		k = close(i);
		{ int e = errno; lk_close(); errno = e; }
		return sc_res(c, k); }
	case 7: {	/* wait */
		int st; pid_t pid;
		ktab_wait(1);
		pid = tr_wait(&st);
		ktab_wait(0);
		if (pid < -1) return sc_ok2(c, gpid(-2 - pid), st << 8 | 0177);	/* a traced child has stopped */
		if (pid < 0) return sc_err(c, errno);
		kiddel(pid);
		return sc_ok2(c, gpid(pid), wstat(st) & 0xFFFF); }
	case 9:		/* link */
		p = a_ptr(&a); p2 = a_ptr(&a);
		gstr(c, p, gp, sizeof gp); gstr(c, p2, gp2, sizeof gp2);
		{
			const char *h1 = hostpath(gp, hb, sizeof hb), *h2 = hostpath(gp2, hb2, sizeof hb2);
			struct stat sd;
			int r;
			char hb1w[1100];
			if (lstat(h1, &sd) < 0 || !S_ISDIR(sd.st_mode)) {	/* a file: its copy in the layer gets the new name there */
				if (!(h1 = layer_cow(h1, hb1w, sizeof hb1w, LAYER_MOD)) || !(h2 = layer_cow(h2, hbw, sizeof hbw, LAYER_NEW)))
					return sc_err(c, errno);
			} else if (lstat(h2, &sd) < 0 && errno == ENOENT && layer_isroot(h1))
				return sc_err(c, EPERM);	/* the rename below of a directory of ROOT under a layer: the tree stays as it is */
			if (lstat(h1, &sd) == 0 && S_ISDIR(sd.st_mode) && lstat(h2, &sd) < 0 && errno == ENOENT) {	/* a directory: dirlink.c */
				if (!(h2 = layer_cow(h2, hbw, sizeof hbw, LAYER_NEW))) return sc_err(c, errno);
				return sc_res(c, dir_link(h1, h2));
			}
			r = link(h1, h2);
			if (istmp(gp) || istmp(gp2)) tmplog("link %s %s -> %d", gp, gp2, r < 0 ? -errno : 0);
#ifdef __APPLE__
			/* macOS refuses a link to a directory (EPERM) before it finds the name taken */
			if (r < 0 && (errno == EEXIST || errno == EPERM)) {
#else
			if (r < 0 && errno == EEXIST) {
#endif
				struct stat s1, s2;
				/* Linux mkdir has already created the WEGA mkdir "."/".." links. */
				const char *b = strrchr(gp2, '/');	/* the guest's name: hostpath may have resolved the .. */
				b = b ? b + 1 : gp2;
				if ((!strcmp(b, ".") || !strcmp(b, "..")) && stat(h1, &s1) == 0 && stat(h2, &s2) == 0 &&
				    S_ISDIR(s1.st_mode) && s1.st_dev == s2.st_dev && s1.st_ino == s2.st_ino)
					return sc_ok(c, 0);
			}
			return sc_res(c, r);
		}
	case 10:	/* unlink */
		p = a_ptr(&a); gstr(c, p, gp, sizeof gp);
		if (!*gp) return sc_err(c, ENOENT);	/* nami.c: no name to take away */
		hp = hostpath(gp, hb, sizeof hb);
		{
			struct stat st;
			const char *base = strrchr(gp, '/');	/* the guest's name: hostpath may have resolved the .. */
			base = base ? base + 1 : gp;
			if (lstat(hp, &st) == 0 && S_ISDIR(st.st_mode) && (!strcmp(base, ".") || !strcmp(base, "..")))
				return sc_ok(c, 0);	/* WEGA rmdir unlinks dir/.. and dir/. first; the host removes them with the directory */
			if ((k = dir_unlink(hp)) != 0) {	/* a name of a directory with several, or the last of one with entries */
				if (k > 0) layer_whiteout(hp);
				return k < 0 ? sc_err(c, errno) : sc_ok(c, 0);
			}
			if ((k = layer_remove(hp)) != 0)	/* a name of ROOT under a layer: hidden, not removed */
				return k < 0 ? sc_err(c, errno) : sc_ok(c, 0);
			if (lstat(hp, &st) == 0 && S_ISDIR(st.st_mode)) {
				k = rmdir(hp);
				if (k == 0) layer_whiteout(hp);
				return sc_res(c, k);
			}
#ifdef TXTBSY
			if (lstat(hp, &st) == 0 && st.st_nlink == 1 && txt_busy(hp)) return sc_err(c, ETXTBSY);
#endif
			k = unlink(hp);
			tmplog("unlink %s -> %d", gp, k < 0 ? -errno : 0);
			if (k == 0) layer_whiteout(hp);
			return sc_res(c, k);
		}
	case 11: {	/* exec */
		Ad pa, pv;
		pa = a_ptr(&a); pv = a_ptr(&a);
		return do_exec(c, pa, pv, 0, pv); }
	case 59: {	/* exece */
		Ad pa, pv, pe;
		pa = a_ptr(&a); pv = a_ptr(&a); pe = a_ptr(&a);
		return do_exec(c, pa, pv, 1, pe); }
	case 12: {	/* chdir */
		int r;
		p = a_ptr(&a); gstr(c, p, gp, sizeof gp);
		r = chdir(hostpath(gp, hb, sizeof hb));
		if (r == 0 && ((getenv("Z8K_OVERLAY") && *getenv("Z8K_OVERLAY")) || devtab_active() || kc_chrooted())) {	/* the guest's idea of the directory (see gcwd) */
			char out[2300];
			int host;
			snprintf(gp, sizeof gp, "%.1023s", kc_path(strcpy(gp2, gp), out, sizeof out, &host));
			if (host) { gcwd[0] = 0; return sc_res(c, r); }
			char abs[sizeof gcwd + sizeof gp];
			if (gp[0] == '/') gcwd_normalize(gcwd, sizeof gcwd, gp);
			else if (gcwd[0]) { snprintf(abs, sizeof abs, "%s/%s", gcwd, gp); gcwd_normalize(gcwd, sizeof gcwd, abs); }
		}
		return sc_res(c, r); }
	case 13: {	/* time; "time SECONDS" of the machine fixes it (reproducible builds: ver.c is made by chkout from $D$) */
		return sc_long(c, guest_time()); }
	case 35: {	/* ftime(tp): struct timeb (seconds, milliseconds, Timezone, Dstflag) as the kernel of WEGA: -60, 1 (h/sysparm.h) */
		long ft; struct timespec ts; uint8_t b[10] = { 0 };
		p = a_ptr(&a);
		clock_gettime(CLOCK_REALTIME, &ts);
		if (run_time(&ft)) ts.tv_nsec = 0;
		ts.tv_sec = guest_time();
		i = (int)(ts.tv_nsec / 1000000);
		for (j = 0; j < 4; j++) b[j] = (uint8_t)(ts.tv_sec >> (24 - 8 * j));
		b[4] = (uint8_t)(i >> 8); b[5] = (uint8_t)i;
		b[6] = (uint8_t)(-60 >> 8); b[7] = (uint8_t)-60;
		b[9] = 1;
		gwrite(c, p, b, sizeof b);
		return sc_ok(c, 0); }
	case 14:	/* mknod (mkdir uses this for directories); a device: a special file (dev.c), the number j = major << 8 | minor */
		p = a_ptr(&a); i = a_int(&a); j = a_int(&a); gstr(c, p, gp, sizeof gp);
		hp = hostpath(gp, hb, sizeof hb);
		if (!(hp = layer_cow(hp, hbw, sizeof hbw, LAYER_NEW)))
			return sc_err(c, errno);
		if ((i & S_IFMT) == S_IFDIR) return sc_res(c, mkdir(hp, i & 07777));
		if ((i & S_IFMT) == S_IFBLK || (i & S_IFMT) == S_IFCHR) {
			k = spec_put(hp, (i & S_IFMT) == S_IFBLK ? 'b' : 'c', (j >> 8) & 255, j & 255, i & 07777);
			return k < 0 ? sc_err(c, -k) : sc_ok(c, 0);
		}
		return sc_res(c, host_mknod(hp, i, j));
	case 15:	/* chmod */
		p = a_ptr(&a); i = a_int(&a); gstr(c, p, gp, sizeof gp);
		if (!(hp = layer_cow(hostpath(gp, hb, sizeof hb), hbw, sizeof hbw, LAYER_MOD)))
			return sc_err(c, errno);
		return sc_res(c, chmod(hp, i & 07777));
	case 16:	/* chown: ignored */
		return sc_ok(c, 0);
	case 17:	/* break */
		if (c->segmode) {
			/* argument is a segmented address (seg word, offset); a zero
			 * segment word asks for the main data segment (see break.c) */
			uint16_t sw = a_int(&a), off = a_int(&a);
			if (!(sw & 0x8000) && sw == 0) return sc_ok2(c, mainseg << 8, segsz[mainseg]);
			{
				unsigned sno = (sw >> 8) & 0x7F, ncl = (off + 255) >> 8;
				if (!segused[sno]) return sc_err(c, ENOMEM);
				segsz[sno] = ncl * 256;
				limit_set(c, sno, segsz[sno]);
				return sc_ok(c, 0);
			}
		}
		i = a_int(&a);
		if (i != 0 && limit_brk(c, (uint16_t)i) < 0) return sc_err(c, ENOMEM);
		if (i != 0) brkend = (uint16_t)i;
		return sc_ok(c, 0);
	case 18:	/* stat */
		{ struct stat st; p = a_ptr(&a); p2 = a_ptr(&a);
		  gstr(c, p, gp, sizeof gp);
		  hp = hostpath(gp, hb, sizeof hb);
		  if (net_stat(gp, -1, &st)) { put_stat(c, p2, &st, NULL); return sc_ok(c, 0); }
		  if (stat(hp, &st) < 0) return sc_err(c, errno);
		  if (S_ISDIR(st.st_mode)) st.st_size = dirlen(hp);
		  spec_stat(hp, &st);	/* before rootfix: the owners are found by the host's st_dev */
		  rootfix(hp, &st);
		  put_stat(c, p2, &st, hp); return sc_ok(c, 0); }
	case 28:	/* fstat */
		{ struct stat st; i = a_int(&a); p = a_ptr(&a);
		  if (dev_fstat(i, &st) || net_stat(NULL, i, &st)) { put_stat(c, p, &st, NULL); return sc_ok(c, 0); }
		  if (fstat(i, &st) < 0) return sc_err(c, errno);
		  if (S_ISDIR(st.st_mode) && (d = dirof(i)) != NULL) st.st_size = d->len;
		  rootfix(fdpath(i, hb, sizeof hb), &st);
		  put_stat(c, p, &st, fdpath(i, hb, sizeof hb)); return sc_ok(c, 0); }
	case 19: {	/* lseek */
		int fd = a_int(&a); int32_t off = a_long(&a); int wh = a_int(&a);
		off_t r;
		if ((d = dirof(fd)) != NULL) {	/* a directory: the position in its WEGA image */
			r = (wh == 0 ? 0 : wh == 1 ? d->pos : d->len) + off;
			if (r < 0) { errno = EINVAL; r = -1; } else d->pos = r;
		} else
			r = lseek(fd, off, wh);
		if (r < 0) return sc_err(c, errno);
		return sc_long(c, r); }
	case 38: {	/* fcntl */
		int fd  = a_int(&a);
		int cmd = a_int(&a);
		int arg = a_int(&a);

		if (cmd == 4)	/* F_SETFL: FNDELAY 04, FAPPEND 010 of the guest */
			arg = (arg & 010 ? O_APPEND : 0) | (arg & 04 ? O_NONBLOCK : 0);
		int r = fcntl(fd, cmd == 3 ? F_GETFL : cmd == 4 ? F_SETFL : cmd, arg);

		if (r < 0)
			return sc_err(c, errno);
		if (cmd == 3)
			r = (r & O_ACCMODE) | (r & O_APPEND ? 010 : 0) | (r & O_NONBLOCK ? 04 : 0);
		if (cmd == 0 && fd >= 0 && fd < 256 && r < 256) {	/* F_DUPFD: a copy as by dup */
			if (devof[fd]) dev_dup(fd, r);
			else if (r > 2 && fd <= 2 && devfd(fd) >= 0 && devfd(fd) == console_ent()) dev_setcon(r);
		}
		return sc_ok(c, cmd == 2 || cmd == 4 ? 0 : r); }
	case 20: {	/* getpid: r4 the pid, r5 the parent's (getppid of the libc); a parent that has no number yet is process 1 */
		int me = gpid(getpid()), par = 1;
		tmplog("getpid guest %u", (unsigned)me);
		if (piddir()) {
			char f[1100], b[16];
			int fd;
			ssize_t n;
			snprintf(f, sizeof f, "%s/h%ld", piddir(), (long)getppid());
			if ((fd = open(f, O_RDONLY)) >= 0) { n = read(fd, b, sizeof b - 1); close(fd); if (n > 0) { b[n] = 0; par = atoi(b); } }
		} else
			par = gpid(getppid());
		return sc_ok2(c, me, par); }
	case 21: {	/* mount(spec, dir, ronly) (sys3.c smount: getmdev, then EBUSY for a device or directory in use) */
		struct stat st;
		pid_t pid;
		int w;
		char hd[1200], img[1100];
		p = a_ptr(&a); p2 = a_ptr(&a); gstr(c, p, gp, sizeof gp); gstr(c, p2, gp2, sizeof gp2);
		mnt_load();
		if (!*mntf) return sc_err(c, EBUSY);
		if ((k = dev_of_path(gp)) < 0) return sc_err(c, -k);	/* getmdev: a block special file */
		if (strncmp(devent[k].model, "image:", 6)) return sc_err(c, ENXIO);
		hp = hostpath(gp2, hb, sizeof hb);
		if (stat(hp, &st) < 0) return sc_err(c, errno);
		for (i = 0; i < nmnt; i++)
			if (mnts[i].ent == k || !strcmp(mnts[i].g, gp2)) return sc_err(c, EBUSY);
		if (nmnt >= 16) return sc_err(c, EBUSY);
		snprintf(hd, sizeof hd, "%s.%d", mntf, k);
		snprintf(img, sizeof img, "%s", devent[k].model + 6);
		if ((pid = fork()) == 0) {	/* the file system unpacked (wegafs.py; an old one removed first) */
			const char *t = getenv("Z8K_WEGAFS");
			execlp("sh", "sh", "-c", "rm -rf \"$1\" \"$1.owners\" && exec python3 \"$2\" extract \"$3\" \"$1\"", "sh", hd,
			       t && *t ? t : "wegafs.py", img, (char *)0);
			_exit(127);
		}
		if (pid < 0 || waitpid(pid, &w, 0) < 0 || !WIFEXITED(w) || WEXITSTATUS(w)) return sc_err(c, EINVAL);
		if (um_on) {	/* the owners of the files: from the file system */
			char ol[1300], hp2[2300];
			FILE *f;
			unsigned uid, gid, mode;
			snprintf(ol, sizeof ol, "%s.owners", hd);
			if ((f = fopen(ol, "r")) != NULL) {
				while (fscanf(f, "%u %u %o %1023s", &uid, &gid, &mode, gp) == 4) {
					snprintf(hp2, sizeof hp2, "%s%s", hd, strcmp(gp, "/") ? gp : "");
					if (lstat(hp2, &st) == 0) um_setown(&st, uid, gid);
				}
				fclose(f);
			}
		}
		mnts[nmnt].ent = k;
		snprintf(mnts[nmnt].g, sizeof mnts[nmnt].g, "%s", gp2);
		snprintf(mnts[nmnt].h, sizeof mnts[nmnt].h, "%s", hd);
		nmnt++;
		mnt_save();
		return sc_ok(c, 0); }
	case 22: {	/* umount(spec): EINVAL when the device is not mounted; the unpacked tree is removed */
		pid_t pid;
		int w;
		p = a_ptr(&a); gstr(c, p, gp, sizeof gp);
		mnt_load();
		if ((k = dev_of_path(gp)) < 0) return sc_err(c, -k);
		for (i = 0; i < nmnt && mnts[i].ent != k; i++) ;
		if (i == nmnt) return sc_err(c, EINVAL);
		if ((pid = fork()) == 0) {
			execlp("sh", "sh", "-c", "chmod -R u+rwx \"$1\" 2>/dev/null; rm -rf \"$1\" \"$1.owners\"", "sh", mnts[i].h, (char *)0);
			_exit(127);
		}
		if (pid > 0) waitpid(pid, &w, 0);
		mnts[i] = mnts[--nmnt];
		mnt_save();
		return sc_ok(c, 0); }
	case 23: case 46: return sc_ok(c, 0);
	case 24: return sc_ok2(c, getuid(), geteuid());
	case 47: return sc_ok2(c, getgid(), getegid());
	case 27: i = a_int(&a); return sc_ok(c, pace_alarm(i));
	case 29: pace_pause(); return sc_err(c, EINTR);
	case 30: {	/* utime */
		struct utimbuf ub; uint8_t b[8];
		p = a_ptr(&a); p2 = a_ptr(&a);
		gstr(c, p, gp, sizeof gp);
		gread(c, p2, b, 8);
		ub.actime = be32(b); ub.modtime = be32(b + 4);
		if (p2.off == 0 && (!c->segmode || p2.seg == 0)) ub.actime = ub.modtime = guest_time();	/* sys4.c: NULL is the time of now */
		if (!(hp = layer_cow(hostpath(gp, hb, sizeof hb), hbw, sizeof hbw, LAYER_MOD)))
			return sc_err(c, errno);
		return sc_res(c, utime(hp, &ub)); }
	case 33:	/* access */
		p = a_ptr(&a); i = a_int(&a); gstr(c, p, gp, sizeof gp);
		hp = hostpath(gp, hb, sizeof hb);
		{	/* a special file: the permission of "others" (without the user model the guest is not the owner of a device) */
			struct stat st;
			Spec sp;
			if (stat(hp, &st) == 0 && spec_get(hp, &st, &sp))
				return ((i & 7) & ~(st.st_mode & 7)) ? sc_err(c, EACCES) : sc_ok(c, 0);
		}
#ifdef TXTBSY
		if ((i & 2) && txt_busy(hp)) return sc_err(c, ETXTBSY);
#endif
		return sc_res(c, access(hp, i & 7));
	case 34: return sc_ok(c, 0);
	case 36: sync(); return sc_ok(c, 0);
	case 37: {	/* kill: the guest pid back to the host pid */
		pid_t hp;
		i = a_int(&a); j = a_int(&a);
		if ((int16_t)i < -1 || ((int16_t)i == 0 && kc_pgrp())) {	/* a process group (setpgrp) */
			if (j < 0 || j >= (net_on ? NSIGW : 20)) return sc_err(c, EINVAL);
			if ((k = pid_group(i ? -(int16_t)i : kc_pgrp(), j ? sig_host(j) : 0)) != -2)
				return k ? sc_err(c, k) : sc_ok(c, 0);
		}
		if ((hp = hostpid((int16_t)i)) == -1) {
			/* the processes of the process table model (the kmem image of ps) are no host processes: a signal to a number that
			   no guest process has is written to the file kill.log of the machine ("PID SIG") and granted; the signal 0 only asks */
			char klb[1100];
			const char *kl = run_file("kill.log", klb, sizeof klb);
			if (kl && *kl && (int16_t)i > 0 && j >= 0 && j < 20) {
				if (j) {
					int fd = open(kl, O_WRONLY | O_CREAT | O_APPEND, 0600);
					char ln[40];
					int n = snprintf(ln, sizeof ln, "%d %d\n", (int)(int16_t)i, j);
					if (fd >= 0) { if (write(fd, ln, n) < 0) {} close(fd); }
				}
				return sc_ok(c, 0);
			}
			return sc_err(c, ESRCH);
		}
		if (j < 0 || j >= (net_on ? NSIGW : 20)) return sc_err(c, EINVAL);
		return sc_res(c, kill(hp, j ? sig_host(j) : 0)); }
	case 41:	/* dup */
		i = a_int(&a); j = a_int(&a);
		if (i & 0x40) {
			int src = i & 0x3F, con = devfd(src) >= 0 && !devof[src] && devfd(src) == console_ent();
			if (src != j) dirclose(j);
			devclose(j);
			k = dup2(src, j);
			net_dup(src, j);
			lk_close();
			if (k >= 0 && devof[src]) dev_dup(src, k);	/* a copy: only the opener ends a proc model */
			else if (k > 2 && k < 256 && con) dev_setcon(k);	/* a copy of fd 0, 1, 2 as the console */
			if (k >= 0 && k <= 2) stdcon[k] = con || (devof[src] && console_on() && devof[src] - 1 == console_ent());
			if (k >= 0 && k <= 2 && src == 0 && k != 0 && con) dev_setcon(k);
			return sc_res(c, k);
		}
		k = dup(i);
		net_dup(i, k);
		if (k >= 0 && k < 256 && i >= 0 && i < 256 && devof[i]) dev_dup(i, k);
		else if (k > 2 && k < 256 && i >= 0 && i <= 2 && devfd(i) >= 0 && devfd(i) == console_ent()) dev_setcon(k);
		else if (k >= 0 && k <= 2) {
			stdcon[k] = i >= 1 && i <= 2 && stdcon[i];	/* a copy of 1 or 2 of the start: the same host stream */
			if (i == 0 && stdcon[0]) dev_setcon(k);	/* of the keyboard: the screen too (getty writes to dup(0)) */
		}
		return sc_res(c, k);
	case 42: {	/* pipe */
		int fd[2];
		if (pipe(fd) < 0) return sc_err(c, errno);
		return sc_ok2(c, fd[0], fd[1]); }
	case 43: {	/* times */
		struct tms t; uint8_t b[16]; clock_t r;
		p = a_ptr(&a);
		r = times(&t);
		{ uint32_t v[4] = { t.tms_utime, t.tms_stime, t.tms_cutime, t.tms_cstime };
		  for (i = 0; i < 4; i++) { b[4*i] = v[i] >> 24; b[4*i+1] = v[i] >> 16; b[4*i+2] = v[i] >> 8; b[4*i+3] = v[i]; } }
		gwrite(c, p, b, 16);
		return sc_long(c, r); }
	case 57: {	/* utssys(buf, mv, type): type 0 is uname, the utsname of the WEGA kernel (src/wega/uts/h/ver.h, conf/ver.c+: release 3.2);
		   type 2 is ustat(dev, buf) (the ed of ZEUS 3.21 asks before it writes): a mounted device has 10000 free blocks and 4000
		   free i-nodes (not those of the host: a run must not depend on them) and no name; another device EINVAL, type 1 EFAULT */
		static const char u[36] = "P8000\0\0\0\0" "WEGA\0\0\0\0\0" "3.2\0\0\0\0\0\0" " 3.1 4/5";
		p = a_ptr(&a); i = a_int(&a); j = a_int(&a);
		if (j == 2) {
			static const uint8_t us[18] = { 0, 0, 10000 >> 8, 10000 & 255, 4000 >> 8, 4000 & 255 };
			if (!mnt_isdev((unsigned)i & 0xFFFF)) return sc_err(c, EINVAL);
			gwrite(c, p, us, 18);
			return sc_ok(c, 0);
		}
		if (j != 0) return sc_err(c, j == 1 ? EFAULT : EINVAL);
		gwrite(c, p, (const uint8_t *)u, 36);
		return sc_ok(c, 0); }
	case 55: {	/* mkseg(segaddr): create a segment of the given size, returns seg<<8 */
		unsigned sno = (a_int(&a) >> 8) & 0x7F, nb = a_int(&a);
		if (!sno) {
			for (sno = 4; sno < 0x7F && segused[sno]; sno++)
				;
			if (sno >= 0x7F) return sc_err(c, ENOMEM);
		} else if (segused[sno]) {
			return sc_err(c, EEXIST);
		}
		segused[sno] = 1;
		segsz[sno] = ((nb + 255) >> 8) << 8;
		limit_set(c, sno, segsz[sno]);
		return sc_ok2(c, sno << 8, 0); }
	case 45: {	/* ssgbrk(segno, nbytes): grow a segment, returns (seg<<8, old size) */
		unsigned sno = a_int(&a) & 0x7F, nb = a_int(&a), old, ncl = (nb + 255) >> 8;
		if (!segused[sno]) return sc_err(c, ENOMEM);
		old = segsz[sno];
		if (old + ncl * 256 > 0x10000) return sc_err(c, ENOMEM);
		segsz[sno] = old + ncl * 256;
		limit_set(c, sno, segsz[sno]);
		return sc_ok2(c, sno << 8, old & 0xFFFF); }
	case 48: {	/* signal(sig, handler): ssig (sys4.c); segmented: the handler is a long (segment word, offset) */
		int sig = a_int(&a); uint32_t h = c->segmode ? a_long(&a) : a_int(&a), old;
		if (sig <= 0 || sig >= 20 || sig == 9) return sc_err(c, EINVAL);
		old = sig_kernel[sig];
		sig_kernel[sig] = h;
		sig_pend[sig] = 0;
		sig_disp(sig, h);
		return c->segmode ? sc_ok2(c, old >> 16, old & 0xFFFF) : sc_ok(c, old & 0xFFFF); }
	case 54: {	/* ioctl: through the device's driver (the console's tty ioctls, SHOWFD of fd), else ENOTTY */
		int fd = a_int(&a); unsigned cmd = (uint16_t)a_int(&a);
		p = a_ptr(&a);
		k = devioctl(c, fd, cmd, p);
		if (k == -ENOTTY) k = net_ttyioctl(c, fd, cmd, p);
		if (k == -ENOTTY && cmd == ('d' << 8) && run_board(2)) return sc_ok(c, run_board(2));	/* the type of the drive (model, ZEUS 3.21) */
		return k < 0 ? sc_err(c, -k) : sc_ok(c, k); }	/* a tape: r_val1 */
	case 49: case 50: {	/* lkdata, unlk: the start of the region (a long) */
		uint32_t at = 0;
		k = lk_call(c, n, &at);
		return k ? sc_err(c, k) : sc_long(c, at); }
	case 26: case 58: return tr_call(c, n);	/* ptrace, sptrace */
	case 53: return (um_on ? um_euid : (int)geteuid()) ? sc_err(c, EPERM) : sc_ok(c, 0);	/* lock: syslock() of acct.c only sets a flag of the process; nothing is swapped here */
	case 60: i = a_int(&a); return sc_ok(c, umask(i));
	case 64: {	/* ulimit(cmd, long): as sys4.c of both kernels: no value at the start, no write is checked against it (issue #637) */
		static int32_t u_limit;
		int cmd = a_int(&a); int32_t v = a_long(&a);
		if (cmd == 2) {
			if (v > u_limit && (um_on ? um_euid : (int)geteuid())) return sc_err(c, EPERM);
			u_limit = v;
		}
		if (cmd == 1 || cmd == 2) return sc_long(c, u_limit);
		if (cmd == 3) return c->segmode ? sc_ok2(c, mainseg << 8, 0xFFFE) : sc_ok2(c, 0, (256 - c->ssize) << 8);
		return sc_ok(c, 0); }
	case 67:	/* getsw(struct sysconf *), syscon of libc: the values of the WEGA kernel on a P8000 with 1 MB (measured in MAME) */
		p = a_ptr(&a);
		gputw(c, p, run_board(0)); p.off += 2;	/* c_switch */
		gputl(c, p, 172288); p.off += 4;	/* c_kernel */
		gputl(c, p, 876288); p.off += 4;	/* c_memory */
		gputw(c, p, 8 << 8 | (run_board(1) & 255)); p.off += 2;	/* c_numterm, c_flags */
		gputw(c, p, run_board(3)); p.off += 2;	/* c_spare1: 1 clock module, 2 card of the second CPU, 4 the time is that of the clock module */
		gputw(c, p, 0);				/* c_spare2 */
		return sc_ok(c, 0);
	}
	fprintf(stderr, "z8k: unimplemented system call %u at %02x:%04x\n", n, c->cur_seg, c->cur_pc);
	return sc_err(c, EINVAL);
}

/* optional system call trace: Z8K_SC_TRACE=FILE (appended; every line with the host pid, the processes of a run share
   the file): the call with r0-r3 and its result as two whole lines, open also with the guest and the host path */
static int sc_tr = -1;
static FILE *sc_tf;

static int sc_trace_on(void)
{
	if (sc_tr < 0) {
		const char *p = getenv("Z8K_SC_TRACE");
		sc_tr = p != NULL && *p;
		if (sc_tr) {	/* a host file: the guest may close fd 2; not on a low number, those it has for itself (inetd closes them) */
			int fd = open(p, O_WRONLY | O_CREAT | O_APPEND | O_CLOEXEC, 0666);
			int hi = fd < 0 ? -1 : fcntl(fd, F_DUPFD_CLOEXEC, 500);
			if (fd >= 0) close(fd);
			sc_tf = hi < 0 ? NULL : fdopen(hi, "a");
		}
		if (sc_tr && !sc_tf) sc_tr = 0;
	}
	return sc_tr;
}

static void sc_trace_open(const char *gp, const char *hp)
{
	if (!sc_trace_on()) return;
	fprintf(sc_tf, "%d open %s -> %s\n", (int)getpid(), gp, hp ? hp : "(null)");
	fflush(sc_tf);
}

int sys_call(Z8K *c, unsigned n)
{
	int rc;
	if (sc_trace_on()) {
		fprintf(sc_tf, "%d sc %u r0-3=%04x %04x %04x %04x\n", (int)getpid(), n, c->r[0], c->r[1], c->r[2], c->r[3]);
		fflush(sc_tf);
	}
	c->efault = u_deverr = 0;
	rc = sys_call_impl(c, n);
	if (c->efault) { c->efault = 0; limit_note(c, n); if (n != 59 && n != 11) rc = sc_err(c, EFAULT); }
	if (sc_trace_on()) {
		fprintf(sc_tf, "%d -> %u r4=%04x r5=%04x%s\n", (int)getpid(), n, c->r[4], c->r[5], (c->fl & F_C) ? " ERR" : "");
		fflush(sc_tf);
	}
	return rc;
}
