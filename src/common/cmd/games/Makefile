# games: /usr/games of ZEUS 3.21: craps, quiz, fortune, wump, backgammon, hangman, arithmetic, vhm (byte-identical),
# the data of quiz and fortune. adventure: adv/. arithmetic: ccv0y, a compiler of its own (old/OLDCC.md)
# quiz (05/82), fortune (02/82): libc-v24, the start-up that calls _exit; craps, backgammon, hangman (07/82): libc-v1; wump, arithmetic
# (08/81): libc-v25, which holds the start-up as a member. vhm (07/82; vhm.c vhm.init.c vhm.strings.c vhm.h, written from the binary):
# ccv0, libcurses-v1, libtermlib-v1, libc-v1.
#
#   make                       build the games
#   make install PREFIX=dir    install them in dir/usr/games (WEGA: dir/z/games)
#   make clean

# the headers of src, never those of the system that builds (increment 210)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
# the stdio.h of the time
OLDV7 = -I../../../../old/head/oldv7

SHELL = /bin/sh

CC = ccvw
CCV0 = ccv0
CCV0P = ccv0p
CCV0Y = ccv0y
CAS = casvw
LD = ldvw
STRIP = strip
CFLAGS = -O
# the symbol order of the PLZ assembler (the old cas)
PLZ = -:a-H
SHIP =
PREFIX = /
# where they go: ZEUS /usr/games, WEGA /z/games, a package of its own (owner 2026-12-25; src/wega/pkg)
GDIR = $(PREFIX)/`if [ $(VARIANT) = wega ]; then echo z; else echo usr; fi`/games
LIBC_V1 = ../../../../old/lib/libc-v1.a
# the curses of vhm
OLDCURSES = -I../../../../old/lib/oldcurses
LIBCURSES = ../../../../old/lib/libcurses-v1.a
TERMLIB = ../../../../old/lib/libtermlib-v1.a
LIBC_V24 = ../../../../old/lib/libc-v24.a
LIBC_V25 = ../../../../old/lib/libc-v25.a
CRT = ../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file of the system (/lib/crt0.o); CRTLIB: that of wump and arithmetic (empty: in the library)
CRT0MODE =
CRTLIB =
GAMES = arithmetic backgammon craps fortune hangman quiz vhm wump

all: $(GAMES)

craps: crt0-craps.o craps.o $(LIBC_V1)
	$(LD) -e start -o $@ crt0-craps.o craps.o $(LIBC_V1)

backgammon: crt0-backgammon.o backgammon.o $(LIBC_V1)
	$(LD) -e start -o $@ crt0-backgammon.o backgammon.o $(LIBC_V1)

hangman: crt0-hangman.o hangman.o $(LIBC_V1)
	$(LD) -e start -o $@ crt0-hangman.o hangman.o $(LIBC_V1)

fortune: crt0-fortune.o fortune.o $(LIBC_V24)
	$(LD) -e start -o $@ crt0-fortune.o fortune.o $(LIBC_V24)

quiz: crt0-quiz.o quiz.o $(LIBC_V24)
	$(LD) -i -e start -o $@ crt0-quiz.o quiz.o $(LIBC_V24)

VHM = vhm.o vhm.init.o vhm.strings.o

vhm: crt0-vhm.o $(VHM) $(LIBCURSES) $(TERMLIB) $(LIBC_V1)
	$(LD) -e start -o $@ crt0-vhm.o $(VHM) $(LIBCURSES) $(TERMLIB) $(LIBC_V1)

wump: wump.o crt0-craps.o codesz $(LIBC_V25)
	$(LD) -e start -o $@ $(CRTLIB) wump.o $(LIBC_V25)
	@if [ -z "$(SHIP)" ]; then $(RUN) ./codesz $@ 739 ; fi

arithmetic: arithmetic.o crt0-craps.o codesz $(LIBC_V25)
	$(LD) -e start -o $@ $(CRTLIB) arithmetic.o $(LIBC_V25)
	@if [ -z "$(SHIP)" ]; then $(RUN) ./codesz $@ 739 ; fi

craps.o: craps.c
	$(CCV0P) $(PLZ) $(CFLAGS) $(OLDV7) -c $(INC) craps.c

quiz.o: quiz.c vdef
	$(CCV0P) $(PLZ) $(CFLAGS) $(VDEF) $(OLDV7) -c $(INC) quiz.c

fortune.o: fortune.c vdef
	$(CCV0P) $(PLZ) $(CFLAGS) $(VDEF) $(OLDV7) -c $(INC) fortune.c

arithmetic.o: arithmetic.c
	$(CCV0Y) $(PLZ) $(CFLAGS) $(OLDV7) -c $(INC) arithmetic.c

backgammon.o: backgammon.c
	$(CCV0) $(PLZ) $(CFLAGS) $(OLDV7) -c $(INC) backgammon.c

# ccv0p gives the double result of frand away: the instruction that hands it on in rq4 is put behind the division
hangman.o: hangman.c
	if [ -n "$(SHIP)" ]; then $(CCV0P) $(CFLAGS) -c $(INC) hangman.c ; else \
	$(CCV0P) $(PLZ) $(CFLAGS) $(OLDV7) -S $(INC) hangman.c ; \
	sed -e '/^	fdivd	f0,L/p' -e 's/^	fdivd	f0,L.*/	.word	%8F00,%8403/' hangman.s > hangman.t ; mv hangman.t hangman.s ; \
	$(CCV0P) $(PLZ) -c $(INC) hangman.s ; rm -f hangman.s ; fi

# the assembler of 1981 wrote two EPU operations of its only double expression in another way
wump.o: wump.c
	if [ -n "$(SHIP)" ]; then $(CCV0P) $(CFLAGS) -c $(INC) wump.c ; else \
	$(CCV0P) $(PLZ) $(CFLAGS) $(OLDV7) -S $(INC) wump.c ; \
	sed -e 's/fmul	f0,f1/.word	%8E04,%41B4/' -e 's/fldtl	rr2,f0/.word	%8F00,%8221/' wump.s > wump.t ; mv wump.t wump.s ; \
	$(CCV0P) $(PLZ) -c $(INC) wump.s ; rm -f wump.s ; fi

vhm.o: vhm.c vhm.h
	$(CCV0) $(PLZ) $(CFLAGS) $(OLDV7) $(OLDCURSES) -c $(INC) vhm.c

vhm.init.o: vhm.init.c vhm.h
	$(CCV0) $(PLZ) $(CFLAGS) $(OLDV7) $(OLDCURSES) -c $(INC) vhm.init.c

vhm.strings.o: vhm.strings.c
	$(CCV0) $(PLZ) $(CFLAGS) $(OLDV7) -c $(INC) vhm.strings.c

codesz: codesz.c
	$(CC) -O -o $@ $(INC) codesz.c

crt0-craps.s crt0-backgammon.s crt0-hangman.s crt0-fortune.s crt0-quiz.s crt0-vhm.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh `expr $@ : 'crt0-\(.*\).s'` > $@

crt0-craps.o: crt0-craps.s
crt0-backgammon.o: crt0-backgammon.s
crt0-hangman.o: crt0-hangman.s
crt0-fortune.o: crt0-fortune.s
crt0-quiz.o: crt0-quiz.s
crt0-vhm.o: crt0-vhm.s

crt0-craps.o crt0-backgammon.o crt0-hangman.o crt0-fortune.o crt0-quiz.o crt0-vhm.o:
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
		crt0-backgammon.o crt0-backgammon.s crt0-craps.o crt0-craps.s crt0-fortune.o crt0-fortune.s crt0-hangman.o crt0-hangman.s \
		crt0-quiz.o crt0-quiz.s crt0-vhm.o crt0-vhm.s wump.s wump.t hangman.s hangman.t

# vdef is made new when the system changes: the paths differ (/usr/games, WEGA: /z/games)
vdef: FORCE
	sh ../../../vdef.sh '$(VDEF)'

FORCE:

.PHONY: all install clean FORCE
