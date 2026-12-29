# include	"curses.ext"

#ifndef SEG
mvprintw(y, x, fmt, a1, a2, a3, args)
#else
mvprintw(y, x, fmt, a1, a2, args)
#endif
reg int		y, x;
char	*fmt; {

#ifndef SEG
	int	regs[3];

	regs[0] = a1;
	regs[1] = a2;
	regs[2] = a3;
	return move(y, x) == OK ? _sprintw(stdscr, fmt, regs, &args, 2) : ERR;
#else
	struct { int r0, r1; } regs;

	regs.r0 = a1;
	regs.r1 = a2;
	return move(y, x) == OK ? _sprintw(stdscr, fmt, &regs, &args, 3) : ERR;
#endif
}

#ifndef SEG
mvwprintw(win, y, x, fmt, a1, a2, args)
#else
mvwprintw(win, y, x, fmt, args)
#endif
reg WINDOW	*win;
reg int		y, x;
char	*fmt; {

#ifndef SEG
	int	regs[2];

	regs[0] = a1;
	regs[1] = a2;
	return wmove(win, y, x) == OK ? _sprintw(win, fmt, regs, &args, 3) : ERR;
#else
	struct { int r0; } regs;

	regs.r0 = args;
	return wmove(win, y, x) == OK ? _sprintw(win, fmt, &regs, &args, 5) : ERR;
#endif
}
