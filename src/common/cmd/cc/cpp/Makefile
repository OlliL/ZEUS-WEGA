# cpp: the C preprocessor (/lib/cpp), reconstructed after the cpp of System III (cmd/cc/vax/cpp); as ZEUS 3.21 UPDATE has it
# (increments 210, 286): the code of WEGA's with larger tables (cpp.c 1.7, cpy.y 1.3, yylex.c 1.3, 02/11/85).
# /lib/cpp has separate I and D (-i) and is
# installed with its symbols (-X, not stripped); the names of the objects (cpp.s8k.o) stand in them.
#
#   make             cpp
#   make install PREFIX=dir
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
PREFIX = /
STRIP = strip
# CRT0MODE=1: the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE = 1
LIBC = /lib/libc.a
COBJS = cpp.s8k.o cpy.s8k.o

all: cpp

cpp: crt0.o $(COBJS) $(LIBC)
	$(LD) -i -X -e start crt0.o $(COBJS) $(LIBC) -o $@

cpp.s8k.o: cpp.c
	$(CC) $(CFLAGS) -c $(INC) cpp.c
	mv cpp.o cpp.s8k.o

cpy.s8k.o: cpy.c yylex.c
	$(CC) $(CFLAGS) -c $(INC) cpy.c
	mv cpy.o cpy.s8k.o

# yylval, yyval, yyv in yacc's order (ZEUS 3.21; WEGA 3.1 had yylval behind yyv)
cpy.c: cpy.y
	$(YACC) cpy.y
	mv y.tab.c cpy.c

# the crt0.o of the libc (ZEUS's /lib/crt0.o)
crt0.o:
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else cp $@; fi

install: cpp
	sh ../../../../mkdirs.sh $(PREFIX)/lib
	cp cpp $(PREFIX)/lib/cpp

clean:
	rm -f crt0.s cpy.c cpp cpp.s8k.o cpy.s8k.o crt0.o

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a /lib/slibc.a:
