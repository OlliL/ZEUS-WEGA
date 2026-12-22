# libcurses: /usr/lib/libcurses.a and /usr/lib/slibcurses.a (the screen library, nonsegmented and segmented). System III
# has none, the 2.11BSD one is the later 4.3BSD curses: from 4.2BSD (usr/src/usr.lib/libcurses, as in the unix-history-repo
# of the TUHS trees; WEGA's curses.h is the 4.2BSD one without unctrl), initscr.c and scroll.c from 4.1cBSD. Both libraries
# are made from the same sources (1988, no Library.SC) by the shipped compiler (cc, scc) without -O; curses.h from
# src/head. WEGA's forms: compare/libcurses/SYSIII.md. Headers: arhdr.s, sarhdr.s, mkar.sh.
#
#   make        libcurses.a slibcurses.a
#   make install PREFIX=dir   dir/usr/lib/libcurses.a, dir/usr/lib/slibcurses.a
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccvw
SCC = sccvw
CAS = casvw
PREFIX = /
CFLAGS = $(OLDH) $(SHIP)
# make shipped (../Makefile): BUILDDIR=shipped-, SHIP=-DSHIPPED, MKAR: ../../../shipar.sh (ar), OLDH empty (/usr/include)
BUILDDIR =
SHIP =
MKAR = sh ../../mkar.sh
OLDH = -I../../../../head
OBJS = box.o clear.o clrtobot.o delch.o deleteln.o endwin.o initscr.o cr_tty.o delwin.o insch.o insertln.o longname.o \
	mvprintw.o mvscanw.o mvwin.o newwin.o overlay.o overwrite.o printw.o addstr.o scanw.o getstr.o getch.o addch.o \
	clrtoeol.o move.o standout.o unctrl.o refresh.o cr_put.o erase.o scroll.o curses.o touchwin.o

all: build/nonseg/libcurses.a build/seg/slibcurses.a

build/nonseg/libcurses.a: FORCE
	test -d build/$(BUILDDIR)nonseg || mkdir build/$(BUILDDIR)nonseg ; cd build/$(BUILDDIR)nonseg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(CC) -f ../../Makefile libcurses.a

build/seg/slibcurses.a: FORCE
	test -d build/$(BUILDDIR)seg || mkdir build/$(BUILDDIR)seg ; cd build/$(BUILDDIR)seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(SCC) -f ../../Makefile slibcurses.a

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib
	cp build/$(BUILDDIR)nonseg/libcurses.a $(PREFIX)/usr/lib/libcurses.a
	cp build/$(BUILDDIR)seg/slibcurses.a $(PREFIX)/usr/lib/slibcurses.a

clean:
	cd build/nonseg ; rm -f libcurses.a  arhdr.o $(OBJS)
	cd build/seg    ; rm -f slibcurses.a arhdr.o $(OBJS)

##################
# bin targets
##################

libcurses.a: $(OBJS) ../../arhdr.s ../../mkar.sh
	$(CAS) -u -o arhdr.o ../../arhdr.s
	$(MKAR) libcurses.a arhdr.o $(OBJS)

slibcurses.a: $(OBJS) ../../sarhdr.s ../../mkar.sh
	$(CAS) -u -o arhdr.o ../../sarhdr.s
	$(MKAR) slibcurses.a arhdr.o $(OBJS)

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
	$(CC) $(CFLAGS) -c $(INC) ../../newwin.c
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
