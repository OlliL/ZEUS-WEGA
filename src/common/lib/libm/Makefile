# libm: /lib/libm.a and /lib/slibm.a (the math library, nonsegmented and segmented), from the System III sources
# (tmp/sys3/usr/src/lib/libm) and fputil.s (PLZ/ASM, no source in System III or BSD: written from the original members,
# fputil.s nonsegmented, sfputil.s segmented). Both libraries are made from the
# same sources (their Library.SC are equal, 01/18/83 and 01/19/83). WEGA changed exp.c (maxf 709), jn.c (sign of jn for a negative x),
# pow.c (only the form): compare/libm/SYSIII.md.
#
#   make        libm.a slibm.a
#   make install PREFIX=dir   dir/lib/libm.a, dir/lib/slibm.a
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
AS = as
PREFIX = /
CFLAGS = -O $(SHIP)
SHIP = -DSHIPPED
AR = ar
COBJS = asin.o atan.o fmod.o gamma.o hypot.o jn.o j0.o j1.o pow.o log.o sin.o tan.o tanh.o sinh.o exp.o

all: build/nonseg/libm.a build/seg/slibm.a

build/nonseg/libm.a: FORCE
	test -d build/nonseg || mkdir build/nonseg ; cd build/nonseg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(CC) FPUTIL=fputil.s -f ../../Makefile libm.a

build/seg/slibm.a: FORCE
	test -d build/seg || mkdir build/seg ; cd build/seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(SCC) FPUTIL=sfputil.s -f ../../Makefile slibm.a

install: all
	sh ../../../mkdirs.sh $(PREFIX)/lib
	cp build/nonseg/libm.a $(PREFIX)/lib/libm.a
	cp build/seg/slibm.a $(PREFIX)/lib/slibm.a

clean:
	cd build/nonseg ; rm -f libm.a  $(COBJS) fputil.o Library.SC
	cd build/seg    ; rm -f slibm.a $(COBJS) fputil.o Library.SC

##################
# bin targets
##################

libm.a: $(COBJS) fputil.o ../../Library.SC
	cp ../../Library.SC ./Library.SC
	rm -f libm.a
	$(AR) r libm.a $(COBJS) fputil.o Library.SC

slibm.a: $(COBJS) fputil.o ../../Library.SC
	cp ../../Library.SC ./Library.SC
	rm -f slibm.a
	$(AR) r slibm.a $(COBJS) fputil.o Library.SC

###################
# obj targets
###################

fputil.o: ../../$(FPUTIL)
	$(AS) -f -o fputil.o ../../$(FPUTIL)
asin.o: ../../asin.c
	$(CC) $(CFLAGS) -c $(INC) ../../asin.c
atan.o: ../../atan.c
	$(CC) $(CFLAGS) -c $(INC) ../../atan.c
fmod.o: ../../fmod.c
	$(CC) $(CFLAGS) -c $(INC) ../../fmod.c
gamma.o: ../../gamma.c
	$(CC) $(CFLAGS) -c $(INC) ../../gamma.c
hypot.o: ../../hypot.c
	$(CC) $(CFLAGS) -c $(INC) ../../hypot.c
jn.o: ../../jn.c
	$(CC) $(CFLAGS) -c $(INC) ../../jn.c
j0.o: ../../j0.c
	$(CC) $(CFLAGS) -c $(INC) ../../j0.c
j1.o: ../../j1.c
	$(CC) $(CFLAGS) -c $(INC) ../../j1.c
pow.o: ../../pow.c
	$(CC) $(CFLAGS) -c $(INC) ../../pow.c
log.o: ../../log.c
	$(CC) $(CFLAGS) -c $(INC) ../../log.c
sin.o: ../../sin.c
	$(CC) $(CFLAGS) -c $(INC) ../../sin.c
tan.o: ../../tan.c
	$(CC) $(CFLAGS) -c $(INC) ../../tan.c
tanh.o: ../../tanh.c
	$(CC) $(CFLAGS) -c $(INC) ../../tanh.c
sinh.o: ../../sinh.c
	$(CC) $(CFLAGS) -c $(INC) ../../sinh.c
exp.o: ../../exp.c
	$(CC) $(CFLAGS) -c $(INC) ../../exp.c

FORCE:

.PHONY: all install clean
