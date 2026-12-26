/* reclock.c - the record locks of the kernel: lkdata, unlk and what they mean for read, write and creat (src/common/uts/sys/lock.c, sys2.c;
 * increment 175, A3). The processes of the guest are processes of the host, so the host keeps the locks: open file description locks on a
 * descriptor of our own for every file locked (above the guest's numbers). They belong to the process: a child does not have them (it closes
 * its copies), they go with the process, with unlk and with the last close of the file by the process.
 *
 * Not as the kernel: no EDEADLOCK (two processes that wait for each other do so for ever), no limit of the table. A host without such locks
 * (macOS) has its POSIX locks: there the first close of the file by the process gives them up. */
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include "wega.h"

#ifdef F_OFD_SETLK
#define SETLK F_OFD_SETLK
#define SETLKW F_OFD_SETLKW
#define GETLK F_OFD_GETLK
#else
#define SETLK F_SETLK
#define SETLKW F_SETLKW
#define GETLK F_GETLK
#endif
#define MAXLOCK (1L << 30)	/* the end of a lock without length */
#define NLK 64

static struct { dev_t dev; ino_t ino; int fd; } lk[NLK];
static int nlk;

static int lk_find(const struct stat *st)
{
	int i;
	for (i = 0; i < nlk; i++) if (lk[i].dev == st->st_dev && lk[i].ino == st->st_ino) return i;
	return -1;
}

/* the host path of an open file; its name may be gone (passwd unlocks /etc/passwd after it has put a new one there): then the host's
 * name of the descriptor */
static const char *lk_path(int fd, char *b, size_t n)
{
	const char *hp = fdpath(fd, b, n);
	struct stat a, o;
	if (hp && stat(hp, &a) == 0 && fstat(fd, &o) == 0 && a.st_dev == o.st_dev && a.st_ino == o.st_ino) return hp;
	snprintf(b, n, "/dev/fd/%d", fd);
	return b;
}

/* our descriptor of the file of the guest's fd, open for reading and writing; -errno */
static int lk_open(int fd, const struct stat *st)
{
	char b[PATH_MAX];
	const char *hp = lk_path(fd, b, sizeof b);
	int i = lk_find(st), f, hi;
	if (i >= 0) return lk[i].fd;
	if (nlk == NLK) return -EAGAIN;
	f = UM_RETRY(hp, S_IRUSR | S_IWUSR, open(hp, O_RDWR));
	if (f < 0) return -errno;
	hi = fcntl(f, F_DUPFD_CLOEXEC, 500);
	close(f);
	if (hi < 0) return -errno;
	lk[nlk].dev = st->st_dev;
	lk[nlk].ino = st->st_ino;
	lk[nlk].fd = hi;
	return lk[nlk++].fd;
}

static void lk_drop(int i)
{
	close(lk[i].fd);
	lk[i] = lk[--nlk];
}

void lk_fork(void) { while (nlk) lk_drop(nlk - 1); }	/* the child: the locks stay with the parent, whose descriptors these are too */

void lk_close(void)	/* the guest has closed a descriptor: the locks of a file it has no other one of go */
{
	struct stat st;
	int i, f;
	for (i = nlk - 1; i >= 0; i--) {
		for (f = 0; f < 64; f++)
			if (fstat(f, &st) == 0 && st.st_dev == lk[i].dev && st.st_ino == lk[i].ino) break;
		if (f == 64) lk_drop(i);
	}
}

int lk_call(Z8K *c, unsigned n, uint32_t *at)	/* lkdata (49), unlk (50): 0 and the start of the region, or the errno */
{
	Args a = { c, 0 };
	int fd = a_int(&a), flag = a_int(&a), f, w;
	Ad p = a_ptr(&a);
	uint8_t b[10];
	struct stat st;
	struct flock fl = { 0 };
	long lb, len;

	if (fstat(fd, &st) < 0) return EBADF;
	f = fcntl(fd, F_GETFL);
	if ((f & O_ACCMODE) == O_RDONLY) {
		char hb[PATH_MAX];
		if (!um_writable(lk_path(fd, hb, sizeof hb))) return EACCES;
	}
	if (S_ISFIFO(st.st_mode)) return ESPIPE;
	if (!S_ISREG(st.st_mode) || devfd(fd) >= 0) return EACCES;
	gread(c, p, b, 10);
	if (flag < 0 || flag > 7) return EINVAL;
	len = (int32_t)be32(b);
	if (flag & 2) {	/* LKEXP */
		lb = (int32_t)be32(b + 4);
		w = b[8] << 8 | b[9];
		if (w == 1) lb += lseek(fd, 0, SEEK_CUR);
		else if (w == 2) lb += st.st_size;
	} else
		lb = lseek(fd, 0, SEEK_CUR);
	if (lb < 0) return EINVAL;
	if (len == 0) len = MAXLOCK - lb;
	if (len <= 0) return EINVAL;
	*at = lb;
	fl.l_whence = SEEK_SET;
	fl.l_start = lb;
	fl.l_len = len;
	if (n == 50) {
		int i = lk_find(&st);
		if (i < 0) return 0;
		fl.l_type = F_UNLCK;
		return fcntl(lk[i].fd, SETLK, &fl) < 0 ? errno : 0;
	}
	if ((f = lk_open(fd, &st)) < 0) return -f;
	fl.l_type = flag & 1 ? F_WRLCK : F_RDLCK;	/* LKEXCLUSIVE */
	if (fcntl(f, flag & 4 ? SETLK : SETLKW, &fl) < 0)	/* LKNOBLOCK */
		return errno == EAGAIN ? EACCES : errno;
	return 0;
}

/* read, write: sleeps while another process has the region locked (a lock for reading only is no bar to a read); 0 or EINTR.
 * n 0: the whole file (creat of a file that is there) */
int lk_wait(int fd, int wr, int n)
{
	struct flock fl;
	struct stat st;
	int f = fd, i;
	if (!run_active()) return 0;
	if (nlk && fstat(fd, &st) == 0 && (i = lk_find(&st)) >= 0) {	/* our own locks do not count: asked through our descriptor */
		long at = lseek(fd, 0, SEEK_CUR);
		if (at < 0) return 0;
		f = lk[i].fd;
		lseek(f, at, SEEK_SET);
	}
	for (;;) {
		memset(&fl, 0, sizeof fl);
		fl.l_type = wr ? F_WRLCK : F_RDLCK;
		fl.l_whence = n ? SEEK_CUR : SEEK_SET;
		fl.l_len = n;
		if (fcntl(f, GETLK, &fl) < 0 || fl.l_type == F_UNLCK) return 0;
		if (sig_any) return EINTR;
		usleep(5000);
	}
}

int lk_wait_path(const char *hp)	/* creat of a file that is there: sleeps while any part of it is locked */
{
	struct stat st;
	int fd, e;
	if (!run_active() || stat(hp, &st) < 0 || !S_ISREG(st.st_mode) || (fd = open(hp, O_RDONLY | O_CLOEXEC)) < 0) return 0;
	e = lk_wait(fd, 1, 0);
	close(fd);
	return e;
}
