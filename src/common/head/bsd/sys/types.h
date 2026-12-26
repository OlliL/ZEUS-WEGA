/*
 * types.h: the types of ZEUS and WEGA, and those of BSD beside them.
 */

#ifndef _TYPES_
#define	_TYPES_

typedef	struct { int r[1]; } *	physadr;
typedef	unsigned short	ushort;
typedef	char		cnt_t;
typedef	long		daddr_t;
typedef	char *		caddr_t;
typedef	long		saddr_t;	/* segmented address */
typedef	long		paddr_t;	/* physical address */
typedef	long		uaddr_t;	/* user address */
typedef	unsigned int	ino_t;
typedef	long		time_t;
typedef	int		label_t[10];	/* regs 8-15, pcseg pcoff */
typedef	int		dev_t;
typedef	long		off_t;

typedef	unsigned char	u_char;
typedef	unsigned short	u_short;
typedef	unsigned int	u_int;
typedef	unsigned long	u_long;
typedef	unsigned int	size_t;
typedef	int		ssize_t;
typedef	unsigned short	uid_t;
typedef	unsigned short	gid_t;
typedef	int		pid_t;
typedef	unsigned short	mode_t;
typedef	unsigned int	memaddr;

#define	major(x)	((int)(((int)(x)>>8)&0377))
#define	minor(x)	((int)((x)&0377))
#define	makedev(x,y)	((dev_t)(((x)<<8) | (y)))

#define	NBBY		8		/* number of bits in a byte */
#define	howmany(x, y)	(((x)+((y)-1))/(y))

#ifndef Z8000
#define	Z8000
#endif

#include <sys/select.h>

/* what does not give an int and stands in no header of ZEUS and WEGA */
long	time(), lseek(), atol();
char	*malloc(), *ctime();

#endif
