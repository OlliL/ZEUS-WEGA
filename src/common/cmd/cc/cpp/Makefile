# cpp: the C preprocessor (/lib/cpp), reconstructed after the cpp of System III (cmd/cc/vax/cpp); as ZEUS 3.21 has it (increment
# 210): the code of WEGA's (SCCS 1.5, 1.2, 1.1) with ZEUS's SCCS strings (cpp.c, cpy.y, yylex.c 1.2 8/27/84), built by ccvz (the
# cparse of ZEUS; ccvw gives the same) with ZEUS's headers and linked with libc-v15 and the crt0.o of the libc (ZEUS's).
# /lib/cpp is a combined program (code and data together, no -i). Byte-identical as installed (stripped).
#
#   make             cpp
#   make install PREFIX=dir
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccvz
CAS = casvw
LD = ldvw
YACC = yacc
CFLAGS = -O
PREFIX = /
STRIP = strip
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =
# the crt0.o of the libc; empty in make shipped, which does not build the libc in its place
LIBCRT0 = ../../../lib/libc/build/nonseg/crt0.o
LIBC = ../../../../../old/lib/libc-v15.a
COBJS = cpp.o cpy.o

all: cpp

cpp: crt0.o $(COBJS) $(LIBC)
	$(LD) -e start crt0.o $(COBJS) $(LIBC) -o $@

cpp.o: cpp.c
	$(CC) $(CFLAGS) -c $(INC) cpp.c

cpy.o: cpy.c yylex.c
	$(CC) $(CFLAGS) -c $(INC) cpy.c

# yylval, yyval, yyv in yacc's order (ZEUS 3.21; WEGA 3.1 had yylval behind yyv)
cpy.c: cpy.y
	$(YACC) cpy.y
	mv y.tab.c cpy.c

# the crt0.o of the libc (ZEUS's /lib/crt0.o)
crt0.o: $(LIBCRT0)
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else cp $(LIBCRT0) $@; fi

install: cpp
	sh ../../../../mkdirs.sh $(PREFIX)/lib
	cp cpp $(PREFIX)/lib/cpp
	$(STRIP) $(PREFIX)/lib/cpp

clean:
	rm -f crt0.s cpy.c cpp cpp.o cpy.o crt0.o

.PHONY: all install clean

# the library of /lib is not made here (make shipped)
/lib/libc.a /lib/slibc.a:
