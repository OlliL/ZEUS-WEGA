# libl: /lib/libl.a and /lib/slibl.a (the lex library, nonsegmented and segmented) and /usr/lib/lex/ncform, from the
# System III sources (tmp/sys3/usr/src/lib/libl). Both libraries are made from the same sources (their Library.SC are equal,
# 02/11/83).
#
#   make        libl.a slibl.a
#   make install PREFIX=dir   dir/lib/libl.a, dir/lib/slibl.a, dir/usr/lib/lex/ncform
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = cc
SCC = scc
PREFIX = /
CFLAGS = -O $(SHIP)
SHIP = -DSHIPPED
AR = ar
ALLOBJS = main.o reject.o yyless.o yywrap.o
LOBJS = allprint.o $(ALLOBJS)
SOBJS = allprint.s.o $(ALLOBJS)

all: build/nonseg/libl.a build/seg/slibl.a

build/nonseg/libl.a: FORCE
	test -d build/nonseg || mkdir build/nonseg ; cd build/nonseg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(CC) -f ../../Makefile libl.a

build/seg/slibl.a: FORCE
	test -d build/seg || mkdir build/seg ; cd build/seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(SCC) -f ../../Makefile slibl.a

install: all
	sh ../../../mkdirs.sh $(PREFIX)/lib $(PREFIX)/usr/lib/lex
	cp build/nonseg/libl.a $(PREFIX)/lib/libl.a
	cp build/seg/slibl.a $(PREFIX)/lib/slibl.a
	cp ncform $(PREFIX)/usr/lib/lex/ncform

clean:
	cd build/nonseg ; rm -f libl.a  $(LOBJS) Library.SC
	cd build/seg    ; rm -f slibl.a $(SOBJS) Library.SC

##################
# bin targets
##################

libl.a: $(LOBJS) ../../Library.SC
	cp ../../Library.SC ./Library.SC
	rm -f libl.a
	$(AR) r libl.a $(LOBJS) Library.SC

slibl.a: $(SOBJS) ../../Library.SC
	cp ../../Library.SC ./Library.SC
	rm -f slibl.a
	$(AR) r slibl.a $(SOBJS) Library.SC

###################
# obj targets
###################

allprint.o: ../../allprint.c
	$(CC) $(CFLAGS) -c $(INC) ../../allprint.c
allprint.s.o: ../../allprint.c
	$(CC) $(CFLAGS) -c $(INC) ../../allprint.c
	mv allprint.o allprint.s.o
main.o: ../../main.c
	$(CC) $(CFLAGS) -c $(INC) ../../main.c
reject.o: ../../reject.c
	$(CC) $(CFLAGS) -c $(INC) ../../reject.c
yyless.o: ../../yyless.c
	$(CC) $(CFLAGS) -c $(INC) ../../yyless.c
yywrap.o: ../../yywrap.c
	$(CC) $(CFLAGS) -c $(INC) ../../yywrap.c

FORCE:

.PHONY: all install clean
