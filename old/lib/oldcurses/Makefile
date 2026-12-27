# oldcurses: libcurses-v1.a in .., the screen library of zmenu (WEGA 3.1, no SCCS lines), by v0 (ccv0) with the stdio.h of
# ../../head/oldv7. The /usr/lib/libcurses.a of ZEUS 3.21 (../../../src/common/lib/libcurses) is of the same state.
#
# The sources are the curses of 4.1cBSD (usr/src/usr.lib/libcurses of the unix-history-archive: curses.h, curses.ext,
# cr_ex.h and the members) in an older state, between 4BSD and 4.1cBSD, as zmenu has it (written from the binary):
#   addch.c    no wrefresh before scroll at the bottom of a scrolling window
#   cr_put.c   plod: the character under the cursor only when outline, outcol are not in front of the window
#   cr_tty.c   the tables of 4.1cBSD (MS, UC), the code of 4BSD: no XTABS in gettmode, no sg/ug in zap, no getcap
#   newwin.c   that of 4BSD without win->_flags = 0 in makenew
#   printw.c   the arguments in registers passed on as the printf of the time does (oldlibc printf 0_5.c)
#   refresh.c  the clear of the screen sets ly, lx, curscr->_curx, curscr->_cury one by one; curscr loses _STANDOUT too
#   scroll.c   no win->_cury--; a window other than curscr is touched (touchwin)
#   cr_tty.c   tspace[256] (as 2.9BSD)
#   overwrite.c that of vnews and vls (07/82): the rectangle common to both windows, as overlay of 4.1cBSD (not in zmenu)
#   box.c, clrtobot.c, insertln.c, overlay.c, getch.c  those of ../../../src/common/lib/libcurses, unchanged: added for vhm (07/82;
#              not in zmenu, vnews, vls)
# The order of the archive is the order of the members in zmenu (overwrite.o: that of vnews; the five of vhm: that of vhm).
#
#   make        ../libcurses-v1.a
#   make clean
SHELL = /bin/sh

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CCV0 = ccv0
# the symbol order of the PLZ assembler (the old cas, -:a-H): the commons of curses.o in the bss, the global symbols
PLZ = -:a-H
AR = ar
CFLAGS = -O -I../../head/oldv7
OBJS = box.o clear.o clrtobot.o endwin.o initscr.o cr_tty.o delwin.o insertln.o longname.o newwin.o overlay.o overwrite.o printw.o addstr.o \
	getch.o addch.o clrtoeol.o move.o \
	standout.o refresh.o cr_put.o erase.o scroll.o curses.o touchwin.o

all: ../libcurses-v1.a

../libcurses-v1.a: $(OBJS)
	rm -f $@
	$(AR) r $@ $(OBJS)

$(OBJS): curses.h curses.ext

.c.o:
	$(CCV0) $(PLZ) $(CFLAGS) -c $(INC) $<

clean:
	rm -f ../libcurses-v1.a $(OBJS)

.PHONY: all clean
