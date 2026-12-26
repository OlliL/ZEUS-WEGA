/*
 * kernel.h: the time. It is a long and a count of ticks here (time, lbolt); nettvset() makes a struct timeval of both.
 */
extern	int	hz;
extern	struct	timeval time;
#define	cpfromkern(from, to, n)	(nettvset(), bcopy((caddr_t)(from), (caddr_t)(to), n))
