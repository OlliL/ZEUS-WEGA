# neqn: the program /usr/bin/neqn, the eqn for nroff: System III text/neqn.d (e.y and 20 files, 1.1 of 07/23/82) with the
# WEGA sccsids; yacc -d e.y (y.tab.h is e.def) (07/82); text and data separate (ld -i).
# See compare/neqn/findings.json.
#
#   make                       build ./neqn
#   make install PREFIX=dir    install dir/usr/bin/neqn (751, stripped)
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = cc
CAS = cas
LD = ld
YACC = yacc
CFLAGS = -O -DSHIPPED
# neqn, not eqn (integral.c)
DEFS = -DNEQN
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT = ../../../lib/libc/nonseg/crt
# CRT0MODE=1: the start-up file is the one of the system (/lib/crt0.o), copied by the cp of the guest
# ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE = 1
OBJS = e.o diacrit.o eqnbox.o font.o fromto.o funny.o glob.o integral.o io.o lex.o lookup.o mark.o matrix.o move.o \
	over.o paren.o pile.o shift.o size.o sqrt.o text.o

all: neqn

neqn: crt0.o $(OBJS)
	$(LD) -i -e start -o $@ crt0.o $(OBJS) $(LIBC)

crt0.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh neqn > $@

crt0.o: crt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0.s; fi

# one rule makes both files (a rule with two targets runs twice under make -j)
e.c: e.y
	$(YACC) -d e.y ; mv y.tab.c e.c ; mv y.tab.h e.def

e.def: e.c

$(OBJS): e.h e.def

.c.o:
	$(CC) $(CFLAGS) $(DEFS) -c $(INC) $<

install: neqn
	sh ../../../../mkdirs.sh $(PREFIX)/usr/bin
	cp neqn $(PREFIX)/usr/bin/neqn ; $(STRIP) $(PREFIX)/usr/bin/neqn ; chmod 751 $(PREFIX)/usr/bin/neqn

clean:
	rm -f neqn crt0.o diacrit.o e.o eqnbox.o font.o fromto.o funny.o glob.o integral.o io.o lex.o lookup.o mark.o matrix.o move.o over.o paren.o pile.o shift.o size.o sqrt.o text.o crt0.s e.c e.def y.tab.c y.tab.h

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a:
