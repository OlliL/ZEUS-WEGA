/* drv_fd.c - fd, the floppy disk (src/wega/uts/dev/fd.c): block and raw, the drive in the low two bits of the minor, the format
 * in the upper four; the image of the drive's disk is the model (the runner links it to the disk in the drive). An image
 * without write permission is a write protected disk: fdopen does not look (it opens), a write ends with EIO (the 8-bit
 * side answers C3, fdint sets B_ERROR; its messages on the system console are not printed) */
#include "wega.h"

/* the blocks of 512 bytes of a floppy by its format (fd.c fdblocks: the upper 4 bits of the minor) */
static const int fdblocks[16] = { 0, 500, 640, 320, 800, 1280, 1440, 1600, 720, 360, 720 };

static int fd_ioctl(Z8K *c, int e, int fd, unsigned cmd, Ad p)	/* fdioctl: SHOWFD, else EINVAL */
{
	int b = fdblocks[(devent[e].minor >> 4) & 15];
	(void)fd;
	if (cmd != (('f' << 8) | 0) || !b) return -EINVAL;
	gputw(c, p, b);
	return 0;
}

static int fdmode[256];	/* per host fd: the mode the guest opened it with (a disk changed in the drive is opened so again) */

static int fd_open(int e, int mode)	/* a write protected disk opens for writing too */
{
	int r = backend_open(e, mode);
	if (r == -EACCES && (mode & 3)) r = backend_open(e, 0);
	if (r >= 0 && r < 256) fdmode[r] = mode & 3;
	return r;
}

/* The drive reads the disk that is in it: another disk put in while the device is open (operator insert: the link of the
   drive points to another image) is read and written from then on, at the same offset (fd.c knows no change of disk) */
static int fd_disk(int e, int fd)
{
	const char *path = devent[e].model + 6;
	struct stat a, b;
	off_t off;
	int n;
	if (strncmp(devent[e].model, "image:", 6) || fd < 0 || fd >= 256 || stat(path, &a) < 0 || fstat(fd, &b) < 0 ||
	    (a.st_dev == b.st_dev && a.st_ino == b.st_ino))
		return 0;
	if ((off = lseek(fd, 0, SEEK_CUR)) < 0) return -errno;
	n = open(path, fdmode[fd]);
	if (n < 0 && errno == EACCES && fdmode[fd]) n = open(path, O_RDONLY);
	if (n < 0) return -errno;
	if (dup2(n, fd) < 0) { close(n); return -errno; }
	close(n);
	return lseek(fd, off, SEEK_SET) < 0 ? -errno : 0;
}

/* A disk has the blocks of its format and no more: a request for a block behind them ends with EIO (fdint: the error of the 8 bit side); a block
   device has written the blocks in front of it (writei). An image shorter than its format reads as zeros behind its end. */
static int fd_rw(int e, int fd, int wr, uint8_t *buf, int n)
{
	long size = fdblocks[(devent[e].minor >> 4) & 15] * 512L;
	off_t off;
	int k, m = n;
	if ((k = fd_disk(e, fd)) < 0) return k;
	if (!size || (off = lseek(fd, 0, SEEK_CUR)) < 0 || n <= 0) return -2;	/* no format: the image as it is */
	if (off + n > size) m = devent[e].type == 'c' || !wr || off >= size ? 0 : size - off;
	if (m) {
		k = wr ? write(fd, buf, m) : read(fd, buf, m);
		if (k < 0) return wr && errno == EBADF ? -EIO : -errno;	/* EBADF: opened for reading, a protected disk */
		if (!wr && k < m) {
			memset(buf + k, 0, m - k);
			if (lseek(fd, off + m, SEEK_SET) < 0) return -errno;
		}
	}
	return m < n ? -EIO : n;
}

const Driver drv_fd = { "fd", fd_open, backend_close, fd_ioctl, fd_rw };
