# codgen, scodgen: the code generators (second pass of cc and scc), reconstructed from /lib/codgen and /lib/scodgen. The same sources
# make both: scodgen is codgen compiled with -DSEG (table3.c then includes table3.szcc.c)
# Both are non-segmented programs
#
#   make              codgen scodgen
#   make install PREFIX=dir
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh
CC = ccvz
CAS = casvw
LD = ldvw
CFLAGS = -O
PREFIX = /
STRIP = strip
LIBC = ../../../../../../../old/lib/libc-v15.a
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =
# the crt0.o of the libc; empty in make shipped, which does not build the libc in its place
LIBCRT0 = ../../../lib/libc/build/nonseg/crt0.o

NONSEG_OBJS = reader3.o rdr3.o local3.o order3.o match3.o allo3.o regallo3.o comm3.o table3.o wrt3.o regs3.o lcl3.o tr3.o optim3.o
SEG_OBJS = reader3.o rdr3.o local3.o order3.o match3.o allo3.o regallo3.o comm3.o table3.o wrt3.o regs3.o lcl3.o tr3.o optim3.o
ALL_TARGETS = build/nonseg/codgen build/seg/scodgen

all: $(ALL_TARGETS)

build/nonseg/codgen: crt0.o FORCE
	cd build/nonseg    ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile codgen

build/seg/scodgen: crt0.o FORCE
	cd build/seg   ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scodgen CFLAGS="$(CFLAGS) -DSEG"

clean:
	for d in $(ALL_TARGETS) ; do\
		dir=`expr $$d : '\(.*\)/[^/]*'`;\
		FILES="$$dir/codgen $$dir/scodgen";\
		for f in $(NONSEG_OBJS) $(SEG_OBJS); do FILES="$$FILES $$dir/$$f"; done;\
		rm -f $$FILES;\
	done
	rm -f crt0.o crt0.s

install: $(ALL_TARGETS)
	sh ../../../../mkdirs.sh $(PREFIX)/lib
	cp build/nonseg/codgen $(PREFIX)/lib/codgen
	$(STRIP) $(PREFIX)/lib/codgen
	cp build/seg/scodgen   $(PREFIX)/lib/scodgen
	$(STRIP) $(PREFIX)/lib/scodgen

#################
# CRT0 Target
##################
# the crt0.o of the libc (ZEUS's /lib/crt0.o)
crt0.o: $(LIBCRT0)
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else cp $(LIBCRT0) $@; fi

##################
# bin targets
##################

codgen: $(NONSEG_OBJS) ../../crt0.o
	$(LD) -X -e start -i -o $@ ../../crt0.o $(NONSEG_OBJS) $(LIBC)
	@set +e ; x=`od -b $@ | sed -n 2p | tr -s ' ' | grep '^0000020 ... ... ... ... ... ... ... ... ... ... ... ... 000 000 '` ; if [ -n "$$x" ] ; then echo "$@: text over 64K (sg_code of the segment table wrapped to 0; ld says nothing)" ; rm -f $@ ; exit 1 ; fi

scodgen: $(SEG_OBJS) ../../crt0.o
	$(LD) -X -e start -i -o $@ ../../crt0.o $(SEG_OBJS)    $(LIBC)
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

.PHONY: all install clean
