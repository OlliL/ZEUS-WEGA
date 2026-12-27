# games: /usr/games of ZEUS 3.21: craps, quiz, fortune, wump, backgammon, hangman, arithmetic, vhm,
# the data of quiz and fortune. adventure: adv/.
# quiz (05/82), fortune (02/82), craps, backgammon, hangman (07/82), wump, arithmetic (08/81), vhm (07/82; vhm.c vhm.init.c vhm.strings.c
# vhm.h, written from the binary; with libcurses and libtermlib).
#
#   make                       build the games
#   make install PREFIX=dir    install them in dir/usr/games (WEGA: dir/z/games)
#   make clean

# the headers of src, never those of the system that builds (increment 210)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head

SHELL = /bin/sh

CC = cc
LD = ld
STRIP = strip
CFLAGS = -O -DSHIPPED
PREFIX = /
# where they go: ZEUS /usr/games, WEGA /z/games, a package of its own (owner 2026-12-25; src/wega/pkg)
GDIR = $(PREFIX)/`if [ $(VARIANT) = wega ]; then echo z; else echo usr; fi`/games
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
# the curses of vhm
LIBCURSES = /usr/lib/libcurses.a
TERMLIB = /usr/lib/libtermlib.a
GAMES = arithmetic backgammon craps fortune hangman quiz vhm wump

all: $(GAMES)

craps: craps.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) craps.o $(LIBC)

backgammon: backgammon.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) backgammon.o $(LIBC)

hangman: hangman.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) hangman.o $(LIBC)

fortune: fortune.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) fortune.o $(LIBC)

quiz: quiz.o $(LIBC)
	$(LD) -i -e start -o $@ $(CRT0) quiz.o $(LIBC)

VHM = vhm.o vhm.init.o vhm.strings.o

vhm: $(VHM) $(LIBCURSES) $(TERMLIB) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) $(VHM) $(LIBCURSES) $(TERMLIB) $(LIBC)

wump: wump.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) wump.o $(LIBC)

arithmetic: arithmetic.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) arithmetic.o $(LIBC)

craps.o: craps.c
	$(CC) $(CFLAGS) -c $(INC) craps.c

quiz.o: quiz.c vdef
	$(CC) $(CFLAGS) $(VDEF) -c $(INC) quiz.c

fortune.o: fortune.c vdef
	$(CC) $(CFLAGS) $(VDEF) -c $(INC) fortune.c

arithmetic.o: arithmetic.c
	$(CC) $(CFLAGS) -c $(INC) arithmetic.c

backgammon.o: backgammon.c
	$(CC) $(CFLAGS) -c $(INC) backgammon.c

hangman.o: hangman.c
	$(CC) $(CFLAGS) -c $(INC) hangman.c

wump.o: wump.c
	$(CC) $(CFLAGS) -c $(INC) wump.c

vhm.o: vhm.c vhm.h
	$(CC) $(CFLAGS) -c $(INC) vhm.c

vhm.init.o: vhm.init.c vhm.h
	$(CC) $(CFLAGS) -c $(INC) vhm.init.c

vhm.strings.o: vhm.strings.c
	$(CC) $(CFLAGS) -c $(INC) vhm.strings.c

/lib/libc.a /usr/lib/libcurses.a /usr/lib/libtermlib.a:

install: all
	sh ../../../mkdirs.sh $(GDIR)/quiz.k $(GDIR)/lib
	chmod 755 $(GDIR) $(GDIR)/quiz.k $(GDIR)/lib
	for g in $(GAMES) ; do rm -f $(GDIR)/$$g ; cp $$g $(GDIR)/$$g ; $(STRIP) $(GDIR)/$$g ; chmod 755 $(GDIR)/$$g ; done
	for n in `ls quiz.k` ; do cp quiz.k/$$n $(GDIR)/quiz.k/$$n ; done ; if [ $(VARIANT) = wega ]; then sed 's;/usr/games;/z/games;' quiz.k/index > $(GDIR)/quiz.k/index ; fi ; for n in `ls quiz.k` ; do chmod 644 $(GDIR)/quiz.k/$$n ; done
	cp lib/fortunes $(GDIR)/lib/fortunes ; chmod 664 $(GDIR)/lib/fortunes

clean:
	rm -f $(GAMES) vdef arithmetic.o backgammon.o craps.o fortune.o hangman.o quiz.o vhm.init.o vhm.o vhm.strings.o wump.o

# vdef is made new when the system changes: the paths differ (/usr/games, WEGA: /z/games)
vdef: FORCE
	sh ../../../vdef.sh '$(VDEF)'

FORCE:

.PHONY: all install clean FORCE
