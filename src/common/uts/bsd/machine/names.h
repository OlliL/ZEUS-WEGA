/*
 * names.h: short names for what the linker would mix up (it looks at 7 characters), and for names our kernel uses for
 * something else.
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

/* names of the network that are alike in the first 7 characters */
#define	getsockname		gtsname
#define	getsockopt		gtsopt
#define	ifa_ifwithdstaddr	ifa_dst
#define	ifa_ifwithnet		ifa_net
#define	in_pcbdisconnect	in_pcdis
#define	ipforward_rt		ipfwrt
#define	ipforward_srcrt		ipfwsrc
#define	rawintrq		rawinq
#define	sbappendaddr		sbapaddr
#define	sbappendrecord		sbaprec
#define	sbappendrights		sbaprig
#define	soconnect2		socon2
#define	soisconnecting		soconing
#define	soisdisconnecting	sodising
#define	sl_compress_init	slcinit
#define	sl_compress_tcp		slcxmit
#define	sl_uncompress_tcp	slcrecv
#define	tcp_ctloutput		tcp_cto
#define	tcp_debx		tcpdebx
#define	tcp_initopt		tcpiopt
#define	tcp_outflags		tcpoflg
#define	tcp_usrclosed		tcpucls
