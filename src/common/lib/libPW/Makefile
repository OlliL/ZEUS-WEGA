# libPW: /usr/lib/libPW.a and /usr/lib/slibPW.a (the PWB library of SCCS, nonsegmented and segmented), from the System III
# sources (tmp/sys3/usr/src/lib/libPW; move.c after its pdp11/move.c). Both libraries are made from the same sources
# (Library.SC 05/26/84, ZEUS 3.21) by vl (ccvl, sccvl from OLDROOT); the segmented one with -DSEG. WEGA passes the first
# arguments in registers: cat, regcmp and regex copy them into an array (as printf does); xalloc grows a segment of
# its own with ssgbrk in slibPW (compare/libPW/SYSIII.md). Headers: arhdr.s, sarhdr.s, mkar.sh.
#
#   make        libPW.a slibPW.a
#   make install PREFIX=dir   dir/usr/lib/libPW.a, dir/usr/lib/slibPW.a
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccvl
SCC = sccvl
CAS = casvw
PREFIX = /
CFLAGS = -O $(SHIP)
# make shipped (../Makefile): BUILDDIR=shipped-, SHIP=-DSHIPPED, MKAR: ../../../shipar.sh (ar)
BUILDDIR =
SHIP =
MKAR = sh ../../mkar.sh
OBJS = anystr.o bal.o curdir.o fdfopen.o giveup.o imatch.o index.o lockit.o logname.o move.o patoi.o patol.o \
	regcmp.o regex.o rename.o repeat.o repl.o satoi.o setsig.o sname.o strend.o substr.o trnslat.o userdir.o \
	username.o verify.o any.o xcreat.o xlink.o xopen.o xpipe.o xunlink.o xwrite.o xmsg.o cat.o dname.o xalloc.o \
	fatal.o clean.o userexit.o zero.o zeropad.o

all: build/nonseg/libPW.a build/seg/slibPW.a

build/nonseg/libPW.a: FORCE
	test -d build/$(BUILDDIR)nonseg || mkdir build/$(BUILDDIR)nonseg ; cd build/$(BUILDDIR)nonseg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(CC) -f ../../Makefile libPW.a

build/seg/slibPW.a: FORCE
	test -d build/$(BUILDDIR)seg || mkdir build/$(BUILDDIR)seg ; cd build/$(BUILDDIR)seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(SCC) CFLAGS="$(CFLAGS) -DSEG" -f ../../Makefile slibPW.a

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib
	cp build/$(BUILDDIR)nonseg/libPW.a $(PREFIX)/usr/lib/libPW.a
	cp build/$(BUILDDIR)seg/slibPW.a $(PREFIX)/usr/lib/slibPW.a

clean:
	cd build/nonseg ; rm -f libPW.a  arhdr.o $(OBJS) Library.SC
	cd build/seg    ; rm -f slibPW.a arhdr.o $(OBJS) Library.SC

##################
# bin targets
##################

libPW.a: $(OBJS) ../../arhdr.s ../../mkar.sh ../../Library.SC
	cp ../../Library.SC ./Library.SC
	$(CAS) -u -o arhdr.o ../../arhdr.s
	$(MKAR) libPW.a arhdr.o $(OBJS) Library.SC

slibPW.a: $(OBJS) ../../sarhdr.s ../../mkar.sh ../../Library.SC
	cp ../../Library.SC ./Library.SC
	$(CAS) -u -o arhdr.o ../../sarhdr.s
	$(MKAR) slibPW.a arhdr.o $(OBJS) Library.SC

###################
# obj targets
###################

anystr.o: ../../anystr.c
	$(CC) $(CFLAGS) -c $(INC) ../../anystr.c
bal.o: ../../bal.c
	$(CC) $(CFLAGS) -c $(INC) ../../bal.c
curdir.o: ../../curdir.c
	$(CC) $(CFLAGS) -c $(INC) ../../curdir.c
fdfopen.o: ../../fdfopen.c
	$(CC) $(CFLAGS) -c $(INC) ../../fdfopen.c
giveup.o: ../../giveup.c
	$(CC) $(CFLAGS) -c $(INC) ../../giveup.c
imatch.o: ../../imatch.c
	$(CC) $(CFLAGS) -c $(INC) ../../imatch.c
index.o: ../../index.c
	$(CC) $(CFLAGS) -c $(INC) ../../index.c
lockit.o: ../../lockit.c
	$(CC) $(CFLAGS) -c $(INC) ../../lockit.c
logname.o: ../../logname.c
	$(CC) $(CFLAGS) -c $(INC) ../../logname.c
move.o: ../../move.c
	$(CC) $(CFLAGS) -c $(INC) ../../move.c
patoi.o: ../../patoi.c
	$(CC) $(CFLAGS) -c $(INC) ../../patoi.c
patol.o: ../../patol.c
	$(CC) $(CFLAGS) -c $(INC) ../../patol.c
regcmp.o: ../../regcmp.c
	$(CC) $(CFLAGS) -c $(INC) ../../regcmp.c
regex.o: ../../regex.c
	$(CC) $(CFLAGS) -c $(INC) ../../regex.c
rename.o: ../../rename.c
	$(CC) $(CFLAGS) -c $(INC) ../../rename.c
repeat.o: ../../repeat.c
	$(CC) $(CFLAGS) -c $(INC) ../../repeat.c
repl.o: ../../repl.c
	$(CC) $(CFLAGS) -c $(INC) ../../repl.c
satoi.o: ../../satoi.c
	$(CC) $(CFLAGS) -c $(INC) ../../satoi.c
setsig.o: ../../setsig.c
	$(CC) $(CFLAGS) -c $(INC) ../../setsig.c
sname.o: ../../sname.c
	$(CC) $(CFLAGS) -c $(INC) ../../sname.c
strend.o: ../../strend.c
	$(CC) $(CFLAGS) -c $(INC) ../../strend.c
substr.o: ../../substr.c
	$(CC) $(CFLAGS) -c $(INC) ../../substr.c
trnslat.o: ../../trnslat.c
	$(CC) $(CFLAGS) -c $(INC) ../../trnslat.c
userdir.o: ../../userdir.c
	$(CC) $(CFLAGS) -c $(INC) ../../userdir.c
username.o: ../../username.c
	$(CC) $(CFLAGS) -c $(INC) ../../username.c
verify.o: ../../verify.c
	$(CC) $(CFLAGS) -c $(INC) ../../verify.c
any.o: ../../any.c
	$(CC) $(CFLAGS) -c $(INC) ../../any.c
xcreat.o: ../../xcreat.c
	$(CC) $(CFLAGS) -c $(INC) ../../xcreat.c
xlink.o: ../../xlink.c
	$(CC) $(CFLAGS) -c $(INC) ../../xlink.c
xopen.o: ../../xopen.c
	$(CC) $(CFLAGS) -c $(INC) ../../xopen.c
xpipe.o: ../../xpipe.c
	$(CC) $(CFLAGS) -c $(INC) ../../xpipe.c
xunlink.o: ../../xunlink.c
	$(CC) $(CFLAGS) -c $(INC) ../../xunlink.c
xwrite.o: ../../xwrite.c
	$(CC) $(CFLAGS) -c $(INC) ../../xwrite.c
xmsg.o: ../../xmsg.c
	$(CC) $(CFLAGS) -c $(INC) ../../xmsg.c
cat.o: ../../cat.c
	$(CC) $(CFLAGS) -c $(INC) ../../cat.c
dname.o: ../../dname.c
	$(CC) $(CFLAGS) -c $(INC) ../../dname.c
xalloc.o: ../../xalloc.c
	$(CC) $(CFLAGS) -c $(INC) ../../xalloc.c
fatal.o: ../../fatal.c
	$(CC) $(CFLAGS) -c $(INC) ../../fatal.c
clean.o: ../../clean.c
	$(CC) $(CFLAGS) -c $(INC) ../../clean.c
userexit.o: ../../userexit.c
	$(CC) $(CFLAGS) -c $(INC) ../../userexit.c
zero.o: ../../zero.c
	$(CC) $(CFLAGS) -c $(INC) ../../zero.c
zeropad.o: ../../zeropad.c
	$(CC) $(CFLAGS) -c $(INC) ../../zeropad.c

FORCE:

.PHONY: all install clean
