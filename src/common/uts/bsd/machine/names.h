/*
 * names.h: other names for what our kernel uses for something else.
 */

/* the kernel has its own functions of this name, with other results or other rules */
#ifdef NETSUB			/* netsub.c calls those of the kernel */
#define	KCOPYIN		copyin
#define	KCOPYOUT	copyout
#else
#define	copyin		ncopyin
#define	copyout		ncpyout
#endif
#define	bcopy		nbcopy
#define	bzero		nbzero
#define	mfree		mbfree
#define	time		nettv
