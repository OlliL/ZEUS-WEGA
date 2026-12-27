# awk: /usr/bin/awk, the awk of V7 (usr/src/cmd/awk; System III has a later one) with the WEGA sccsids 1.1 03/11/83
# (token.c 1.2); compare/awk/findings.json. awk.h is the y.tab.h of awk.g.y and token.c was made
# from it by tokenscript (V7 makefile): both kept as sources, not made again here. proctab.c is written by proc (proc.c
# and a copy of token.c by cc, run by $(RUN): "wrun" under the emulator, empty on WEGA itself; its status is ignored as in the
# makefile of System III: main ends without exit).
#
#   make                       build ./awk
#   make install PREFIX=dir    install dir/usr/bin/awk (751, stripped)
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh
SHIP = -DSHIPPED

CC = cc
LD = ld
LEX = lex
YACC = yacc
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
LIBM = /lib/libm.a
OBJS = awk.lx.o b.o main.o token.o tran.o lib.o run.o parse.o proctab.o awk.g.o

all: awk

awk: $(OBJS) $(LIBC)
	$(LD) -i -e start -o $@ $(CRT0) $(OBJS) $(LIBM) $(LIBC)

awk.g.c: awk.g.y
	$(YACC) -d awk.g.y
	rm -f y.tab.h
	mv y.tab.c awk.g.c

awk.lx.c: awk.lx.l
	$(LEX) awk.lx.l
	mv lex.yy.c awk.lx.c

proctab.c: proc.c token.c awk.h
	cp token.c proctok.c
	$(CC) $(SHIP) -o proc $(INC) proc.c proctok.c
	-$(RUN) ./proc > proctab.c
	rm -f proc proc.o proctok.c proctok.o

$(OBJS): awk.h awk.def

.c.o:
	$(CC) $(CFLAGS) -c $(INC) $<

/lib/libc.a /lib/libm.a:

install: awk
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin
	cp awk $(PREFIX)/usr/bin/awk ; $(STRIP) $(PREFIX)/usr/bin/awk ; chmod 751 $(PREFIX)/usr/bin/awk

clean:
	rm -f awk $(OBJS) awk.g.c awk.lx.c proctab.c proc proctok.c

.PHONY: all install clean
