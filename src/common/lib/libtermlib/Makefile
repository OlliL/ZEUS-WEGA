# libtermlib: /usr/lib/libtermlib.a and /usr/lib/slibtermlib.a (the termcap library, nonsegmented and segmented). System
# III has no source: from 2.11BSD (usr.lib/libtermlib; its sccsid lines out) with the CM_ options of its Makefile. Both
# libraries are made from the same sources (Library.SC 01/23/83). WEGA's (older)
# forms: compare/libtermlib/SYSIII.md.
#
#   make        libtermlib.a slibtermlib.a
#   make install PREFIX=dir   dir/usr/lib/libtermlib.a, dir/usr/lib/slibtermlib.a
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
CFLAGS = -O -DCM_N -DCM_GT -DCM_B -DCM_D $(SHIP)
SHIP = -DSHIPPED
AR = ar
OBJS = termcap.o tgoto.o tputs.o

all: build/nonseg/libtermlib.a build/seg/slibtermlib.a

build/nonseg/libtermlib.a: FORCE
	test -d build/nonseg || mkdir build/nonseg ; cd build/nonseg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(CC) -f ../../Makefile libtermlib.a

build/seg/slibtermlib.a: FORCE
	test -d build/seg || mkdir build/seg ; cd build/seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(SCC) -f ../../Makefile slibtermlib.a

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib
	cp build/nonseg/libtermlib.a $(PREFIX)/usr/lib/libtermlib.a
	cp build/seg/slibtermlib.a $(PREFIX)/usr/lib/slibtermlib.a

clean:
	cd build/nonseg ; rm -f libtermlib.a  $(OBJS) Library.SC
	cd build/seg    ; rm -f slibtermlib.a $(OBJS) Library.SC

##################
# bin targets
##################

libtermlib.a: $(OBJS) ../../Library.SC
	cp ../../Library.SC ./Library.SC
	rm -f libtermlib.a
	$(AR) r libtermlib.a $(OBJS) Library.SC

slibtermlib.a: $(OBJS) ../../Library.SC
	cp ../../Library.SC ./Library.SC
	rm -f slibtermlib.a
	$(AR) r slibtermlib.a $(OBJS) Library.SC

###################
# obj targets
###################

termcap.o: ../../termcap.c
	$(CC) $(CFLAGS) -c $(INC) ../../termcap.c
tgoto.o: ../../tgoto.c
	$(CC) $(CFLAGS) -c $(INC) ../../tgoto.c
tputs.o: ../../tputs.c
	$(CC) $(CFLAGS) -c $(INC) ../../tputs.c

FORCE:

.PHONY: all install clean
