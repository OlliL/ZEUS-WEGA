# libacu: /usr/lib/libacu.a and /usr/lib/slibacu.a (Library.SC 05/26/84) of ZEUS 3.21, nonsegmented and segmented: the ACUs of dial
# (../libc/common/gen/dial.c, which has the variables), described by the files acutype and acucap of /usr/acu (aculib(3), acucap(5),
# acutype(5)). New with ZEUS 3.21; no source known: written from the binary. By vl (ccvl, sccvl). Headers: arhdr.s, sarhdr.s, mkar.sh.
#
#   make        libacu.a slibacu.a
#   make install PREFIX=dir   dir/usr/lib/libacu.a, dir/usr/lib/slibacu.a, dir/usr/acu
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
OBJS = getconfig.o get_acap.o bld_telno.o agetent.o agetchar.o agetflag.o agetnum.o agetstr.o

all: build/nonseg/libacu.a build/seg/slibacu.a

build/nonseg/libacu.a: FORCE
	test -d build/$(BUILDDIR)nonseg || mkdir build/$(BUILDDIR)nonseg ; cd build/$(BUILDDIR)nonseg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(CC) -f ../../Makefile libacu.a

build/seg/slibacu.a: FORCE
	test -d build/$(BUILDDIR)seg || mkdir build/$(BUILDDIR)seg ; cd build/$(BUILDDIR)seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(SCC) -f ../../Makefile slibacu.a

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib
	cp build/$(BUILDDIR)nonseg/libacu.a $(PREFIX)/usr/lib/libacu.a
	cp build/$(BUILDDIR)seg/slibacu.a $(PREFIX)/usr/lib/slibacu.a
	sh ../../../mkdirs.sh $(PREFIX)/usr/acu
	cp acucap $(PREFIX)/usr/acu/acucap
	cp acutype $(PREFIX)/usr/acu/acutype

clean:
	cd build/nonseg ; rm -f libacu.a  arhdr.o $(OBJS) Library.SC
	cd build/seg    ; rm -f slibacu.a arhdr.o $(OBJS) Library.SC

##################
# bin targets
##################

libacu.a: $(OBJS) ../../arhdr.s ../../mkar.sh ../../Library.SC
	cp ../../Library.SC ./Library.SC
	$(CAS) -u -o arhdr.o ../../arhdr.s
	$(MKAR) libacu.a arhdr.o $(OBJS) Library.SC

slibacu.a: $(OBJS) ../../sarhdr.s ../../mkar.sh ../../Library.SC
	cp ../../Library.SC ./Library.SC
	$(CAS) -u -o arhdr.o ../../sarhdr.s
	$(MKAR) slibacu.a arhdr.o $(OBJS) Library.SC

###################
# obj targets
###################

getconfig.o: ../../getconfig.c
	$(CC) $(CFLAGS) -c $(INC) ../../getconfig.c
get_acap.o: ../../get_acap.c
	$(CC) $(CFLAGS) -c $(INC) ../../get_acap.c
bld_telno.o: ../../bld_telno.c
	$(CC) $(CFLAGS) -c $(INC) ../../bld_telno.c
agetent.o: ../../agetent.c
	$(CC) $(CFLAGS) -c $(INC) ../../agetent.c
agetchar.o: ../../agetchar.c
	$(CC) $(CFLAGS) -c $(INC) ../../agetchar.c
agetflag.o: ../../agetflag.c
	$(CC) $(CFLAGS) -c $(INC) ../../agetflag.c
agetnum.o: ../../agetnum.c
	$(CC) $(CFLAGS) -c $(INC) ../../agetnum.c
agetstr.o: ../../agetstr.c
	$(CC) $(CFLAGS) -c $(INC) ../../agetstr.c

FORCE:

.PHONY: all install clean
