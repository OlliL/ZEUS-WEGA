/* drv_fd.c - fd, the floppy disk (src/uts/dev/fd.c): block and raw, the drive in the low two bits of the minor, the format
 * in the upper four; the image of the drive's disk is the model (the runner links it to the disk in the drive) */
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

/* A disk has the blocks of its format and no more: a request for a block behind them ends with EIO (fdint: the error of the 8 bit side); a block
   device has written the blocks in front of it (writei). An image shorter than its format reads as zeros behind its end. */
static int fd_rw(int e, int fd, int wr, uint8_t *buf, int n)
{
	long size = fdblocks[(devent[e].minor >> 4) & 15] * 512L;
	off_t off;
	int k, m = n;
	if (!size || (off = lseek(fd, 0, SEEK_CUR)) < 0 || n <= 0) return -2;	/* no format: the image as it is */
	if (off + n > size) m = devent[e].type == 'c' || !wr || off >= size ? 0 : size - off;
	if (m) {
		k = wr ? write(fd, buf, m) : read(fd, buf, m);
		if (k < 0) return -errno;
		if (!wr && k < m) {
			memset(buf + k, 0, m - k);
			if (lseek(fd, off + m, SEEK_SET) < 0) return -errno;
		}
	}
	return m < n ? -EIO : n;
}

const Driver drv_fd = { "fd", backend_open, backend_close, fd_ioctl, fd_rw };
