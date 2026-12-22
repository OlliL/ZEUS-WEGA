# libp: /usr/lib/libp.a, the PLZ I/O package and the system calls callable from PLZ (increment 170, step 2.1): PLZ.IO.N.p
# (PLZ/SYS: OPEN CLOSE GETSEQ PUTSEQ SEEK TRUNC DELETE) and five PLZ/ASM modules, written from the members of the
# original. The tools are the PLZ tools of the root (plz: plzsys, plzcg, uimage; as); make shipped makes the same objects
# and joins them by ar. Header table: arhdr.s, mkar.sh. src/cmd/plz/README.md, host/PLZ.md.
#
#   make        build/nonseg/libp.a
#   make install PREFIX=dir   dir/usr/lib/libp.a
#   make clean

# the make rules (.c.o) and $(CC): the shipped cc of WEGA 3.1 (vw, increment 205)
# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = ccvw
SHELL = /bin/sh

PLZ = plz
PFLAGS =
AS = as
CAS = casvw
PREFIX = /
# make shipped (../Makefile): BUILDDIR=shipped-, MKAR: ../../../shipar.sh (ar)
BUILDDIR =
MKAR = sh ../../mkar.sh
OBJS = PLZ.IO.N.o bgetseq.o bputseq.o bstream.o LuTable.o Exit.o

all: build/nonseg/libp.a

build/nonseg/libp.a: FORCE
	test -d build || mkdir build ; test -d build/$(BUILDDIR)nonseg || mkdir build/$(BUILDDIR)nonseg ; cd build/$(BUILDDIR)nonseg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile libp.a

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib
	cp build/$(BUILDDIR)nonseg/libp.a $(PREFIX)/usr/lib/libp.a

clean:
	rm -rf build/nonseg build/shipped-nonseg

##################
# bin targets
##################

libp.a: $(OBJS) ../../arhdr.s ../../mkar.sh
	$(CAS) -u -o arhdr.o ../../arhdr.s
	$(MKAR) libp.a arhdr.o $(OBJS)

###################
# obj targets
###################

# plz writes its files beside the source (x.i.p, x.z, x.t): the source is copied into the build directory
PLZ.IO.N.o: ../../PLZ.IO.N.p
	cp ../../PLZ.IO.N.p .
	$(PLZ) $(PFLAGS) -c PLZ.IO.N.p

bgetseq.o: ../../bgetseq.s
	$(AS) -u -o bgetseq.o ../../bgetseq.s

bputseq.o: ../../bputseq.s
	$(AS) -u -o bputseq.o ../../bputseq.s

bstream.o: ../../bstream.s
	$(AS) -u -o bstream.o ../../bstream.s

LuTable.o: ../../LuTable.s
	$(AS) -u -o LuTable.o ../../LuTable.s

Exit.o: ../../Exit.s
	$(AS) -u -o Exit.o ../../Exit.s

FORCE:

.PHONY: all install clean
