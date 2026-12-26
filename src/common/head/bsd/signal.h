/*
 * signal.h: the signals of BSD: a handler stays set, and its signal waits while it runs. Only with the kernel for the network.
 */

#ifndef SIG_DFL
#ifdef INET
#include <../sys/signal.h>
#else
#define	INET
#include <../sys/signal.h>
#undef	INET
#endif

int	(*signal())();
typedef	int (*sig_t)();
#define	SIG_DFL	(int (*)())0
#define	SIG_IGN	(int (*)())1
#define	SIG_ERR	(int (*)())-1

struct	sigvec {
	int	(*sv_handler)();
	long	sv_mask;
	int	sv_flags;
};
#define	sv_onstack	sv_flags
long	sigblock(), sigsetmask();
#endif
