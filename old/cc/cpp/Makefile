# cpp: the C preprocessor of WEGA (/lib/cpp, SCCS cpp.c 1.5, cpy.y 1.2, yylex.c 1.1), reconstructed after the cpp of
# System III (cmd/cc/vax/cpp). /lib/cpp is a combined program (code and data together, no -i). Byte-identical as installed (stripped).
#
#   make             cpp
#   make install PREFIX=dir
#   make clean

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccv0p
CAS = cas
LD = ld
YACC = yacc
CFLAGS = -O -I../../head/oldv7
# the symbols in the order of the PLZ assembler (the old cas -H, old/OLDCC.md D17): the commons of cpp.c stand as in
# System III; make shipped: empty
PLZ = -:a-H
PREFIX = /
STRIP = strip
CRT = ../../../old/lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =
LIBC = ../../lib/libc-v2.a
COBJS = cpp.o cpy.o

all: cpp

cpp: crt0.o $(COBJS) $(LIBC)
	$(LD) -e start crt0.o $(COBJS) $(LIBC) -o $@

cpp.o: cpp.c
	$(CC) $(PLZ) $(CFLAGS) -c $(INC) cpp.c

cpy.o: cpy.c yylex.c
	$(CC) $(CFLAGS) -c $(INC) cpy.c

cpy.c: cpy.y
	$(YACC) cpy.y
	sed -e 's/^YYSTYPE yylval, yyval;/extern YYSTYPE yylval; YYSTYPE yyval;/' -e 's/^\(YYSTYPE yyv\[.*\)$$/\1\
YYSTYPE yylval;/' y.tab.c > cpy.c
	rm -f y.tab.c

crt0.s: $(CRT)/mkcrt0.sh $(CRT)/crt0.s.in $(CRT)/crt0.list
	sh $(CRT)/mkcrt0.sh cpp > $@

crt0.o: crt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0.s; fi

# vw, the first one: built by the tools of the system as the other old versions, as the old drivers need it for the old libraries; make vw (vwinstall)
# puts the final one over it, built by old compilers with old libraries (increment 265)
oldinstall: cpp.c cpy.c yylex.c crt0.o
	[ -d build ] || mkdir build
	cp cpp.c cpy.c yylex.c build
	cd build ; cc -O -I../../../head/oldv7 -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head cpp.c
	cd build ; cc -O -I../../../head/oldv7 -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head cpy.c
	cd build ; $(LD) -e start ../crt0.o cpp.o cpy.o $(LIBC) -o cpp
	sh ../../../src/mkdirs.sh $(PREFIX)/lib/vw
	cp build/cpp $(PREFIX)/lib/vw/cpp

# vw: the shipped cpp of WEGA 3.1, the old version vw (increment 205), dir/lib/vw; after make lib (its compiler and libc are old ones)
vwinstall: cpp
	sh ../../../src/mkdirs.sh $(PREFIX)/lib/vw
	cp cpp $(PREFIX)/lib/vw/cpp

# vx: the cpp of ZEUS 3.21 without its update (increment 282): the switch OLD_VX, built by ccvz with libc-v15 as there; dir/lib/vx, after make vw
VXINC = -I../$(SRCTOP)/zeus/head -I../$(SRCTOP)/common/head
buildvx/cpp: FORCE
	cp cpp.c cpy.y yylex.c buildvx
	cd buildvx ; $(YACC) cpy.y ; mv y.tab.c cpy.c
	cd buildvx ; ccvz -O -DOLD_VX -c $(VXINC) cpp.c
	cd buildvx ; ccvz -O -DOLD_VX -c $(VXINC) cpy.c
	cd buildvx ; ldvw -e start ../../../lib/libc/build/nonseg/crt0.o cpp.o cpy.o ../../../lib/libc-v15.a -o cpp

vxinstall: buildvx/cpp
	sh ../../../src/mkdirs.sh $(PREFIX)/lib/vx
	cp buildvx/cpp $(PREFIX)/lib/vx/cpp

FORCE:

install: cpp
	sh ../../../src/mkdirs.sh $(PREFIX)/lib
	cp cpp $(PREFIX)/lib/cpp
	$(STRIP) $(PREFIX)/lib/cpp

clean:
	rm -f crt0.s cpy.c cpp cpp.o cpy.o crt0.o
	rm -rf build
	for f in cpp.c cpy.y cpy.c yylex.c y.tab.c cpp.o cpy.o cpp ; do rm -f buildvx/$$f ; done

.PHONY: all install vxinstall clean

# the library of /lib is not made here (make shipped)
/lib/libc.a /lib/slibc.a:
