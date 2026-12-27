# adventure of ZEUS 3.21 (/usr/games/adventure and /usr/games/lib): the game of 4.1cBSD as ZEUS changed it.
#   adventure (okplay.c)   the program in /usr/games: executes lib/adventure
#   advsaver (advsaver.c)  the start of every suspended game: executes lib/adventure with it
#   advent                 lib/adventure: a.out has read the text (glorkz) and written itself with its data; the messages stand behind
#   advheader              the first 40 bytes of such a file: the header of a suspended game. It was cut from another build of the program,
#                          with 2 more bytes of data (advhdr.c)
# Compiler: ccv0 (okplay.c), ccv0z without -O (the game), 08/81, with a libc of that time (libc-v25, which holds the start-up). All
# byte-identical with ZEUS 3.21: compare/adventure/COMPILER.md.
#
#   make                       build the four files
#   make install PREFIX=dir    install them in dir/usr/games (WEGA: dir/z/games)
#   make clean

# the headers of src, never those of the system that builds (increment 210)
VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
# the stdio.h of the time
OLDV7 = -I../../../../../old/head/oldv7

SHELL = /bin/sh

CC = ccvw
CCV0 = ccv0
CCV0Z = ccv0z
LD = ldvw
STRIP = strip
CFLAGS = -O
# the symbol order of the PLZ assembler (the old cas)
PLZ = -:a-H
SHIP =
OPT =
PREFIX = /
# where they go: ZEUS /usr/games, WEGA /z/games, a package of its own (owner 2026-12-25; src/wega/pkg)
GDIR = $(PREFIX)/`if [ $(VARIANT) = wega ]; then echo z; else echo usr; fi`/games
LIBC_V25 = ../../../../../old/lib/libc-v25.a
# make shipped: CRT0MODE=1, CRTLIB=crt0.o, the start-up file of the system (/lib/crt0.o); empty: in the library
CRT0MODE =
CRTLIB =
# advbss.o: the order of the commons, first
ADV = advbss.o done.o init.o io.o main.o save.o subr.o vocab.o wizard.o savegame.o

# the environment of the run that writes advent (options of the emulator): environ, a stack address, is saved with the data. Only the
# length is known (48 bytes more than the emulator gives); the names are a guess
ENVIRON = -e SHELL=/bin/csh -e MAIL=/usr/spool/mail/daemon

all: adventure advsaver advent advheader

adventure: okplay.o crt0.o codesz $(LIBC_V25)
	$(LD) -e start -o $@ $(CRTLIB) okplay.o $(LIBC_V25)
	$(STRIP) $@
	@if [ -z "$(SHIP)" ]; then $(RUN) ./codesz $@ 739 ; fi

advsaver: advsaver.o crt0.o codesz $(LIBC_V25)
	$(LD) -e start -o $@ $(CRTLIB) advsaver.o $(LIBC_V25)
	$(STRIP) $@
	@if [ -z "$(SHIP)" ]; then $(RUN) ./codesz $@ 731 ; fi

a.out: $(ADV) crt0.o codesz $(LIBC_V25)
	$(LD) -i -e start -o $@ $(CRTLIB) $(ADV) $(LIBC_V25)
	$(STRIP) $@
	@if [ -z "$(SHIP)" ]; then $(RUN) ./codesz $@ 731 ; fi

# the program saves the state of its stdio too: it runs on a terminal (the emulator: machine/machine)
# and its files are 3, 4, 5: what a make -j has open for its own makes (3 and 4) is closed before
advent: a.out glorkz
	rm -rf advent tmp.foo.baz machine
	mkdir machine
	echo console > machine/machine
	exec 3<&- 4<&- 5<&- 6<&-; if [ -n "$(RUN)" ]; then E="$(ENVIRON)"; fi; echo y | Z8K_MACHINE=`pwd`/machine $(RUN) $$E ./a.out
	rm -rf tmp.foo.baz machine

advheader: advent advhdr.o
	mv advent advent.sav ; mv a.out a.sav
	$(LD) -i -e start -o a.out $(CRTLIB) $(ADV) advhdr.o $(LIBC_V25)
	$(STRIP) a.out
	@if [ -z "$(SHIP)" ]; then $(RUN) ./codesz a.out 731 ; fi
	mkdir machine ; echo console > machine/machine
	exec 3<&- 4<&- 5<&- 6<&-; echo y | Z8K_MACHINE=`pwd`/machine $(RUN) ./a.out
	dd if=advent of=$@ bs=40 count=1
	rm -rf advent tmp.foo.baz machine
	mv advent.sav advent ; mv a.sav a.out

okplay.o: okplay.c vdef
	$(CCV0) $(PLZ) $(CFLAGS) $(VDEF) $(OLDV7) -c $(INC) okplay.c

advsaver.o: advsaver.c vdef
	$(CCV0) $(PLZ) $(VDEF) $(SHIP) $(OLDV7) -c $(INC) advsaver.c

# without the optimizer save() works only below 32 KiB of code: make shipped has OPT=-O
$(ADV): hdr.h vdef

.c.o:
	$(CCV0Z) $(PLZ) $(OPT) $(VDEF) $(SHIP) $(OLDV7) -c $(INC) $*.c

advbss.o: advbss.c
	$(CCV0Z) $(OPT) $(SHIP) $(OLDV7) -c $(INC) advbss.c

codesz: ../codesz.c
	$(CC) -O -o $@ $(INC) ../codesz.c

crt0.o:
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else touch $@; fi

/lib/libc.a:

install: all
	sh ../../../../mkdirs.sh $(GDIR)/lib
	chmod 755 $(GDIR) $(GDIR)/lib
	rm -f $(GDIR)/adventure $(GDIR)/lib/adventure
	cp adventure $(GDIR)/adventure ; chmod 4751 $(GDIR)/adventure
	cp advent $(GDIR)/lib/adventure ; chmod 700 $(GDIR)/lib/adventure
	cp advheader $(GDIR)/lib/advheader ; chmod 644 $(GDIR)/lib/advheader
	cp advsaver $(GDIR)/lib/advsaver ; chmod 644 $(GDIR)/lib/advsaver

clean:
	rm -rf adventure advsaver advent advheader advent.sav a.sav a.out tmp.foo.baz machine codesz advbss.o advhdr.o advsaver.o crt0.o \
		done.o init.o io.o main.o okplay.o savegame.o save.o subr.o vocab.o wizard.o

# vdef is made new when the system changes: the paths differ (/usr/games, WEGA: /z/games)
vdef: FORCE
	sh ../../../../vdef.sh '$(VDEF)'

FORCE:

.PHONY: all install clean FORCE
