/*
 * scanw and friends
 *
 * 1/26/81 (Berkeley) @(#)scanw.c	1.1
 */

# include	"curses.ext"

/*
 *	The arguments are handed on as scanf of the libc does: _doscan takes the first five (segmented: two)
 * from regs, whether they came in registers or not, the others from the stack.
 */

/*
 *	This routine implements a scanf on the standard screen.
 */
#ifndef SEG
scanw(fmt, a1, a2, a3, a4, a5, args)
#else
scanw(fmt, a1, a2, args)
#endif
char	*fmt;
#ifndef SEG
int	*a3, *a4, *a5;
#endif
int	*a1, *a2, *args; {

	struct { int *r0, *r1, *r2, *r3, *r4; } regs;

	regs.r0 = a1;
	regs.r1 = a2;
#ifndef SEG
	regs.r2 = a3;
	regs.r3 = a4;
	regs.r4 = a5;
#endif
	return _sscans(stdscr, fmt, &regs, &args);
}

/*
 *	This routine implements a scanf on the given window.
 */
#ifndef SEG
wscanw(win, fmt, a1, a2, a3, a4, a5, args)
#else
wscanw(win, fmt, a1, a2, args)
#endif
WINDOW	*win;
char	*fmt;
#ifndef SEG
int	*a3, *a4, *a5;
#endif
int	*a1, *a2, *args; {

	struct { int *r0, *r1, *r2, *r3, *r4; } regs;

	regs.r0 = a1;
	regs.r1 = a2;
#ifndef SEG
	regs.r2 = a3;
	regs.r3 = a4;
	regs.r4 = a5;
#endif
	return _sscans(win, fmt, &regs, &args);
}

/*
 *	This routine actually executes the scanf from the window.
 *
 *	This is really a modified version of "sscanf".  As such,
 * it assumes that sscanf interfaces with the other scanf functions
 * in a certain way.  If this is not how your system works, you
 * will have to modify this routine to use the interface that your
 * "sscanf" uses.
 */
_sscans(win, fmt, regs, args)
WINDOW	*win;
char	*fmt;
int	**regs, **args; {

	char	buf[100];
	FILE	junk;

	junk._flag = _IOREAD|_IOSTRG;
	junk._base = junk._ptr = buf;
	if (wgetstr(win, buf) == ERR)
		return ERR;
	junk._cnt = strlen(buf);
	return _doscan(&junk, fmt, regs, args);
}
