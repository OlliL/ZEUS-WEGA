/*
 * param.h: what the network takes from the kernel it is built into, in the place of h/param.h, h/types.h and
 * machine/machparam.h of 2.11BSD. The first header of every file (if_sl.c, if_ether.c: the second), so the short names
 * stand in front of everything else.
 */

#ifndef	_NET_PARAM_
#define	_NET_PARAM_

#include "../machine/names.h"
#include <sys/param.h>

#ifndef	NULL
#define	NULL	0
#endif

typedef	unsigned char	u_char;
typedef	unsigned short	u_short;
typedef	unsigned int	u_int;
typedef	unsigned long	u_long;
typedef	unsigned int	size_t;
typedef	unsigned short	uid_t;
typedef	unsigned short	gid_t;
typedef	unsigned int	memaddr;
typedef	long		ubadr_t;

/* the Z8000 has the byte order of the network */
#define	LITTLE	1234
#define	BIG	4321
#define	PDP	3412
#define	ENDIAN	BIG
#define	ntohl(x)	(x)
#define	ntohs(x)	(x)
#define	htonl(x)	(x)
#define	htons(x)	(x)

/* a cluster: 1 KB, as on the PDP-11 (there two pages of 512 bytes; CLSIZE is another thing here, see sys/tty.h) */
#define	NBPG		512
#define	CLBYTES		1024
#define	CLOFSET		(CLBYTES-1)
#define	CLSHIFT		10

#define	PSOCK		26
#define	NBBY		8

#define	MIN(a,b)	(((a)<(b))?(a):(b))
#define	MAX(a,b)	(((a)>(b))?(a):(b))
#define	howmany(x, y)	(((x)+((y)-1))/(y))
#define	roundup(x, y)	((((x)+((y)-1))/(y))*(y))

/*
 * Interrupts are on or off, nothing between. The input of the network is a process (netproc) and never interrupts a
 * system call, so splnet has nothing to do. All three give or take the FCW.
 */
#define	splnet()	nspl()
#define	splimp()	dvi()
#define	splhigh()	dvi()
#define	splx(s)		rvi(s)

/* network and kernel are one program: no way between two address spaces */
#define	mfkd(p)		(*(p))
#define	mtkd(p, v)	(*(p) = (v))

#include "../machine/net_mac.h"

#endif
