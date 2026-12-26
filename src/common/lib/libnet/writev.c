/*
 * writev.c: one write for all pieces when they are small, so that a message stays one piece.
 */

#include <sys/types.h>
#include <sys/uio.h>

#define	SMALL	256

writev(fd, iov, n)
register struct iovec *iov;
register n;
{
	char buf[SMALL];
	register i, len;
	int done;

	len = 0;
	for (i = 0; i < n; i++)
		len += iov[i].iov_len;
	if (len <= SMALL) {
		len = 0;
		for (i = 0; i < n; i++) {
			bcopy(iov[i].iov_base, &buf[len], iov[i].iov_len);
			len += iov[i].iov_len;
		}
		return(write(fd, buf, len));
	}
	done = 0;
	for (i = 0; i < n; i++) {
		if ((len = write(fd, iov[i].iov_base, iov[i].iov_len)) < 0)
			return(done ? done : -1);
		done += len;
		if (len != iov[i].iov_len)
			break;
	}
	return(done);
}
