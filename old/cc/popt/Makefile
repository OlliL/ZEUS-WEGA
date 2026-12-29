# popt, spopt: the peephole optimizer of cc and scc, reconstructed from /lib/popt. spopt is the same source with -DSPOPT, the objects in
# seg. Byte-identical with the originals.
#
#   make              build/nonseg/popt, build/seg/spopt
#   make old          the passes of the old compilers in build/nonsegVER, build/segv1, build/segvk (the switches: in the rules)
#   make install PREFIX=dir, make oldinstall PREFIX=dir (dir/lib/VER/)
#   make clean

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccv0p
LD = ld
CFLAGS = -O -I../../../../head/oldv7
PREFIX = /
STRIP = strip
LIBC = ../../../../lib/libc-v5.a
CRT0 = /lib/crt0.o

NONSEG_OBJS = z20.o z21.o z22.o z23.o
SEG_OBJS = $(NONSEG_OBJS)
ALL_TARGETS = build/nonseg/popt build/seg/spopt
VX_TARGETS = build/nonsegvx/popt build/segvx/spopt
OLD_TARGETS = build/nonsegv0/popt build/nonsegv0p/popt build/nonsegv1/popt build/nonsegv1j/popt build/segv1/spopt build/segvk/spopt build/segvc/spopt build/nonsegvw/popt build/segvw/spopt

all: $(ALL_TARGETS)

old: $(OLD_TARGETS)

build/nonseg/popt: FORCE
	cd build/nonseg    ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile popt
build/nonsegv0/popt: FORCE
	cd build/nonsegv0  ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile popt CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V0"
build/nonsegv0p/popt: FORCE
	cd build/nonsegv0p ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile popt CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V0P"
build/nonsegv1/popt: FORCE
	cd build/nonsegv1  ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile popt CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V1"
# v1j (12/82, 01/83; v1l and v1p run it too): the popt without the switches of v1 (OLD_D52: od putn; OLD_D20: dd match, the loop not rotated)
build/nonsegv1j/popt: FORCE
	cd build/nonsegv1j ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile popt CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V1J"

build/seg/spopt: FORCE
	cd build/seg   ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile spopt CFLAGS="$(CFLAGS) -DSPOPT"
build/segv1/spopt: FORCE
	cd build/segv1 ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile spopt CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DSPOPT -DOLD_V1"
build/segvk/spopt: FORCE
	cd build/segvk ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile spopt CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DSPOPT -DOLD_VK"
build/segvc/spopt: FORCE
	cd build/segvc ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile spopt CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DSPOPT -DOLD_VC"

# vw, the first one: built by the tools of the system as the other old versions, as the old drivers need it for the old libraries; make vw (vwinstall)
# puts the final one over it, built by old compilers with old libraries (increment 265)
build/nonsegvw/popt: FORCE
	cd build/nonsegvw ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile popt CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS)"
build/segvw/spopt: FORCE
	cd build/segvw ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile spopt CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DSPOPT"

# vx: the popt and spopt of ZEUS 3.21 without its update (increment 282): the switch OLD_VX, built by ccvz with libc-v15 as there; dir/lib/vx, after make vw
VXFLAGS = LD=ldvw LIBC=../../../../lib/libc-v15.a INC='-I../../$(SRCTOP)/zeus/head -I../../$(SRCTOP)/common/head' CRT0=../../../../lib/libc/build/nonseg/crt0.o
build/nonsegvx/popt: FORCE
	cd build/nonsegvx ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile popt CC=ccvz CFLAGS="-O -DOLD_VX" $(VXFLAGS)
build/segvx/spopt: FORCE
	cd build/segvx ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile spopt CC=ccvz CFLAGS="-O -DSPOPT -DOLD_VX" $(VXFLAGS)

clean:
	for d in $(ALL_TARGETS) $(OLD_TARGETS) $(VX_TARGETS) ; do\
		dir=`expr $$d : '\(.*\)/[^/]*'`;\
		FILES="$$dir/popt $$dir/spopt";\
		for f in $(NONSEG_OBJS) $(SEG_OBJS); do FILES="$$FILES $$dir/$$f"; done;\
		rm -f $$FILES;\
	done
	rm -f crt0.o crt0.s

install: $(ALL_TARGETS)
	sh ../../../src/mkdirs.sh $(PREFIX)/lib
	cp build/nonseg/popt $(PREFIX)/lib/popt
	$(STRIP) $(PREFIX)/lib/popt
	cp build/seg/spopt   $(PREFIX)/lib/spopt
	$(STRIP) $(PREFIX)/lib/spopt

# vw: the shipped popt and spopt of WEGA 3.1, the old version vw (increment 205), dir/lib/vw; after make lib (its compiler and libc are old ones)
vwinstall: $(ALL_TARGETS)
	sh ../../../src/mkdirs.sh $(PREFIX)/lib/vw
	cp build/nonseg/popt $(PREFIX)/lib/vw/popt
	cp build/seg/spopt $(PREFIX)/lib/vw/spopt

vxinstall: $(VX_TARGETS)
	sh ../../../src/mkdirs.sh $(PREFIX)/lib/vx
	cp build/nonsegvx/popt $(PREFIX)/lib/vx/popt
	cp build/segvx/spopt $(PREFIX)/lib/vx/spopt

oldinstall: $(OLD_TARGETS)
	sh ../../../src/mkdirs.sh $(PREFIX)/lib/v1
	for v in v0 v0p v1 v1j ; do \
		[ -d $(PREFIX)/lib/$$v ] || mkdir $(PREFIX)/lib/$$v ; \
		cp build/nonseg$$v/popt $(PREFIX)/lib/$$v/popt ; \
	done
	cp build/segv1/spopt $(PREFIX)/lib/v1/spopt
	[ -d $(PREFIX)/lib/vk ] || mkdir $(PREFIX)/lib/vk
	cp build/segvk/spopt $(PREFIX)/lib/vk/spopt
	[ -d $(PREFIX)/lib/vc ] || mkdir $(PREFIX)/lib/vc
	cp build/segvc/spopt $(PREFIX)/lib/vc/spopt
	[ -d $(PREFIX)/lib/vw ] || mkdir $(PREFIX)/lib/vw
	cp build/nonsegvw/popt $(PREFIX)/lib/vw/popt
	cp build/segvw/spopt $(PREFIX)/lib/vw/spopt

##################
# bin targets
##################

popt: $(NONSEG_OBJS)
	$(LD) -X -e start -i -o $@ $(CRT0) $(NONSEG_OBJS) $(LIBC)

spopt: $(SEG_OBJS)
	$(LD) -X -e start -i -o $@ $(CRT0) $(SEG_OBJS)    $(LIBC)

###################
# obj targets
###################

$(NONSEG_OBJS): ../../z2.h ../../../../head/oldv7/stdio.h

z20.o: ../../z20.c
	$(CC) $(CFLAGS) -c $(INC) ../../z20.c
z21.o: ../../z21.c
	$(CC) $(CFLAGS) -c $(INC) ../../z21.c
z22.o: ../../z22.c
	$(CC) $(CFLAGS) -c $(INC) ../../z22.c
z23.o: ../../z23.c
	$(CC) $(CFLAGS) -c $(INC) ../../z23.c

FORCE:

.PHONY: all install clean old oldinstall
