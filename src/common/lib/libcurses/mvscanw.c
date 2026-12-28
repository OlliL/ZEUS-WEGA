# include	"curses.ext"

/*
 * implement the mvscanw commands.  Due to the variable number of
 * arguments, they cannot be macros.  Another sigh....
 *
 * 1/26/81 (Berkeley) @(#)mvscanw.c	1.1
 */

#ifndef SEG
mvscanw(y, x, fmt, a1, a2, a3, a4, a5, args)
#else
mvscanw(y, x, fmt, a1, a2, args)
#endif
reg int		y, x;
char		*fmt;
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
	return move(y, x) == OK ? _sscans(stdscr, fmt, &regs, &args) : ERR;
}

#ifndef SEG
mvwscanw(win, y, x, fmt, a1, a2, a3, a4, a5, args)
#else
mvwscanw(win, y, x, fmt, a1, a2, args)
#endif
reg WINDOW	*win;
reg int		y, x;
char		*fmt;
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
	return wmove(win, y, x) == OK ? _sscans(win, fmt, &regs, &args) : ERR;
}
