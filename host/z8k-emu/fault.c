/* fault.c - file systems that are full and blocks that cannot be read ("space" and "bad" lines of the machine; increment 175, A4)
 *
 * space DIR BLOCKS [INODES]   the files below the guest directory DIR (. : the directory the steps start in) lie on a file system that
 *	has BLOCKS blocks of 512 bytes (and INODES i-nodes) free when the run begins. What the files need is counted as the kernel allocates
 *	it (bmap: 10 direct blocks, then the indirect ones; a directory one block), from the files there at the moment, so a removed file gives
 *	its blocks back. As writei: what fits is written, the offset moves, then the call fails with ENOSPC; a new file, directory or
 *	device without a free i-node fails with ENOSPC too. A file with holes counts as one without.
 * bad FILE BLOCK [write]      block BLOCK (from 0) of FILE (a file of the guest, or an image a device of the machine has as its backend)
 *	cannot be read: a read gets what lies in front of it, then the call fails with EIO (readi: the offset has moved); so does a write that
 *	changes a part of the block (writei reads it first). write: every write to the block fails.
 *
 * The message of the kernel on the system console ("no space on dev ...") is not printed. */
#include "wega.h"

#define NSP 8
#define NBAD 32

static struct { char host[PATH_MAX]; long blocks, inodes, base, ibase; } sp[NSP];
static int nsp;
static struct { char file[256]; long block; int wr; } bad[NBAD];
static int nbad;
static char cwd0[PATH_MAX];

static long nblocks(long size)	/* the blocks of a file of this size */
{
	long d = (size + 511) / 512, n = d;
	if (d > 10) n += 1;
	if (d > 138) n += 1 + (d - 138 + 127) / 128;
	return n;
}

static struct { dev_t dev; ino_t ino; } *seen;
static int nseen, capseen;

static int once(const struct stat *st)	/* a file with several names counts once */
{
	int i;
	if (st->st_nlink < 2) return 1;
	for (i = 0; i < nseen; i++) if (seen[i].dev == st->st_dev && seen[i].ino == st->st_ino) return 0;
	if (nseen == capseen) seen = realloc(seen, (capseen = capseen * 2 + 64) * sizeof *seen);
	seen[nseen].dev = st->st_dev;
	seen[nseen++].ino = st->st_ino;
	return 1;
}

static void walk(const char *dir, long *b, long *in)
{
	char p[PATH_MAX];
	struct dirent *de;
	struct stat st;
	DIR *d = opendir(dir);
	if (!d) return;
	while ((de = readdir(d))) {
		if (!strcmp(de->d_name, ".") || !strcmp(de->d_name, "..") || !strncmp(de->d_name, ".wh.", 4) ||
		    !strncmp(de->d_name, ".z8k_", 5)) continue;
		if (snprintf(p, sizeof p, "%s/%s", dir, de->d_name) >= (int)sizeof p || lstat(p, &st) < 0) continue;
		if (S_ISDIR(st.st_mode)) { ++*b; ++*in; walk(p, b, in); }
		else if (S_ISREG(st.st_mode) && once(&st)) { *b += nblocks(st.st_size); ++*in; }
	}
	closedir(d);
}

static int below(const char *path, const char *dir)
{
	size_t l = strlen(dir);
	return !strncmp(path, dir, l) && (path[l] == '/' || !path[l]);
}

static int sp_of(const char *path)	/* the space line of a host path: the longest */
{
	int i, r = -1;
	for (i = 0; i < nsp; i++)
		if (below(path, sp[i].host) && (r < 0 || strlen(sp[i].host) > strlen(sp[r].host))) r = i;
	return r;
}

static void used(int s, long *b, long *in)
{
	struct stat st;
	char pb[PATH_MAX];
	const char *p;
	int f;
	*b = *in = 0;
	nseen = 0;
	walk(sp[s].host, b, in);
	for (f = 0; f < 64; f++)	/* files of this process without a name any more (temporary files) */
		if (fstat(f, &st) == 0 && S_ISREG(st.st_mode) && st.st_nlink == 0 && (p = fdpath(f, pb, sizeof pb)) && below(p, sp[s].host))
			*b += nblocks(st.st_size), ++*in;
}

void fault_start(void)
{
	const char *a, *b, *ov = getenv("Z8K_OVERLAY");
	char hb[PATH_MAX], hp[PATH_MAX], f[1300], n[32];
	long x, y;
	int i, o;
	FILE *fp;
	if (!run_active()) return;
	if (!getcwd(cwd0, sizeof cwd0)) return;
	for (i = 0; nsp < NSP && run_space(i, &a, &x, &y); i++) {
		if (*a != '/') snprintf(hp, sizeof hp, "%.3000s/%.1000s", cwd0, a);
		else if (!strncmp(a, "/tmp", 4) || !ov || !*ov) snprintf(hp, sizeof hp, "%s", hostpath(a, hb, 1100));
		else snprintf(hp, sizeof hp, "%.3000s%.1000s", ov, a[1] ? a : "");	/* what a run writes into the tree lies in the layer */
		if (!realpath(hp, sp[nsp].host)) {	/* not there yet */
			char par[PATH_MAX];
			if (!realpath(*a != '/' ? cwd0 : ov && *ov ? ov : root, par)) continue;
			if (snprintf(sp[nsp].host, sizeof sp[0].host, "%.3000s%s%.1000s", par, *a == '/' ? "" : "/", a[1] || *a != '/' ? a : "") < 0) continue;
		}
		sp[nsp].blocks = x;
		sp[nsp].inodes = y;
		snprintf(n, sizeof n, "space.%d", i);
		if (!run_file(n, f, sizeof f)) continue;
		if ((o = open(f, O_WRONLY | O_CREAT | O_EXCL, 0644)) >= 0) {	/* the first process of the run: what is there now */
			nsp++;
			used(nsp - 1, &sp[nsp - 1].base, &sp[nsp - 1].ibase);
			if (dprintf(o, "%ld %ld\n", sp[nsp - 1].base, sp[nsp - 1].ibase) < 0) { /* nothing */ }
			close(o);
		} else if ((fp = fopen(f, "r"))) {
			if (fscanf(fp, "%ld %ld", &sp[nsp].base, &sp[nsp].ibase) == 2) nsp++;
			fclose(fp);
		}
	}
	for (i = 0; nbad < NBAD && run_bad(i, &a, &x, &o); i++) {
		snprintf(bad[nbad].file, sizeof bad[0].file, "%s", a);
		bad[nbad].block = x;
		bad[nbad++].wr = o;
	}
	(void)b;
}

static int bad_is(int i, const struct stat *st)	/* the open file st is that of the line i */
{
	char b[PATH_MAX], hb[1100];
	struct stat o;
	if (bad[i].file[0] == '/') { if (stat(hostpath(bad[i].file, hb, sizeof hb), &o) < 0) return 0; }
	else {
		snprintf(b, sizeof b, "%.3000s/%.250s", cwd0, bad[i].file);
		if (stat(b, &o) < 0) return 0;
	}
	return o.st_dev == st->st_dev && o.st_ino == st->st_ino;
}

/* The bytes of a read or write of n bytes on the host fd that still go, and the error behind them; -1: all, no error */
int fault_rw(int fd, int wr, int n, int *err)
{
	struct stat st;
	char pb[PATH_MAX];
	const char *p;
	long at, end, m = n, b, in, fr, sz;
	int i, s;
	if ((!nbad && !(wr && nsp)) || n <= 0 || fstat(fd, &st) < 0 || !S_ISREG(st.st_mode)) return -1;
	at = wr && (fcntl(fd, F_GETFL) & O_APPEND) ? (long)st.st_size : (long)lseek(fd, 0, SEEK_CUR);
	if (at < 0) return -1;
	for (i = 0; i < nbad; i++) {
		long lo = bad[i].block * 512, hi = lo + 512;
		if (at >= hi || at + m <= lo || lo >= st.st_size || !bad_is(i, &st)) continue;
		if (wr && !bad[i].wr && at <= lo && at + m >= hi) continue;	/* the whole block is written: it is not read */
		m = at > lo ? 0 : lo - at;
		*err = EIO;
	}
	if (wr && nsp && (p = fdpath(fd, pb, sizeof pb)) && (s = sp_of(p)) >= 0) {
		sz = st.st_size;
		end = at + m > sz ? at + m : sz;
		if (nblocks(end) > nblocks(sz)) {
			used(s, &b, &in);
			fr = sp[s].blocks + sp[s].base - b;
			if (nblocks(end) - nblocks(sz) > fr) {
				long e = (sz + 511) / 512 * 512;	/* the end of the last block it has */
				while (nblocks(e + 512) - nblocks(sz) <= fr) e += 512;
				m = e > at ? e - at : 0;
				*err = ENOSPC;
			}
		}
	}
	return m < n ? (int)m : -1;
}

int fault_space(void) { return nsp; }

int fault_new(const char *hp)	/* a new name of the host: ENOSPC when its file system has no i-node (or no block for a directory) */
{
	char d[PATH_MAX], r[PATH_MAX];
	const char *sl = strrchr(hp, '/');
	struct stat st;
	long b, in;
	int s;
	if (!nsp || lstat(hp, &st) == 0) return 0;
	if (sl) snprintf(d, sizeof d, "%.*s", sl == hp ? 1 : (int)(sl - hp), hp);
	else snprintf(d, sizeof d, ".");
	if (!realpath(d, r)) return 0;
	{	/* a directory that only the tree has: the new file goes into the layer (layer_cow) */
		const char *ov = getenv("Z8K_OVERLAY"), *rr = realroot();
		size_t l = strlen(rr);
		char ro[PATH_MAX], t[2 * PATH_MAX];
		if (ov && *ov && below(r, rr) && strcmp(rr, "/") && realpath(ov, ro)) {
			snprintf(t, sizeof t, "%s%s", ro, r + l);
			snprintf(r, sizeof r, "%.*s", (int)sizeof r - 1, t);
		}
	}
	if ((s = sp_of(r)) < 0 || sp[s].inodes < 0) return 0;
	used(s, &b, &in);
	return in - sp[s].ibase >= sp[s].inodes ? ENOSPC : 0;
}

/* "fail PROG CALL N [ERRNO]": the Nth call CALL of the program PROG (its last path component) ends with ERRNO and does nothing.
   Counted from the exec; a child counts on from its parent's number. */
static int fcount[8], fmine[8], nfail;

void fault_exec(const char *prog)
{
	const char *p, *b = strrchr(prog, '/');
	int i, x;
	b = b ? b + 1 : prog;
	for (i = 0; i < 8 && run_fail(i, &p, &x, &x, &x); i++) {
		fcount[i] = 0;
		fmine[i] = !strcmp(p, b);
	}
	nfail = i;
}

int fault_call(unsigned n)	/* 0, or the error of this call */
{
	const char *p;
	int i, call, nth, err, r = 0;
	for (i = 0; i < nfail; i++)
		if (fmine[i] && run_fail(i, &p, &call, &nth, &err) && (unsigned)call == n && ++fcount[i] == nth) r = err;
	return r;
}
