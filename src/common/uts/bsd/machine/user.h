/*
 * user.h: the user structure of the kernel with the names of 2.11BSD
 */
#ifndef	_NET_USER_
#define	_NET_USER_

#include <sys/signal.h>
#include <sys/dir.h>
#include <sys/mmu.h>
#include <sys/s.out.h>
#include <sys/user.h>

#define	u_qsave		u_qsav[0]
#define	setjmp(l)	(save(l) ? (setscr(), 1) : 0)
#endif
