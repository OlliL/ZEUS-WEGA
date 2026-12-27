# eqn: the program /usr/bin/eqn, the eqn for troff: System III text/eqn.d (e.y and 20 files, 1.1 of 07/23/82) with the
# WEGA sccsids; yacc -d e.y (y.tab.h is e.def) (07/82); text and data separate (ld -i).
# See compare/eqn/findings.json.
#
#   make                       build ./eqn
#   make install PREFIX=dir    install dir/usr/bin/eqn (751, stripped)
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
LD = ld
YACC = yacc
CFLAGS = -O -DSHIPPED
# eqn, not eqn (integral.c)
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
OBJS = e.o diacrit.o eqnbox.o font.o fromto.o funny.o glob.o integral.o io.o lex.o lookup.o mark.o matrix.o move.o \
	over.o paren.o pile.o shift.o size.o sqrt.o text.o

all: eqn

eqn: $(OBJS)
	$(LD) -i -e start -o $@ $(CRT0) $(OBJS) $(LIBC)

# one rule makes both files (a rule with two targets runs twice under make -j)
e.c: e.y
	$(YACC) -d e.y ; mv y.tab.c e.c ; mv y.tab.h e.def

e.def: e.c

$(OBJS): e.h e.def

.c.o:
	$(CC) $(CFLAGS) -c $(INC) $<

install: eqn
	sh ../../../../mkdirs.sh $(PREFIX)/usr/bin
	cp eqn $(PREFIX)/usr/bin/eqn ; $(STRIP) $(PREFIX)/usr/bin/eqn ; chmod 751 $(PREFIX)/usr/bin/eqn

clean:
	rm -f eqn diacrit.o e.o eqnbox.o font.o fromto.o funny.o glob.o integral.o io.o lex.o lookup.o mark.o matrix.o move.o over.o paren.o pile.o shift.o size.o sqrt.o text.o e.c e.def y.tab.c y.tab.h

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a:
