# libmp: /usr/lib/libmp.a and /usr/lib/slibmp.a (multiple precision integers, nonsegmented and segmented). System III
# has no source: from 2.11BSD (usr.lib/libmp; its sccsid lines out). Both libraries are made from the same sources
# (Library.SC 02/11/83).
# WEGA's forms: compare/libmp/SYSIII.md.
#
#   make        libmp.a slibmp.a
#   make install PREFIX=dir   dir/usr/lib/libmp.a, dir/usr/lib/slibmp.a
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
OBJS = pow.o gcd.o msqrt.o mdiv.o mout.o mult.o madd.o util.o

all: build/nonseg/libmp.a build/seg/slibmp.a

build/nonseg/libmp.a: FORCE
	test -d build/nonseg || mkdir build/nonseg ; cd build/nonseg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(CC) -f ../../Makefile libmp.a

build/seg/slibmp.a: FORCE
	test -d build/seg || mkdir build/seg ; cd build/seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(SCC) -f ../../Makefile slibmp.a

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib
	cp build/nonseg/libmp.a $(PREFIX)/usr/lib/libmp.a
	cp build/seg/slibmp.a $(PREFIX)/usr/lib/slibmp.a

clean:
	cd build/nonseg ; rm -f libmp.a  $(OBJS) Library.SC
	cd build/seg    ; rm -f slibmp.a $(OBJS) Library.SC

##################
# bin targets
##################

libmp.a: $(OBJS) ../../Library.SC
	cp ../../Library.SC ./Library.SC
	rm -f libmp.a
	$(AR) r libmp.a $(OBJS) Library.SC

slibmp.a: $(OBJS) ../../Library.SC
	cp ../../Library.SC ./Library.SC
	rm -f slibmp.a
	$(AR) r slibmp.a $(OBJS) Library.SC

###################
# obj targets
###################

pow.o: ../../pow.c
	$(CC) $(CFLAGS) -c $(INC) ../../pow.c
gcd.o: ../../gcd.c
	$(CC) $(CFLAGS) -c $(INC) ../../gcd.c
msqrt.o: ../../msqrt.c
	$(CC) $(CFLAGS) -c $(INC) ../../msqrt.c
mdiv.o: ../../mdiv.c
	$(CC) $(CFLAGS) -c $(INC) ../../mdiv.c
mout.o: ../../mout.c
	$(CC) $(CFLAGS) -c $(INC) ../../mout.c
mult.o: ../../mult.c
	$(CC) $(CFLAGS) -c $(INC) ../../mult.c
madd.o: ../../madd.c
	$(CC) $(CFLAGS) -c $(INC) ../../madd.c
util.o: ../../util.c
	$(CC) $(CFLAGS) -c $(INC) ../../util.c

FORCE:

.PHONY: all install clean
