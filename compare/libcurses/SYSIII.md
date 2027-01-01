# libcurses against its source

System III has no curses. The libcurses of ZEUS 3.21 (`/usr/lib/libcurses.a`, `slibcurses.a`; Library.SC 05/26/84, `newwin.c` 1.3 of
10/01/84) is the one of 4.1cBSD (`usr/src/usr.lib/libcurses` of the unix-history-archive; `curses.h` 1.7 differs by one line) in an
older state, the one of zmenu (`old/lib/oldcurses`). 22 of the 34 members are the 4.1cBSD sources as they are, `deleteln.c` is that of V8. The
libcurses of WEGA 3.1 (02/88, from 4.2BSD) is in the tag `v3.1-wega`; no program links it. Measured 2026-12-23.

- `addch.c`, `cr_put.c`, `cr_tty.c`, `refresh.c`, `scroll.c`, `overwrite.c`: the state of `old/lib/oldcurses` (its Makefile names the places);
  `cr_put.c` tests `outline`, `outcol` in one `if` with `||`.
- `overlay.c`: as `overwrite.c`, with the test for `isspace`.
- `newwin.c`: as oldcurses, with `win->_flags = 0;` in `makenew` (1.3). By vz.
- `getch.c`: the test for the full window compares `_curx` with `_maxx`, `_cury` with `_maxy` (4.1cBSD: less one).
- `delch.c`: `temp2 = &win->_y[win->_cury][win->_curx + 1]; temp1 = temp2 - 1;`; `=` for `==` at `_lastch` (issue #601).
- `printw.c`, `mvprintw.c`: the arguments come in registers: a copy of them, `&args` and the number of words used go to
  `_sprintw(win, fmt, regs, args, n)` and from there to `_doprnt`, as in the `printf` of the libc.
- `scanw.c`, `mvscanw.c`: the arguments in registers and on the stack are handed on as by scanf (issues #602, #603).
