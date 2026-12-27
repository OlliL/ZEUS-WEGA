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
CAS = cas
LD = ld
STRIP = strip
CFLAGS = -O -DSHIPPED
SHIP = -DSHIPPED
PREFIX = /
# where they go: ZEUS /usr/games, WEGA /z/games, a package of its own (owner 2026-12-25; src/wega/pkg)
GDIR = $(PREFIX)/`if [ $(VARIANT) = wega ]; then echo z; else echo usr; fi`/games
LIBC = /lib/libc.a
# the curses of vhm
LIBCURSES = /usr/lib/libcurses.a
TERMLIB = /usr/lib/libtermlib.a
CRT = ../../lib/libc/nonseg/crt
# CRT0MODE=1: the start-up file of the system (/lib/crt0.o); CRTLIB: that of wump and arithmetic (empty: in the library)
CRT0MODE = 1
CRTLIB = crt0-craps.o
GAMES = arithmetic backgammon craps fortune hangman quiz vhm wump

all: $(GAMES)

craps: crt0-craps.o craps.o $(LIBC)
	$(LD) -e start -o $@ crt0-craps.o craps.o $(LIBC)

backgammon: crt0-backgam.o backgammon.o $(LIBC)
	$(LD) -e start -o $@ crt0-backgam.o backgammon.o $(LIBC)

hangman: crt0-hangman.o hangman.o $(LIBC)
	$(LD) -e start -o $@ crt0-hangman.o hangman.o $(LIBC)

fortune: crt0-fortune.o fortune.o $(LIBC)
	$(LD) -e start -o $@ crt0-fortune.o fortune.o $(LIBC)

quiz: crt0-quiz.o quiz.o $(LIBC)
	$(LD) -i -e start -o $@ crt0-quiz.o quiz.o $(LIBC)

VHM = vhm.o vhm.init.o vhm.strings.o

vhm: crt0-vhm.o $(VHM) $(LIBCURSES) $(TERMLIB) $(LIBC)
	$(LD) -e start -o $@ crt0-vhm.o $(VHM) $(LIBCURSES) $(TERMLIB) $(LIBC)

wump: wump.o crt0-craps.o codesz $(LIBC)
	$(LD) -e start -o $@ $(CRTLIB) wump.o $(LIBC)
	@if [ -z "$(SHIP)" ]; then $(RUN) ./codesz $@ 739 ; fi

arithmetic: arithmetic.o crt0-craps.o codesz $(LIBC)
	$(LD) -e start -o $@ $(CRTLIB) arithmetic.o $(LIBC)
	@if [ -z "$(SHIP)" ]; then $(RUN) ./codesz $@ 739 ; fi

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
	if [ -n "$(SHIP)" ]; then $(CC) $(CFLAGS) -c $(INC) hangman.c ; else \
	$(CC) $(CFLAGS) -S $(INC) hangman.c ; \
	sed -e '/^	fdivd	f0,L/p' -e 's/^	fdivd	f0,L.*/	.word	%8F00,%8403/' hangman.s > hangman.t ; mv hangman.t hangman.s ; \
	$(CC) -c $(INC) hangman.s ; rm -f hangman.s ; fi

# the assembler of 1981 wrote two EPU operations of its only double expression in another way
wump.o: wump.c
	if [ -n "$(SHIP)" ]; then $(CC) $(CFLAGS) -c $(INC) wump.c ; else \
	$(CC) $(CFLAGS) -S $(INC) wump.c ; \
	sed -e 's/fmul	f0,f1/.word	%8E04,%41B4/' -e 's/fldtl	rr2,f0/.word	%8F00,%8221/' wump.s > wump.t ; mv wump.t wump.s ; \
	$(CC) -c $(INC) wump.s ; rm -f wump.s ; fi

vhm.o: vhm.c vhm.h
	$(CC) $(CFLAGS) -c $(INC) vhm.c

vhm.init.o: vhm.init.c vhm.h
	$(CC) $(CFLAGS) -c $(INC) vhm.init.c

vhm.strings.o: vhm.strings.c
	$(CC) $(CFLAGS) -c $(INC) vhm.strings.c

codesz: codesz.c
	$(CC) -O -o $@ $(INC) codesz.c

crt0-craps.s crt0-backgam.s crt0-hangman.s crt0-fortune.s crt0-quiz.s crt0-vhm.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh `expr $@ : 'crt0-\(.*\).s'` > $@

crt0-craps.o: crt0-craps.s
crt0-backgam.o: crt0-backgam.s
crt0-hangman.o: crt0-hangman.s
crt0-fortune.o: crt0-fortune.s
crt0-quiz.o: crt0-quiz.s
crt0-vhm.o: crt0-vhm.s

crt0-craps.o crt0-backgam.o crt0-hangman.o crt0-fortune.o crt0-quiz.o crt0-vhm.o:
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ `echo $@ | sed -e 's/\.o$$/.s/'`; fi

/lib/libc.a /usr/lib/libcurses.a /usr/lib/libtermlib.a:

install: all
	sh ../../../mkdirs.sh $(GDIR)/quiz.k $(GDIR)/lib
	chmod 755 $(GDIR) $(GDIR)/quiz.k $(GDIR)/lib
	for g in $(GAMES) ; do rm -f $(GDIR)/$$g ; cp $$g $(GDIR)/$$g ; $(STRIP) $(GDIR)/$$g ; chmod 755 $(GDIR)/$$g ; done
	for n in `ls quiz.k` ; do cp quiz.k/$$n $(GDIR)/quiz.k/$$n ; done ; if [ $(VARIANT) = wega ]; then sed 's;/usr/games;/z/games;' quiz.k/index > $(GDIR)/quiz.k/index ; fi ; for n in `ls quiz.k` ; do chmod 644 $(GDIR)/quiz.k/$$n ; done
	cp lib/fortunes $(GDIR)/lib/fortunes ; chmod 664 $(GDIR)/lib/fortunes

clean:
	rm -f $(GAMES) vdef codesz arithmetic.o backgammon.o craps.o fortune.o hangman.o quiz.o vhm.init.o vhm.o vhm.strings.o wump.o \
		crt0-backgam.o crt0-backgam.s crt0-craps.o crt0-craps.s crt0-fortune.o crt0-fortune.s crt0-hangman.o crt0-hangman.s \
		crt0-quiz.o crt0-quiz.s crt0-vhm.o crt0-vhm.s wump.s wump.t hangman.s hangman.t

# vdef is made new when the system changes: the paths differ (/usr/games, WEGA: /z/games)
vdef: FORCE
	sh ../../../vdef.sh '$(VDEF)'

FORCE:

.PHONY: all install clean FORCE
