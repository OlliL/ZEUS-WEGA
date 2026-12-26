# cparse, scparse: pass 1 of cc and scc (PCC front end) of WEGA, reconstructed from /lib/cparse. scparse is the same source with -DSEG,
# the objects in seg. Byte-identical as installed (stripped).
#
#   make             build/nonseg/cparse, build/seg/scparse
#   make old         the passes of the old compilers in build/nonsegVER, build/segv1 (the switches: in the rules)
#   make install PREFIX=dir, make oldinstall PREFIX=dir (dir/lib/VER/)
#   make clean
#
# The parser cgram1.y is made into cgram1.c by yacc.

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh
CC = ccv0p
CAS = cas
LD = ld
YACC = yacc
CFLAGS = -O -I../../../../head/oldv7
PREFIX = /
STRIP = strip
LIBC = ../../../../lib/libc-v7.a
CRT = ../../../old/lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =

CRT0O = ../../crt0.o
LDFLAGS = -e start -i
GDEF =

NONSEG_OBJS = cgram1.o xdefs1.o scan1.o pftn1.o trees1.o optim1.o code1.o local1.o comm1.o vinit1.o sym1.o sym2.o
SEG_OBJS = $(NONSEG_OBJS)
ALL_TARGETS = build/nonseg/cparse build/seg/scparse
VX_TARGETS = build/nonsegvx/cparse build/segvx/scparse
OLD_TARGETS = build/nonsegv0/cparse build/nonsegv0y/cparse build/nonsegv0p/cparse build/nonsegv1/cparse build/nonsegvm/cparse build/nonsegv1m/cparse build/nonsegvz/cparse build/segvz/scparse build/segv1/scparse build/segvc/scparse build/segvl/scparse build/nonsegvw/cparse build/segvw/scparse

all: $(ALL_TARGETS)

old: $(OLD_TARGETS)

build/nonseg/cparse: crt0.o FORCE
	cd build/nonseg    ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile cparse
build/nonsegv0/cparse: crt0.o FORCE
	cd build/nonsegv0  ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile cparse CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V0"
build/nonsegv0y/cparse: crt0.o FORCE
	cd build/nonsegv0y ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile cparse CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V0Y"
build/nonsegv0p/cparse: crt0.o FORCE
	cd build/nonsegv0p ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile cparse CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V0P"
build/nonsegv1/cparse: crt0.o FORCE
	cd build/nonsegv1  ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile cparse CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V1"

# vm: the shipped cparse with OLD_D1S (built by cc as the other old passes; the malloc of libc-v7.a, which the shipped
# cparse has, and of /lib/libc.a give the same frame words: measured)
build/nonsegvm/cparse: crt0.o FORCE
	cd build/nonsegvm  ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile cparse CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_VM"
# v1m: vm as nroff (07/08/83) needs it: a cast of a constant folded only by optim (OLD_D82), a string ends at its first null byte (OLD_D83)
build/nonsegv1m/cparse: crt0.o FORCE
	cd build/nonsegv1m ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile cparse CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V1M"

# vz: the shipped cparse with OLD_D12B (local of 02/84: its statics in the .bss)
build/nonsegvz/cparse: crt0.o FORCE
	cd build/nonsegvz  ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile cparse CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_VZ"
# sccvz: the shipped scparse with OLD_D12B (the segmented cc of ZEUS 3.21 as far as measured: crypt of slibc.a, cparse, gopt)
build/segvz/scparse: crt0.o FORCE
	cd build/segvz  ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scparse CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DSEG -DOLD_VZ"

build/seg/scparse: crt0.o FORCE
	cd build/seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scparse CFLAGS="$(CFLAGS) -DSEG"
build/segv1/scparse: crt0.o FORCE
	cd build/segv1 ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scparse CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DSEG -DOLD_V1"

build/segvc/scparse: crt0.o FORCE
	cd build/segvc ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scparse CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DSEG -DOLD_VC"

# vk: not in OLD_TARGETS. OLD_D1S reads what a malloc'd symbol entry held before, so the malloc linked in decides; with the one
# of the shipped /lib/libc.a (stage1) three kernel modules (sys4, lock, iget) come out with other frames. It needs $(LIBC)
# (libc-v5.a), which is there only after make lib: vkinstall, stage2 of src/Makefile.
build/segvk/scparse: crt0.o FORCE
	cd build/segvk ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scparse CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DSEG -DOLD_VK"

build/segvl/scparse: crt0.o FORCE
	cd build/segvl ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scparse CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DSEG -DOLD_VL"

# vw, the first one: built by the tools of the system as the other old versions, as the old drivers need it for the old libraries; make vw (vwinstall)
# puts the final one over it, built by old compilers with old libraries (increment 265)
build/nonsegvw/cparse: crt0.o FORCE
	cd build/nonsegvw ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile cparse CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS)"
build/segvw/scparse: crt0.o FORCE
	cd build/segvw ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scparse CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DSEG"

# vx: the cparse and scparse of ZEUS 3.21 without its update (increment 282): the switch OLD_VX, both segmented programs, built by sccvz with slibc-v15 as there; dir/lib/vx, after make vw
VXFLAGS = LD=sldvw LDFLAGS='-X -i -e start -z -Mt0 -Md1 -Mb1' LIBC=../../../../lib/slibc-v15.a CRT0O=../../../../lib/libc/build/seg/scrt0.o INC='-I../../$(SRCTOP)/zeus/head -I../../$(SRCTOP)/common/head' GDEF=-DOLD_VX
build/nonsegvx/cparse: FORCE
	cd build/nonsegvx ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile cparse CC=sccvz CFLAGS="-O -DOLD_VX" $(VXFLAGS)
build/segvx/scparse: FORCE
	cd build/segvx ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scparse CC=sccvz CFLAGS="-O -DSEG -DOLD_VX" $(VXFLAGS)

clean:
	for d in $(ALL_TARGETS) $(OLD_TARGETS) $(VX_TARGETS) build/segvk/scparse ; do\
		dir=`expr $$d : '\(.*\)/[^/]*'`;\
		FILES="$$dir/cparse $$dir/scparse $$dir/cgram1.c $$dir/gram.y";\
		for f in $(NONSEG_OBJS) $(SEG_OBJS); do FILES="$$FILES $$dir/$$f"; done;\
		rm -f $$FILES;\
	done
	rm -f crt0.o crt0.s

install: $(ALL_TARGETS)
	sh ../../../src/mkdirs.sh $(PREFIX)/lib
	cp build/nonseg/cparse $(PREFIX)/lib/cparse
	$(STRIP) $(PREFIX)/lib/cparse
	cp build/seg/scparse   $(PREFIX)/lib/scparse
	$(STRIP) $(PREFIX)/lib/scparse

oldinstall: $(OLD_TARGETS)
	sh ../../../src/mkdirs.sh $(PREFIX)/lib/v1
	for v in v0 v0y v0p v1 ; do \
		[ -d $(PREFIX)/lib/$$v ] || mkdir $(PREFIX)/lib/$$v ; \
		cp build/nonseg$$v/cparse $(PREFIX)/lib/$$v/cparse ; \
	done
	cp build/segv1/scparse $(PREFIX)/lib/v1/scparse
	[ -d $(PREFIX)/lib/vm ] || mkdir $(PREFIX)/lib/vm
	cp build/nonsegvm/cparse $(PREFIX)/lib/vm/cparse
	[ -d $(PREFIX)/lib/v1m ] || mkdir $(PREFIX)/lib/v1m
	cp build/nonsegv1m/cparse $(PREFIX)/lib/v1m/cparse
	[ -d $(PREFIX)/lib/vz ] || mkdir $(PREFIX)/lib/vz
	cp build/nonsegvz/cparse $(PREFIX)/lib/vz/cparse
	cp build/segvz/scparse $(PREFIX)/lib/vz/scparse
	[ -d $(PREFIX)/lib/vc ] || mkdir $(PREFIX)/lib/vc
	cp build/segvc/scparse $(PREFIX)/lib/vc/scparse
	[ -d $(PREFIX)/lib/vl ] || mkdir $(PREFIX)/lib/vl
	cp build/segvl/scparse $(PREFIX)/lib/vl/scparse
	[ -d $(PREFIX)/lib/vw ] || mkdir $(PREFIX)/lib/vw
	cp build/nonsegvw/cparse $(PREFIX)/lib/vw/cparse
	cp build/segvw/scparse $(PREFIX)/lib/vw/scparse

# vw: the shipped cparse and scparse of WEGA 3.1, the old version vw (increment 205), dir/lib/vw; after make lib (its compiler and libc are old ones)
vwinstall: $(ALL_TARGETS)
	sh ../../../src/mkdirs.sh $(PREFIX)/lib/vw
	cp build/nonseg/cparse $(PREFIX)/lib/vw/cparse
	cp build/seg/scparse $(PREFIX)/lib/vw/scparse

vxinstall: $(VX_TARGETS)
	sh ../../../src/mkdirs.sh $(PREFIX)/lib/vx
	cp build/nonsegvx/cparse $(PREFIX)/lib/vx/cparse
	cp build/segvx/scparse $(PREFIX)/lib/vx/scparse

vkinstall: build/segvk/scparse
	[ -d $(PREFIX)/lib/vk ] || mkdir $(PREFIX)/lib/vk
	cp build/segvk/scparse $(PREFIX)/lib/vk/scparse

#################
# CRT0 Target
##################
crt0.s: $(CRT)/mkcrt0.sh $(CRT)/crt0.s.in $(CRT)/crt0.list
	sh $(CRT)/mkcrt0.sh cparse > $@

crt0.o: crt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ $<; fi

##################
# bin targets
##################

cparse: $(NONSEG_OBJS) $(CRT0O)
	$(LD) $(LDFLAGS) -o $@ $(CRT0O) $(NONSEG_OBJS) $(LIBC)

scparse: $(SEG_OBJS) $(CRT0O)
	$(LD) $(LDFLAGS) -o $@ $(CRT0O) $(SEG_OBJS)    $(LIBC)

###################
# obj targets
###################

$(NONSEG_OBJS): ../../mfile1 ../../../mip/manifest ../../../z8000/macdefs ../../../../head/oldv7/stdio.h

# yacc knows no #ifdef: the grammar goes through cpp first, for OLD_VX alone (GDEF; the lines that name it); every other # line waits behind an @
gram.y: ../../cgram1.y
	sed -e '/OLD_VX/!s/^#/@#/' ../../cgram1.y > gram1.y
	$(RUN) /lib/cpp -P $(GDEF) gram1.y gram2.y
	sed -e 's/^@#/#/' gram2.y > gram.y
	rm -f gram1.y gram2.y

cgram1.c: gram.y
	$(YACC) gram.y
	mv y.tab.c cgram1.c
cgram1.o: cgram1.c
	$(CC) $(CFLAGS) -I../../ -c $(INC) cgram1.c
xdefs1.o: ../../xdefs1.c
	$(CC) $(CFLAGS) -c $(INC) ../../xdefs1.c
scan1.o: ../../scan1.c
	$(CC) $(CFLAGS) -c $(INC) ../../scan1.c
pftn1.o: ../../pftn1.c
	$(CC) $(CFLAGS) -c $(INC) ../../pftn1.c
trees1.o: ../../trees1.c
	$(CC) $(CFLAGS) -c $(INC) ../../trees1.c
optim1.o: ../../optim1.c ../../../mip/optim.2.5
	$(CC) $(CFLAGS) -c $(INC) ../../optim1.c
code1.o: ../../code1.c
	$(CC) $(CFLAGS) -c $(INC) ../../code1.c
local1.o: ../../local1.c
	$(CC) $(CFLAGS) -c $(INC) ../../local1.c
comm1.o: ../../comm1.c ../../../mip/common.2.5
	$(CC) $(CFLAGS) -c $(INC) ../../comm1.c
vinit1.o: ../../vinit1.c
	$(CC) $(CFLAGS) -c $(INC) ../../vinit1.c
sym1.o: ../../sym1.c
	$(CC) $(CFLAGS) -c $(INC) ../../sym1.c
sym2.o: ../../sym2.c
	$(CC) $(CFLAGS) -c $(INC) ../../sym2.c

FORCE:

.PHONY: all install clean old oldinstall vkinstall
