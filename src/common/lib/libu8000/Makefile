# libu8000: /usr/lib/libu8000.a and /usr/lib/slibu8000.a (disasm(3): the U8000 disassembler that adb and cas also carry,
# nonsegmented and segmented). No source is known: disasm.c is written from the member disasm.o. Both libraries are made
# from the same source by v1 (ccv1, sccv1 from OLDROOT) without -O; their Library.SC differ only in the time of the
# check-out (01/29/83 14:26:49 and 13:58:15): Library_n.SC, Library_s.SC. compare/libu8000/SYSIII.md.
# Headers: arhdr.s, sarhdr.s, mkar.sh.
#
#   make        libu8000.a slibu8000.a
#   make install PREFIX=dir   dir/usr/lib/libu8000.a, dir/usr/lib/slibu8000.a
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
CFLAGS = $(SHIP)
# make shipped (../Makefile): BUILDDIR=shipped-, SHIP=-DSHIPPED, MKAR: ../../../shipar.sh (ar)
BUILDDIR =
SHIP =
MKAR = sh ../../mkar.sh
OBJS = disasm.o

all: build/nonseg/libu8000.a build/seg/slibu8000.a

build/nonseg/libu8000.a: FORCE
	test -d build/$(BUILDDIR)nonseg || mkdir build/$(BUILDDIR)nonseg ; cd build/$(BUILDDIR)nonseg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(CC) -f ../../Makefile libu8000.a

build/seg/slibu8000.a: FORCE
	test -d build/$(BUILDDIR)seg || mkdir build/$(BUILDDIR)seg ; cd build/$(BUILDDIR)seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(SCC) -f ../../Makefile slibu8000.a

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib
	cp build/$(BUILDDIR)nonseg/libu8000.a $(PREFIX)/usr/lib/libu8000.a
	cp build/$(BUILDDIR)seg/slibu8000.a $(PREFIX)/usr/lib/slibu8000.a

clean:
	cd build/nonseg ; rm -f libu8000.a  arhdr.o $(OBJS) Library.SC
	cd build/seg    ; rm -f slibu8000.a arhdr.o $(OBJS) Library.SC

##################
# bin targets
##################

libu8000.a: $(OBJS) ../../arhdr.s ../../mkar.sh ../../Library_n.SC
	cp ../../Library_n.SC ./Library.SC
	$(CAS) -u -o arhdr.o ../../arhdr.s
	$(MKAR) libu8000.a arhdr.o $(OBJS) Library.SC

slibu8000.a: $(OBJS) ../../sarhdr.s ../../mkar.sh ../../Library_s.SC
	cp ../../Library_s.SC ./Library.SC
	$(CAS) -u -o arhdr.o ../../sarhdr.s
	$(MKAR) slibu8000.a arhdr.o $(OBJS) Library.SC

###################
# obj targets
###################

disasm.o: ../../disasm.c
	$(CC) $(CFLAGS) -c $(INC) ../../disasm.c

FORCE:

.PHONY: all install clean
