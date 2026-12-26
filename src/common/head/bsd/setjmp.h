/*
 * setjmp.h: setjmp and longjmp with the mask of the signals, on setret and longret of libc.
 */

typedef	int	jmp_buf[12];

long	sigblock();
#define	setjmp(e)	(*(long *)&(e)[10] = sigblock(0L), setret(e))
