# libz8000: /usr/lib/libz8000.a and /usr/lib/slibz8000.a (disasm(3): the Z8000 disassembler that adb and cas also carry,
# nonsegmented and segmented) of ZEUS 3.21, Library.SC 05/20/84. No source is known: disasm.c is written from the member disasm.o.
# By vw (ccvw, sccvw) without -O. In WEGA 3.1 it was libu8000 (01/83, ../../../../old/lib/oldlibu8000 for adb);
# WEGA has hard links of that name beside it (-lu8000).
# compare/libz8000/SYSIII.md. Headers: arhdr.s, sarhdr.s, mkar.sh.
#
#   make        libz8000.a slibz8000.a
#   make install PREFIX=dir   dir/usr/lib/libz8000.a, dir/usr/lib/slibz8000.a
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccvw
SCC = sccvw
CAS = casvw
PREFIX = /
CFLAGS = $(SHIP)
# make shipped (../Makefile): BUILDDIR=shipped-, SHIP=-DSHIPPED, MKAR: ../../../shipar.sh (ar)
BUILDDIR =
SHIP =
MKAR = sh ../../mkar.sh
OBJS = disasm.o

all: build/nonseg/libz8000.a build/seg/slibz8000.a

build/nonseg/libz8000.a: FORCE
	test -d build/$(BUILDDIR)nonseg || mkdir build/$(BUILDDIR)nonseg ; cd build/$(BUILDDIR)nonseg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(CC) -f ../../Makefile libz8000.a

build/seg/slibz8000.a: FORCE
	test -d build/$(BUILDDIR)seg || mkdir build/$(BUILDDIR)seg ; cd build/$(BUILDDIR)seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(SCC) -f ../../Makefile slibz8000.a

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib
	cp build/$(BUILDDIR)nonseg/libz8000.a $(PREFIX)/usr/lib/libz8000.a
	cp build/$(BUILDDIR)seg/slibz8000.a $(PREFIX)/usr/lib/slibz8000.a
	if [ $(VARIANT) = wega ]; then cd $(PREFIX)/usr/lib ; rm -f libu8000.a slibu8000.a ; ln libz8000.a libu8000.a ; ln slibz8000.a slibu8000.a ; fi

clean:
	cd build/nonseg ; rm -f libz8000.a  arhdr.o $(OBJS) Library.SC
	cd build/seg    ; rm -f slibz8000.a arhdr.o $(OBJS) Library.SC

##################
# bin targets
##################

libz8000.a: $(OBJS) ../../arhdr.s ../../mkar.sh ../../Library.SC
	cp ../../Library.SC ./Library.SC
	$(CAS) -u -o arhdr.o ../../arhdr.s
	$(MKAR) libz8000.a arhdr.o $(OBJS) Library.SC

slibz8000.a: $(OBJS) ../../sarhdr.s ../../mkar.sh ../../Library.SC
	cp ../../Library.SC ./Library.SC
	$(CAS) -u -o arhdr.o ../../sarhdr.s
	$(MKAR) slibz8000.a arhdr.o $(OBJS) Library.SC

###################
# obj targets
###################

disasm.o: ../../disasm.c
	$(CC) $(CFLAGS) -c $(INC) ../../disasm.c

FORCE:

.PHONY: all install clean
