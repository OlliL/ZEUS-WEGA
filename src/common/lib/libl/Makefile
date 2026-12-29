# libl: /lib/libl.a and /lib/slibl.a (the lex library, nonsegmented and segmented) and /usr/lib/lex/ncform, from the
# System III sources (tmp/sys3/usr/src/lib/libl). Both libraries are made from the same sources (their Library.SC are equal,
# 02/11/83) by the compiler of that time, v1 (ccv1, sccv1 from OLDROOT); the archives are byte-identical (headers:
# arhdr.s, sarhdr.s, mkar.sh). allprint needs ../../../../old/head/oldcptr/stdio.h (putc with char *_ptr) and the
# popt of v1 with OLD_D52 (old/OLDCC.md).
#
#   make        libl.a slibl.a
#   make install PREFIX=dir   dir/lib/libl.a, dir/lib/slibl.a, dir/usr/lib/lex/ncform
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccv1
SCC = sccv1
CAS = casvw
PREFIX = /
CFLAGS = -O $(SHIP)
# make shipped (../Makefile): BUILDDIR=shipped-, SHIP=-DSHIPPED, MKAR: ../../../shipar.sh (ar), OLDH empty (/usr/include)
BUILDDIR =
SHIP =
MKAR = sh ../../mkar.sh
OLDH = -I../../../../../../old/head/oldcptr
ALLOBJS = main.o reject.o yyless.o yywrap.o
LOBJS = allprint.o $(ALLOBJS)
SOBJS = allprint.s.o $(ALLOBJS)

all: build/nonseg/libl.a build/seg/slibl.a

build/nonseg/libl.a: FORCE
	test -d build/$(BUILDDIR)nonseg || mkdir build/$(BUILDDIR)nonseg ; cd build/$(BUILDDIR)nonseg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(CC) -f ../../Makefile libl.a

build/seg/slibl.a: FORCE
	test -d build/$(BUILDDIR)seg || mkdir build/$(BUILDDIR)seg ; cd build/$(BUILDDIR)seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(SCC) -f ../../Makefile slibl.a

install: all
	sh ../../../mkdirs.sh $(PREFIX)/lib $(PREFIX)/usr/lib/lex
	cp build/$(BUILDDIR)nonseg/libl.a $(PREFIX)/lib/libl.a
	cp build/$(BUILDDIR)seg/slibl.a $(PREFIX)/lib/slibl.a
	cp ncform $(PREFIX)/usr/lib/lex/ncform

clean:
	cd build/nonseg ; rm -f libl.a  arhdr.o $(LOBJS) Library.SC
	cd build/seg    ; rm -f slibl.a arhdr.o $(SOBJS) Library.SC

##################
# bin targets
##################

libl.a: $(LOBJS) ../../arhdr.s ../../mkar.sh ../../Library.SC
	cp ../../Library.SC ./Library.SC
	$(CAS) -u -o arhdr.o ../../arhdr.s
	$(MKAR) libl.a arhdr.o $(LOBJS) Library.SC

slibl.a: $(SOBJS) ../../sarhdr.s ../../mkar.sh ../../Library.SC
	cp ../../Library.SC ./Library.SC
	$(CAS) -u -o arhdr.o ../../sarhdr.s
	$(MKAR) slibl.a arhdr.o $(SOBJS) Library.SC

###################
# obj targets
###################

allprint.o: ../../allprint.c ../../../../../../old/head/oldcptr/stdio.h
	$(CC) $(CFLAGS) $(OLDH) -c $(INC) ../../allprint.c
allprint.s.o: ../../allprint.c ../../../../../../old/head/oldcptr/stdio.h
	$(CC) $(CFLAGS) $(OLDH) -c $(INC) ../../allprint.c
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
