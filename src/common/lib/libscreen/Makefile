# libscreen: /usr/lib/libscreen.a and /usr/lib/slibscreen.a (the "screen-oriented" interface over curses of vls and vnews,
# nonsegmented and segmented). No source is known (System III, BSD, the web, the local backups): io.c, mesg.c, mvcursor.c
# and scrn.c are written from the original members. Both libraries are made from the same sources (Library.SC 01/30/83) by
# v1 (ccv1, sccv1 from OLDROOT) with -O; io.c needs the V7 stdio.h (src/head/oldv7: getchar). compare/libscreen/SYSIII.md.
# Headers: arhdr.s, sarhdr.s, mkar.sh.
#
#   make        libscreen.a slibscreen.a
#   make install PREFIX=dir   dir/usr/lib/libscreen.a, dir/usr/lib/slibscreen.a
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
CFLAGS = -O $(OLDH) $(SHIP)
# make shipped (../Makefile): BUILDDIR=shipped-, SHIP=-DSHIPPED, MKAR: ../../../shipar.sh (ar), OLDH empty (/usr/include)
BUILDDIR =
SHIP =
MKAR = sh ../../mkar.sh
OLDH = -I../../../../../../old/head/oldv7
OBJS = io.o mesg.o mvcursor.o scrn.o

all: build/nonseg/libscreen.a build/seg/slibscreen.a

build/nonseg/libscreen.a: FORCE
	test -d build/$(BUILDDIR)nonseg || mkdir build/$(BUILDDIR)nonseg ; cd build/$(BUILDDIR)nonseg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(CC) -f ../../Makefile libscreen.a

build/seg/slibscreen.a: FORCE
	test -d build/$(BUILDDIR)seg || mkdir build/$(BUILDDIR)seg ; cd build/$(BUILDDIR)seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(SCC) -f ../../Makefile slibscreen.a

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib
	cp build/$(BUILDDIR)nonseg/libscreen.a $(PREFIX)/usr/lib/libscreen.a
	cp build/$(BUILDDIR)seg/slibscreen.a $(PREFIX)/usr/lib/slibscreen.a

clean:
	cd build/nonseg ; rm -f libscreen.a  arhdr.o $(OBJS) Library.SC
	cd build/seg    ; rm -f slibscreen.a arhdr.o $(OBJS) Library.SC

##################
# bin targets
##################

libscreen.a: $(OBJS) ../../arhdr.s ../../mkar.sh ../../Library.SC
	cp ../../Library.SC ./Library.SC
	$(CAS) -u -o arhdr.o ../../arhdr.s
	$(MKAR) libscreen.a arhdr.o $(OBJS) Library.SC

slibscreen.a: $(OBJS) ../../sarhdr.s ../../mkar.sh ../../Library.SC
	cp ../../Library.SC ./Library.SC
	$(CAS) -u -o arhdr.o ../../sarhdr.s
	$(MKAR) slibscreen.a arhdr.o $(OBJS) Library.SC

###################
# obj targets
###################

io.o: ../../io.c
	$(CC) $(CFLAGS) -c $(INC) ../../io.c
mesg.o: ../../mesg.c
	$(CC) $(CFLAGS) -c $(INC) ../../mesg.c
mvcursor.o: ../../mvcursor.c
	$(CC) $(CFLAGS) -c $(INC) ../../mvcursor.c
scrn.o: ../../scrn.c
	$(CC) $(CFLAGS) -c $(INC) ../../scrn.c

FORCE:

.PHONY: all install clean
