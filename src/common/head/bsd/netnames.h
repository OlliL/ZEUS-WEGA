/*
 * netnames.h: short names for the functions of the network library that are alike in the first 7 characters; more the linker does
 * not see. Every header that declares one of them includes this.
 */

#ifndef _NETNAMES_H_
#define	_NETNAMES_H_

/* system calls: the names the kernel uses too */
#define	getsockname	gtsname
#define	getsockopt	gtsopt

#define	gethostname	ghstnam
#define	gethostid	ghstid
#define	gethostbyname	ghbynam
#define	gethostbyaddr	ghbyadr
#define	gethostent	ghstent
#define	sethostent	shstent
#define	sethostfile	shstfil
#define	endhostent	ehstent
#define	getnetbyname	gnbynam
#define	getnetbyaddr	gnbyadr
#define	getservbyname	gsbynam
#define	getservbyport	gsbyprt
#define	getservent	gsvent
#define	getprotobyname	gpbynam
#define	getprotobynumber gpbynum
#define	getprotoent	gpent
#define	inet_netof	inetnof

#endif
