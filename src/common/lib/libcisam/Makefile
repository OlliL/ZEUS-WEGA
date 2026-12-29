# libcisam: /usr/lib/libcisam.a and /usr/lib/slibcisam.a (C-ISAM 1.03 of Informix, nonsegmented and segmented). No source is
# known: the 14 sources and isint.h are written from the original members (compare/libcisam/COMPILER.md, compare/libcisam/findings.json).
# Both libraries are made from the same sources (Library.SC 02/11/83) by v1c (ccv1c, sccv1c from OLDROOT: v1 with the code
# generator of libcisam, old/OLDCC.md) with -O; their Library.SC differ in the times of the check-out:
# Library_n.SC, Library_s.SC. Headers: arhdr.s, sarhdr.s, mkar.sh.
#
#   make        libcisam.a slibcisam.a
#   make install PREFIX=dir   dir/usr/lib/libcisam.a, dir/usr/lib/slibcisam.a
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccv1c
SCC = sccv1c
CAS = casvw
PREFIX = /
CFLAGS = -O -I../.. $(SHIP)
# make shipped (../Makefile): BUILDDIR=shipped-, SHIP=-DSHIPPED, MKAR: ../../../shipar.sh (ar)
BUILDDIR =
SHIP =
MKAR = sh ../../mkar.sh
OBJS = build.o open.o read.o audit.o btree.o node.o item.o key.o lock.o supp.o buf.o util.o isdef.o isperror.o

all: build/nonseg/libcisam.a build/seg/slibcisam.a

build/nonseg/libcisam.a: FORCE
	test -d build/$(BUILDDIR)nonseg || mkdir build/$(BUILDDIR)nonseg ; cd build/$(BUILDDIR)nonseg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(CC) -f ../../Makefile libcisam.a

build/seg/slibcisam.a: FORCE
	test -d build/$(BUILDDIR)seg || mkdir build/$(BUILDDIR)seg ; cd build/$(BUILDDIR)seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(SCC) -f ../../Makefile slibcisam.a

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib
	cp build/$(BUILDDIR)nonseg/libcisam.a $(PREFIX)/usr/lib/libcisam.a
	cp build/$(BUILDDIR)seg/slibcisam.a $(PREFIX)/usr/lib/slibcisam.a

clean:
	cd build/nonseg ; rm -f libcisam.a  arhdr.o $(OBJS) Library.SC
	cd build/seg    ; rm -f slibcisam.a arhdr.o $(OBJS) Library.SC

##################
# bin targets
##################

libcisam.a: $(OBJS) ../../arhdr.s ../../mkar.sh ../../Library_n.SC
	cp ../../Library_n.SC ./Library.SC
	$(CAS) -u -o arhdr.o ../../arhdr.s
	$(MKAR) libcisam.a arhdr.o $(OBJS) Library.SC

slibcisam.a: $(OBJS) ../../sarhdr.s ../../mkar.sh ../../Library_s.SC
	cp ../../Library_s.SC ./Library.SC
	$(CAS) -u -o arhdr.o ../../sarhdr.s
	$(MKAR) slibcisam.a arhdr.o $(OBJS) Library.SC

###################
# obj targets
###################

build.o: ../../build.c ../../isint.h
	$(CC) $(CFLAGS) -c $(INC) ../../build.c
open.o: ../../open.c ../../isint.h
	$(CC) $(CFLAGS) -c $(INC) ../../open.c
read.o: ../../read.c ../../isint.h
	$(CC) $(CFLAGS) -c $(INC) ../../read.c
audit.o: ../../audit.c ../../isint.h
	$(CC) $(CFLAGS) -c $(INC) ../../audit.c
btree.o: ../../btree.c ../../isint.h
	$(CC) $(CFLAGS) -c $(INC) ../../btree.c
node.o: ../../node.c ../../isint.h
	$(CC) $(CFLAGS) -c $(INC) ../../node.c
item.o: ../../item.c ../../isint.h
	$(CC) $(CFLAGS) -c $(INC) ../../item.c
key.o: ../../key.c ../../isint.h
	$(CC) $(CFLAGS) -c $(INC) ../../key.c
lock.o: ../../lock.c ../../isint.h
	$(CC) $(CFLAGS) -c $(INC) ../../lock.c
supp.o: ../../supp.c ../../isint.h
	$(CC) $(CFLAGS) -c $(INC) ../../supp.c
buf.o: ../../buf.c ../../isint.h
	$(CC) $(CFLAGS) -c $(INC) ../../buf.c
util.o: ../../util.c ../../isint.h
	$(CC) $(CFLAGS) -c $(INC) ../../util.c
isdef.o: ../../isdef.c ../../isint.h
	$(CC) $(CFLAGS) -c $(INC) ../../isdef.c
isperror.o: ../../isperror.c ../../isint.h
	$(CC) $(CFLAGS) -c $(INC) ../../isperror.c

FORCE:

.PHONY: all install clean
