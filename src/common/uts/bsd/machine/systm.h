/*
 * systm.h: the variables of the kernel the network looks at (sys/systm.h itself declares time and mfree in another way)
 */
extern	int	selwait;
extern	int	netoff;		/* the network is not there: every call of a socket gives ENETDOWN */
