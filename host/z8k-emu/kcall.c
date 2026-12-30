/* kcall.c - system calls of the kernel beside files and processes (increment 175, A1): stime, setpgrp, profil, sprofil, acct,
   chroot, mdmctl; as src/common/uts/sys (sys3.c, sys4.c, acct.c, trap.c aprof, conf/mch.s addupc) and src/wega/uts/dev/siok.c have them.
   What the kernel keeps beyond a process (the clock, the accounting file, the modem mask) lies in files of the run directory, so
   the later steps of a run see it; without a run directory it is the process's own and its children's. */
#include "wega.h"

#define TICK 8333	/* instructions per clock tick: 500000 a second (ktab.c IPS), 60 ticks */

static int pgrp;		/* 0: the group the process began with */
static int kc_forked, kc_su;	/* the flags of the accounting record */
static long kc_start;
static unsigned long kc_io;
static char kc_comm[9];
static char own_acct[1200];	/* the accounting file without a run directory */
static uint32_t own_mdm;

static int suser(void)
{
	if (um_on ? um_euid != 0 : geteuid() != 0) return 0;
	kc_su = 1;
	return 1;
}

static int state_get(const char *name, char *b, size_t n)	/* the line of DIR/name; 0: none */
{
	char f[1300];
	FILE *fp;
	if (!run_file(name, f, sizeof f) || !(fp = fopen(f, "r"))) return 0;
	if (!fgets(b, n, fp)) { fclose(fp); return 0; }
	fclose(fp);
	b[strcspn(b, "\n")] = 0;
	return 1;
}

static void state_put(const char *name, const char *b)	/* NULL: removed */
{
	char f[1300];
	FILE *fp;
	if (!run_file(name, f, sizeof f)) return;
	if (!b) { unlink(f); return; }
	if ((fp = fopen(f, "w"))) { fprintf(fp, "%s\n", b); fclose(fp); }
}

/* ------------------------------------------------------------ the clock */

static long own_delta;

/* the seconds of the guest: the fixed time of the machine, else the host's; stime moves either */
long guest_time(void)
{
	char b[64];
	long v;
	if (state_get("clock", b, sizeof b)) {
		v = strtol(b + 1, NULL, 10);
		return *b == '=' ? v : (long)time(NULL) + v;
	}
	if (run_time(&v)) return v;
	return (long)time(NULL) + own_delta;
}

static void set_time(long t)
{
	char b[64];
	long v;
	if (run_time(&v)) snprintf(b, sizeof b, "=%ld", t);
	else snprintf(b, sizeof b, "+%ld", t - (long)time(NULL));
	state_put("clock", b);
	own_delta = t - (long)time(NULL);
}

int kc_pgrp(void) { return pgrp; }	/* the group set by setpgrp, 0 none */

uint32_t line_modem(void)	/* the modem mask: set by mdmctl, else the lines with the option "modem" */
{
	char b[32];
	int i;
	uint32_t m = 0;
	if (state_get("modem", b, sizeof b)) return strtoul(b, NULL, 16);
	if (own_mdm) return own_mdm;
	for (i = 0; i < ndevent; i++)
		if (devent[i].type == 'c' && devent[i].major == 8 && devent[i].modem) m |= 1u << devent[i].minor;
	return m;
}

/* ------------------------------------------------------------ accounting (acct.c) */

static unsigned compress_(unsigned long t)
{
	unsigned e = 0, round = 0;
	while (t >= 8192) { e++; round = t & 04; t >>= 3; }
	if (round && ++t >= 8192) { t >>= 3; e++; }
	return ((e << 13) + t) & 0xFFFF;
}

void kc_exec(const char *path)
{
	const char *b = strrchr(path, '/');
	if (!kc_start) kc_start = guest_time();
	snprintf(kc_comm, sizeof kc_comm, "%.8s", b ? b + 1 : path);
	kc_forked = 0;
}

void kc_fork(void)
{
	kc_forked = 1;
	kc_su = 0;
	kc_io = 0;
	kc_start = guest_time();
}

void kc_count(int n) { if (n > 0) kc_io += n; }

/* the record of a process at its exit. The times and the memory are 0: a program and its rebuild differ in them */
void kc_exit(int st)
{
	char f[1200];
	uint8_t r[32] = { 0 };
	int fd, tty = run_console() ? 8 << 8 | 1 : 0xFFFF;	/* console: c 8 1; NODEV */
	unsigned uid = um_on ? um_ruid : (int)getuid(), gid = um_on ? um_rgid : (int)getgid(), io = compress_(kc_io);
	if (line_ctty() >= 0) tty = 8 << 8 | line_ctty();
	if (!state_get("acct", f, sizeof f)) {
		if (run_active() || !*own_acct) return;
		snprintf(f, sizeof f, "%s", own_acct);
	}
	r[0] = (kc_forked ? 01 : 0) | (kc_su ? 02 : 0);
	r[1] = st;
	r[2] = uid >> 8; r[3] = uid;
	r[4] = gid >> 8; r[5] = gid;
	r[6] = tty >> 8; r[7] = tty;
	r[8] = kc_start >> 24; r[9] = kc_start >> 16; r[10] = kc_start >> 8; r[11] = kc_start;
	r[20] = io >> 8; r[21] = io;
	memcpy(r + 24, kc_comm, strnlen(kc_comm, 8));
	if ((fd = open(f, O_WRONLY | O_APPEND)) < 0) return;
	if (write(fd, r, sizeof r) < 0) { /* as the kernel: nobody is told */ }
	close(fd);
}

static int sysacct(Z8K *c, Ad p)
{
	char gp[1024], hb[1100], hbw[1100], f[1200], abs[PATH_MAX];
	const char *hp;
	struct stat st;
	int on = run_active() ? state_get("acct", f, sizeof f) : *own_acct != 0;
	if (!suser()) return EPERM;
	if (!p.seg && !p.off) {
		state_put("acct", NULL);
		*own_acct = 0;
		return 0;
	}
	if (on) return EBUSY;
	gstr(c, p, gp, sizeof gp);
	hp = hostpath(gp, hb, sizeof hb);
	if (stat(hp, &st) < 0) return errno;
	if (!S_ISREG(st.st_mode)) return EACCES;
	if (!(hp = layer_cow(hp, hbw, sizeof hbw, LAYER_MOD))) return errno;
	if (!realpath(hp, abs)) return errno;
	snprintf(own_acct, sizeof own_acct, "%.1199s", abs);
	state_put("acct", own_acct);
	return 0;
}

/* ------------------------------------------------------------ profiling */

static struct { int seg; Ad base; unsigned size, off, scale; } pr[10];
static int npr;

void kc_prof_reset(Z8K *c) { npr = 0; c->prof_next = UINT64_MAX; }	/* exec */

static void prof_tick(Z8K *c)
{
	int i;
	unsigned k;
	Ad a;
	c->prof_next = c->icount + TICK;
	for (i = 0; i < npr; i++)
		if (!c->segmode || pr[i].seg == c->cur_seg) break;
	if (i == npr || !pr[i].scale) return;
	/* addupc: the offset and the scale halved, the product >> 14, plus one, made even */
	k = (((int32_t)(((c->cur_pc - pr[i].off) & 0xFFFF) >> 1) * (int32_t)(pr[i].scale >> 1) >> 14) + 1) & 0xFFFE;
	if (k >= pr[i].size) return;
	a = pr[i].base;
	a.off += k;
	gputw(c, a, gw(c, a) + 1);
}

/* ------------------------------------------------------------ chroot */

/* The root directory of the process (u_rdir) as a guest path ("" is ROOT), or, for a directory that is no path of the guest's
   tree (the directory of a case), as a host path. */
static char groot[1100], hroot[PATH_MAX];

static const char *below(const char *root_, const char *g, char *out, size_t n)	/* root_ + g, a ".." at the root stays there */
{
	char norm[1100];
	gcwd_normalize(norm, sizeof norm, g);
	snprintf(out, n, "%s%s", root_, norm[1] ? norm : *root_ ? "" : "/");
	return out;
}

int kc_chrooted(void) { return *groot || *hroot; }

/* the path g of the guest seen from ROOT: *host 1 when it is a path of the host (hroot); g itself without a root of its own */
const char *kc_path(const char *g, char *out, size_t n, int *host)
{
	char cwd[PATH_MAX], rel[2200];
	const char *r = *hroot ? hroot : groot;
	size_t l = strlen(r);
	*host = 0;
	if (!l || !*g) return g;
	if (*g == '/') { *host = *hroot != 0; return below(r, g, out, n); }
	if (!strstr(g, "..")) return g;
	if (*hroot) { if (!getcwd(cwd, sizeof cwd)) return g; }
	else snprintf(cwd, sizeof cwd, "%s", gcwd);
	if (strncmp(cwd, r, l) || (cwd[l] && cwd[l] != '/')) return g;	/* the working directory lies outside the root: no bound */
	snprintf(rel, sizeof rel, "%s/%s", cwd + l, g);
	*host = *hroot != 0;
	return below(r, rel, out, n);
}

static int chroot_(Z8K *c, Ad p)
{
	char gp[1024], hb[1100], out[2300], abs[2300];
	const char *hp, *g;
	struct stat st;
	int host;
	if (!suser()) return EPERM;
	gstr(c, p, gp, sizeof gp);
	hp = hostpath(gp, hb, sizeof hb);
	if (stat(hp, &st) < 0) return errno;
	if (!S_ISDIR(st.st_mode)) return ENOTDIR;
	g = kc_path(gp, out, sizeof out, &host);
	if (!host && *g == '/') {
		gcwd_normalize(abs, sizeof abs, g);
		snprintf(groot, sizeof groot, "%.1099s", abs[1] ? abs : "");
		*hroot = 0;
	} else if (!host && !*hroot && gcwd[0]) {
		snprintf(abs, sizeof abs, "%s/%s", gcwd, g);
		gcwd_normalize(groot, sizeof groot, abs);
		if (!groot[1]) *groot = 0;
	} else if (!realpath(hp, hroot)) {
		*hroot = 0;
		return errno;
	} else
		*groot = 0;
	return 0;
}

/* ------------------------------------------------------------ the calls */

int kcall(Z8K *c, unsigned n)	/* -2: not one of these */
{
	Args a = { c, 0 };
	Ad p;
	int e = 0, i;
	switch (n) {
	case 25: {	/* stime */
		long t = (long)a_int(&a) << 16;
		t |= a_int(&a);
		if (!suser()) return sc_err(c, EPERM);
		set_time((int32_t)t);
		return sc_ok(c, c->r[4]); }
	case 39:	/* setpgrp (1), getpgrp (0): the group of the model; signals of the runner reach the process as before */
		if (a_int(&a)) { pid_setgroup(pgrp, gpid(getpid())); pgrp = gpid(getpid()); ktab_pgrp(pgrp); line_newpgrp(); if (net_on) setsid(); }	/* setsid: the pseudo terminal it opens next is its own (net.c) */
		return sc_ok(c, pgrp ? pgrp : ktab_getpgrp());
	case 44:	/* profil(buffer, size, offset, scale) */
		p = a_ptr(&a);
		pr[0].seg = 0; pr[0].base = p;
		pr[0].size = a_int(&a); pr[0].off = a_int(&a); pr[0].scale = a_int(&a);
		npr = pr[0].scale != 0;
		c->prof = prof_tick;
		c->prof_next = npr ? c->icount + TICK : UINT64_MAX;
		return sc_ok(c, c->r[4]);
	case 51: e = sysacct(c, a_ptr(&a)); break;
	case 52:	/* sprofil(segment, buffer, size, offset, scale): a buffer per segment, 10 at most; segment 0 with the scale 0 ends it */
		i = a_int(&a);
		if (!i) {
			Args b = a;
			a_int(&b); a_int(&b); a_int(&b); a_int(&b);
			if (!a_int(&b)) { kc_prof_reset(c); return sc_ok(c, c->r[4]); }
		}
		if (npr == 10) return sc_err(c, 37);	/* ENOPROF */
		pr[npr].seg = i > 0x7F ? i >> 8 & 0x7F : i;
		pr[npr].base.seg = a_int(&a) >> 8 & 0x7F; pr[npr].base.off = a_int(&a);
		pr[npr].size = a_int(&a); pr[npr].off = a_int(&a); pr[npr].scale = a_int(&a);
		npr++;
		c->prof = prof_tick;
		if (c->prof_next == UINT64_MAX) c->prof_next = c->icount + TICK;
		return sc_ok(c, c->r[4]);
	case 56: {	/* sgstat(table): the ten code segments (mkseg.c): segment << 8, size; the rest %FF00, 0 */
		int j = 0;
		p = a_ptr(&a);
		for (i = 0; i < 128 && j < 10; i++) {
			unsigned sz = (segcode[i] + 255) & ~255u;
			if (!sz) continue;
			gputw(c, p, i << 8); p.off += 2;
			gputw(c, p, sz >= 0x10000 ? 0xFFFE : sz); p.off += 2;
			j++;
		}
		for (; j < 10; j++) { gputw(c, p, 0xFF00); p.off += 2; gputw(c, p, 0); p.off += 2; }
		return sc_ok(c, 0); }
	case 61: e = chroot_(c, a_ptr(&a)); break;
	case 62: {	/* mdmctl(request, mask, major): the sio driver has the two requests (t|19 read, t|20 set); nsiochan 8 */
		int req = a_int(&a), major;
		char b[32];
		p = a_ptr(&a);
		major = (int16_t)a_int(&a);
		if (major != 8) return sc_err(c, ENODEV);	/* no board of that major */
		own_mdm = line_modem();
		if (req == 0x7413) gputl(c, p, own_mdm);
		else if (req == 0x7414) {
			own_mdm = ((uint32_t)gw(c, p) << 16 | gw(c, (Ad){ p.seg, p.off + 2 })) & 0xFF;
			snprintf(b, sizeof b, "%x", own_mdm);
			state_put("modem", b);
		} else return sc_err(c, EINVAL);
		return sc_ok(c, 0); }
	default: return -2;
	}
	return e ? sc_err(c, e) : sc_ok(c, 0);
}
