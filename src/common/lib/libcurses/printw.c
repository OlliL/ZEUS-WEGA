# include	"curses.ext"

#ifndef SEG
printw(fmt, a1, a2, a3, a4, a5, args)
#else
printw(fmt, a1, a2, a3, a4, args)
#endif
char	*fmt; {

#ifndef SEG
	int	regs[5];

	regs[0] = a1;
	regs[1] = a2;
	regs[2] = a3;
	regs[3] = a4;
	regs[4] = a5;
	return _sprintw(stdscr, fmt, regs, &args, 0);
#else
	struct { int r0, r1, r2, r3; } regs;

	regs.r0 = a1;
	regs.r1 = a2;
	regs.r2 = a3;
	regs.r3 = a4;
	return _sprintw(stdscr, fmt, &regs, &args, 1);
#endif
}

#ifndef SEG
wprintw(win, fmt, a1, a2, a3, a4, args)
#else
wprintw(win, fmt, a1, a2, args)
#endif
WINDOW	*win;
char	*fmt; {

#ifndef SEG
	int	regs[5];

	regs[0] = a1;
	regs[1] = a2;
	regs[2] = a3;
	regs[3] = a4;
	return _sprintw(win, fmt, regs, &args, 1);
#else
	struct { int r0, r1; } regs;

	regs.r0 = a1;
	regs.r1 = a2;
	return _sprintw(win, fmt, &regs, &args, 3);
#endif
}

_sprintw(win, fmt, regs, args, n)
WINDOW	*win;
char	*fmt;
int	*regs, *args, n; {

	FILE	junk;
	char	buf[512];

	junk._flag = _IOWRT + _IOSTRG;
	junk._ptr = buf;
	junk._cnt = 32767;
	_doprnt(fmt, regs, args, n, &junk);
	putc('\0', &junk);
	return waddstr(win, buf);
}
