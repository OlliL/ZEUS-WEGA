# codgen, scodgen: the code generators (second pass of cc and scc), reconstructed from /lib/codgen and /lib/scodgen. The same sources
# make both: scodgen is codgen compiled with -DSEG (table3.c then includes table3.szcc.c)
# Both are non-segmented programs
#
#   make              codgen scodgen
#   make old          the passes of the old compilers in build/nonsegVER, build/segv1 (the switches: in the rules)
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
CAS = cas
LD = ld
CFLAGS = -O -I../../../../head/oldv7
PREFIX = /
STRIP = strip
LIBC = ../../../../lib/libc-v5.a
CRT = ../../../old/lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =

CRT0O = ../../crt0.o

NONSEG_OBJS = reader3.o rdr3.o local3.o order3.o match3.o allo3.o regallo3.o comm3.o table3.o wrt3.o regs3.o lcl3.o tr3.o optim3.o
SEG_OBJS = reader3.o rdr3.o local3.o order3.o match3.o allo3.o regallo3.o comm3.o table3.o wrt3.o regs3.o lcl3.o tr3.o optim3.o
ALL_TARGETS = build/nonseg/codgen build/seg/scodgen
VX_TARGETS = build/nonsegvx/codgen build/segvx/scodgen
OLD_TARGETS = build/nonsegv0/codgen build/nonsegv0a/codgen build/nonsegv0z/codgen build/nonsegv0y/codgen build/nonsegv0p/codgen build/nonsegv1/codgen build/nonsegv1l/codgen build/nonsegv1j/codgen build/segv1/scodgen build/nonsegv1c/codgen build/segv1c/scodgen build/segvk/scodgen build/segvc/scodgen build/nonsegvl/codgen build/segvl/scodgen build/segvz/scodgen build/nonsegvm/codgen build/nonsegvq/codgen build/nonsegvw/codgen build/segvw/scodgen

all: $(ALL_TARGETS)

old: $(OLD_TARGETS)

build/nonseg/codgen: crt0.o FORCE
	cd build/nonseg    ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile codgen
build/nonsegv0/codgen: crt0.o FORCE
	cd build/nonsegv0  ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile codgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V0"
build/nonsegv0a/codgen: crt0.o FORCE
	cd build/nonsegv0a ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile codgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V0A"
build/nonsegv0z/codgen: crt0.o FORCE
	cd build/nonsegv0z ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile codgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V0Z"
build/nonsegv0y/codgen: crt0.o FORCE
	cd build/nonsegv0y ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile codgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V0Y"
build/nonsegv0p/codgen: crt0.o FORCE
	cd build/nonsegv0p ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile codgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V0P"
build/nonsegv1/codgen: crt0.o FORCE
	cd build/nonsegv1  ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile codgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V1"
build/nonsegv1c/codgen: crt0.o FORCE
	cd build/nonsegv1c ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile codgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V1C"
# v1j (01/04/83, the acct programs of that day); v1l (01/14/83: lex, regcmp; the users of the former v1q): the switch sets of both in oldcc.h
build/nonsegv1j/codgen: crt0.o FORCE
	cd build/nonsegv1j ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile codgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V1J"
build/nonsegv1l/codgen: crt0.o FORCE
	cd build/nonsegv1l ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile codgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_V1L"

build/seg/scodgen: crt0.o FORCE
	cd build/seg   ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scodgen CFLAGS="$(CFLAGS) -DSEG"
build/segv1/scodgen: crt0.o FORCE
	cd build/segv1 ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scodgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DSEG -DOLD_V1"
build/segv1c/scodgen: crt0.o FORCE
	cd build/segv1c ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scodgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DSEG -DOLD_V1C"

build/segvc/scodgen: crt0.o FORCE
	cd build/segvc ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scodgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DSEG -DOLD_VC"

build/nonsegvl/codgen: crt0.o FORCE
	cd build/nonsegvl ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile codgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_VL"
build/segvl/scodgen: crt0.o FORCE
	cd build/segvl ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scodgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DSEG -DOLD_VL"
# the scodgen of ZEUS 3.21 (08/28/84; OLD_D6Z)
build/segvz/scodgen: crt0.o FORCE
	cd build/segvz ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scodgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DSEG -DOLD_VZ"

# vq: the shipped codgen with OLD_D65, for the spooler programs dqueuer, nq, xq, lpr
build/nonsegvq/codgen: crt0.o FORCE
	cd build/nonsegvq ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile codgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_VQ"
# vm: the shipped codgen with OLD_D72, for acctdusg (05/84)
build/nonsegvm/codgen: crt0.o FORCE
	cd build/nonsegvm ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile codgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DOLD_VM"

build/segvk/scodgen: crt0.o FORCE
	cd build/segvk ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scodgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DSEG -DOLD_VK"

# vw, the first one: built by the tools of the system as the other old versions, as the old drivers need it for the old libraries; make vw (vwinstall)
# puts the final one over it, built by old compilers with old libraries (increment 265)
build/nonsegvw/codgen: crt0.o FORCE
	cd build/nonsegvw ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile codgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS)"
build/segvw/scodgen: crt0.o FORCE
	cd build/segvw ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scodgen CC="cc" LIBC="$(LIBC)" CFLAGS="$(CFLAGS) -DSEG"

# vx: the codgen and scodgen of ZEUS 3.21 without its update (increment 282): the switch OLD_VX, built by ccvz with libc-v15 as there; dir/lib/vx, after make vw
VXFLAGS = LD=ldvw LIBC=../../../../lib/libc-v15.a INC='-I../../$(SRCTOP)/zeus/head -I../../$(SRCTOP)/common/head' CRT0O=../../../../lib/libc/build/nonseg/crt0.o
build/nonsegvx/codgen: FORCE
	cd build/nonsegvx ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile codgen CC=ccvz CFLAGS="-O -DOLD_VX" $(VXFLAGS)
build/segvx/scodgen: FORCE
	cd build/segvx ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scodgen CC=ccvz CFLAGS="-O -DSEG -DOLD_VX" $(VXFLAGS)

clean:
	for d in $(ALL_TARGETS) $(OLD_TARGETS) $(VX_TARGETS) ; do\
		dir=`expr $$d : '\(.*\)/[^/]*'`;\
		FILES="$$dir/codgen $$dir/scodgen";\
		for f in $(NONSEG_OBJS) $(SEG_OBJS); do FILES="$$FILES $$dir/$$f"; done;\
		rm -f $$FILES;\
	done
	rm -f crt0.o crt0.s

install: $(ALL_TARGETS)
	sh ../../../src/mkdirs.sh $(PREFIX)/lib
	cp build/nonseg/codgen $(PREFIX)/lib/codgen
	$(STRIP) $(PREFIX)/lib/codgen
	cp build/seg/scodgen   $(PREFIX)/lib/scodgen
	$(STRIP) $(PREFIX)/lib/scodgen

# vw: the shipped codgen and scodgen of WEGA 3.1, the old version vw (increment 205), dir/lib/vw; after make lib (its compiler and libc are old ones)
vwinstall: $(ALL_TARGETS)
	sh ../../../src/mkdirs.sh $(PREFIX)/lib/vw
	cp build/nonseg/codgen $(PREFIX)/lib/vw/codgen
	cp build/seg/scodgen $(PREFIX)/lib/vw/scodgen

vxinstall: $(VX_TARGETS)
	sh ../../../src/mkdirs.sh $(PREFIX)/lib/vx
	cp build/nonsegvx/codgen $(PREFIX)/lib/vx/codgen
	cp build/segvx/scodgen $(PREFIX)/lib/vx/scodgen

oldinstall: $(OLD_TARGETS)
	sh ../../../src/mkdirs.sh $(PREFIX)/lib/v1
	for v in v0 v0a v0z v0y v0p v1 v1l v1j; do \
		[ -d $(PREFIX)/lib/$$v ] || mkdir $(PREFIX)/lib/$$v ; \
		cp build/nonseg$$v/codgen $(PREFIX)/lib/$$v/codgen ; \
	done
	cp build/segv1/scodgen $(PREFIX)/lib/v1/scodgen
	[ -d $(PREFIX)/lib/v1c ] || mkdir $(PREFIX)/lib/v1c
	cp build/nonsegv1c/codgen $(PREFIX)/lib/v1c/codgen
	cp build/segv1c/scodgen $(PREFIX)/lib/v1c/scodgen
	[ -d $(PREFIX)/lib/vk ] || mkdir $(PREFIX)/lib/vk
	cp build/segvk/scodgen $(PREFIX)/lib/vk/scodgen
	[ -d $(PREFIX)/lib/vc ] || mkdir $(PREFIX)/lib/vc
	cp build/segvc/scodgen $(PREFIX)/lib/vc/scodgen
	[ -d $(PREFIX)/lib/vl ] || mkdir $(PREFIX)/lib/vl
	cp build/nonsegvl/codgen $(PREFIX)/lib/vl/codgen
	cp build/segvl/scodgen $(PREFIX)/lib/vl/scodgen
	[ -d $(PREFIX)/lib/vz ] || mkdir $(PREFIX)/lib/vz
	cp build/segvz/scodgen $(PREFIX)/lib/vz/scodgen
	[ -d $(PREFIX)/lib/vm ] || mkdir $(PREFIX)/lib/vm
	cp build/nonsegvm/codgen $(PREFIX)/lib/vm/codgen
	[ -d $(PREFIX)/lib/vq ] || mkdir $(PREFIX)/lib/vq
	cp build/nonsegvq/codgen $(PREFIX)/lib/vq/codgen
	[ -d $(PREFIX)/lib/vw ] || mkdir $(PREFIX)/lib/vw
	cp build/nonsegvw/codgen $(PREFIX)/lib/vw/codgen
	cp build/segvw/scodgen $(PREFIX)/lib/vw/scodgen

#################
# CRT0 Target
##################
crt0.s: $(CRT)/mkcrt0.sh $(CRT)/crt0.s.in $(CRT)/crt0.list
	sh $(CRT)/mkcrt0.sh codgen > $@

crt0.o: crt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ $<; fi

##################
# bin targets
##################

codgen: $(NONSEG_OBJS) $(CRT0O)
	$(LD) -X -e start -i -o $@ $(CRT0O) $(NONSEG_OBJS) $(LIBC)
	@set +e ; x=`od -b $@ | sed -n 2p | tr -s ' ' | grep '^0000020 ... ... ... ... ... ... ... ... ... ... ... ... 000 000 '` ; if [ -n "$$x" ] ; then echo "$@: text over 64K (sg_code of the segment table wrapped to 0; ld says nothing)" ; rm -f $@ ; exit 1 ; fi

scodgen: $(SEG_OBJS) $(CRT0O)
	$(LD) -X -e start -i -o $@ $(CRT0O) $(SEG_OBJS)    $(LIBC)
	@set +e ; x=`od -b $@ | sed -n 2p | tr -s ' ' | grep '^0000020 ... ... ... ... ... ... ... ... ... ... ... ... 000 000 '` ; if [ -n "$$x" ] ; then echo "$@: text over 64K (sg_code of the segment table wrapped to 0; ld says nothing)" ; rm -f $@ ; exit 1 ; fi

###################
# obj targets
###################

$(NONSEG_OBJS) $(SEG_OBJS): ../../mfile3 ../../../mip/manifest ../../../mip/rdr.h ../../../z8000/macdefs ../../../z8000/mac2defs

reader3.o: ../../reader3.c
	$(CC) $(CFLAGS) -c $(INC) ../../reader3.c
rdr3.o: ../../rdr3.c ../../../mip/rdr.2.5
	$(CC) $(CFLAGS) -c $(INC) ../../rdr3.c
local3.o: ../../local3.c
	$(CC) $(CFLAGS) -c $(INC) ../../local3.c
order3.o: ../../order3.c
	$(CC) $(CFLAGS) -c $(INC) ../../order3.c
match3.o: ../../match3.c
	$(CC) $(CFLAGS) -c $(INC) ../../match3.c
allo3.o: ../../allo3.c
	$(CC) $(CFLAGS) -c $(INC) ../../allo3.c
regallo3.o: ../../regallo3.c
	$(CC) $(CFLAGS) -c $(INC) ../../regallo3.c
comm3.o: ../../comm3.c ../../../mip/common.2.5
	$(CC) $(CFLAGS) -c $(INC) ../../comm3.c
wrt3.o: ../../wrt3.c
	$(CC) $(CFLAGS) -c $(INC) ../../wrt3.c
regs3.o: ../../regs3.c
	$(CC) $(CFLAGS) -c $(INC) ../../regs3.c
lcl3.o: ../../lcl3.c
	$(CC) $(CFLAGS) -c $(INC) ../../lcl3.c
tr3.o: ../../tr3.c
	$(CC) $(CFLAGS) -c $(INC) ../../tr3.c
optim3.o: ../../optim3.c ../../../mip/optim.2.5
	$(CC) $(CFLAGS) -c $(INC) ../../optim3.c
table3.o: ../../table3.c ../../table3.nzcc.c ../../table3.szcc.c
	$(CC) $(CFLAGS) -c $(INC) ../../table3.c

FORCE:

.PHONY: all install clean old oldinstall
