# libcurses: /usr/lib/libcurses.a and /usr/lib/slibcurses.a of ZEUS 3.21 (the screen library, nonsegmented and segmented; Library.SC
# 05/26/84). The curses of 4.1cBSD (usr/src/usr.lib/libcurses of the unix-history-archive) in the older state (zmenu); deleteln.c is that of V8. With -O, the segmented one with -DSEG; newwin.c is 1.3 of 10/01/84. WEGA 3.1 had the later one of 4.2BSD (tag v3.1-wega); no program links it. ZEUS's forms: compare/libcurses/SYSIII.md.
#
#
#   make        libcurses.a slibcurses.a
#   make install PREFIX=dir   dir/usr/lib/libcurses.a, dir/usr/lib/slibcurses.a
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = cc
SCC = scc
# newwin.c (CCN: the one of the two in the build directory)
PREFIX = /
CFLAGS = -O $(SHIP)
SHIP = -DSHIPPED
AR = ar
OBJS = box.o clear.o clrtobot.o delch.o deleteln.o endwin.o initscr.o cr_tty.o delwin.o insch.o insertln.o longname.o \
	mvprintw.o mvscanw.o mvwin.o newwin.o overlay.o overwrite.o printw.o addstr.o scanw.o getstr.o getch.o addch.o \
	clrtoeol.o move.o standout.o unctrl.o refresh.o cr_put.o erase.o scroll.o curses.o touchwin.o

all: build/nonseg/libcurses.a build/seg/slibcurses.a

build/nonseg/libcurses.a: FORCE
	test -d build/nonseg || mkdir build/nonseg ; cd build/nonseg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(CC) CCN=$(CC) -f ../../Makefile libcurses.a

build/seg/slibcurses.a: FORCE
	test -d build/seg || mkdir build/seg ; cd build/seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(SCC) CCN=$(SCC) CFLAGS="$(CFLAGS) -DSEG" -f ../../Makefile slibcurses.a

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib
	cp build/nonseg/libcurses.a $(PREFIX)/usr/lib/libcurses.a
	cp build/seg/slibcurses.a $(PREFIX)/usr/lib/slibcurses.a

clean:
	cd build/nonseg ; rm -f libcurses.a  $(OBJS) Library.SC
	cd build/seg    ; rm -f slibcurses.a $(OBJS) Library.SC

##################
# bin targets
##################

libcurses.a: $(OBJS) ../../Library.SC
	cp ../../Library.SC ./Library.SC
	rm -f libcurses.a
	$(AR) r libcurses.a $(OBJS) Library.SC

slibcurses.a: $(OBJS) ../../Library.SC
	cp ../../Library.SC ./Library.SC
	rm -f slibcurses.a
	$(AR) r slibcurses.a $(OBJS) Library.SC

###################
# obj targets
###################

box.o: ../../box.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../box.c
clear.o: ../../clear.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../clear.c
clrtobot.o: ../../clrtobot.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../clrtobot.c
delch.o: ../../delch.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../delch.c
deleteln.o: ../../deleteln.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../deleteln.c
endwin.o: ../../endwin.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../endwin.c
initscr.o: ../../initscr.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../initscr.c
cr_tty.o: ../../cr_tty.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../cr_tty.c
delwin.o: ../../delwin.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../delwin.c
insch.o: ../../insch.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../insch.c
insertln.o: ../../insertln.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../insertln.c
longname.o: ../../longname.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../longname.c
mvprintw.o: ../../mvprintw.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../mvprintw.c
mvscanw.o: ../../mvscanw.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../mvscanw.c
mvwin.o: ../../mvwin.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../mvwin.c
newwin.o: ../../newwin.c ../../curses.ext
	$(CCN) $(CFLAGS) -c $(INC) ../../newwin.c
overlay.o: ../../overlay.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../overlay.c
overwrite.o: ../../overwrite.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../overwrite.c
printw.o: ../../printw.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../printw.c
addstr.o: ../../addstr.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../addstr.c
scanw.o: ../../scanw.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../scanw.c
getstr.o: ../../getstr.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../getstr.c
getch.o: ../../getch.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../getch.c
addch.o: ../../addch.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../addch.c
clrtoeol.o: ../../clrtoeol.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../clrtoeol.c
move.o: ../../move.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../move.c
standout.o: ../../standout.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../standout.c
unctrl.o: ../../unctrl.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../unctrl.c
refresh.o: ../../refresh.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../refresh.c
cr_put.o: ../../cr_put.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../cr_put.c
erase.o: ../../erase.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../erase.c
scroll.o: ../../scroll.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../scroll.c
curses.o: ../../curses.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../curses.c
touchwin.o: ../../touchwin.c ../../curses.ext
	$(CC) $(CFLAGS) -c $(INC) ../../touchwin.c

FORCE:

.PHONY: all install clean
