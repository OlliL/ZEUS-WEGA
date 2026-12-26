/*
 * errno.h: the errors of the kernel up to 38, those of the network from 40 on. The first ones stand here once more, as
 * sys/user.h, which has them, is not included everywhere, and <errno.h> would find this file again.
 */
#ifndef	EPERM
#define	EPERM		1
#define	ENOENT		2
#define	ESRCH		3
#define	EINTR		4
#define	EIO		5
#define	ENXIO		6
#define	EBADF		9
#define	ENOMEM		12
#define	EACCES		13
#define	EFAULT		14
#define	EBUSY		16
#define	EEXIST		17
#define	ENODEV		19
#define	ENOTDIR		20
#define	EISDIR		21
#define	EINVAL		22
#define	ENFILE		23
#define	EMFILE		24
#define	ENOTTY		25
#define	ENOSPC		28
#define	ESPIPE		29
#define	EROFS		30
#define	EPIPE		32
#endif
#include <sys/neterr.h>
