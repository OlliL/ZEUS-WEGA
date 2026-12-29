# cparse, scparse: pass 1 of cc and scc (PCC front end) of ZEUS 3.21 UPDATE (increments 210, 286; WEGA 3.1's: tag v3.1-wega), reconstructed
# from /lib/cparse and /lib/scparse. scparse is the same source with -DSEG, the objects in seg. Byte-identical as installed
# (stripped). Both are segmented programs (E611, separate I and D). Of the update (increment 286): built by the compiler of the system,
# the scc of the update itself (sym1.o: only its scodgen gives copysym; the other modules are the same by sccvz), linked with the slibc.a of
# the libc; the commons (large tables) stand in segment 2, where sld puts them without a -Mb.
#
#   make             build/nonseg/cparse, build/seg/scparse
#   make install PREFIX=dir
#   make clean
#
# The parser cgram1.y is made into cgram1.c by yacc.

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh
SCC = scc
SLD = sldvw
SLDFLAGS = -X -i -e start -z -Mt0 -Md1
YACC = yacc
CFLAGS = -O
PREFIX = /
STRIP = strip
LIBC = ../../../../../lib/libc/build/seg/slibc.a
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =
# the scrt0.o of the libc; empty in make shipped, which does not build the libc in its place
LIBCRT0 = ../../../lib/libc/build/seg/scrt0.o

NONSEG_OBJS = cgram1.o xdefs1.o scan1.o pftn1.o trees1.o optim1.o code1.o local1.o comm1.o vinit1.o sym1.o sym2.o
SEG_OBJS = $(NONSEG_OBJS)
ALL_TARGETS = build/nonseg/cparse build/seg/scparse

all: $(ALL_TARGETS)

build/nonseg/cparse: scrt0.o FORCE
	cd build/nonseg    ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile cparse

build/seg/scparse: scrt0.o FORCE
	cd build/seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scparse CFLAGS="$(CFLAGS) -DSEG"

clean:
	for d in $(ALL_TARGETS) ; do\
		dir=`expr $$d : '\(.*\)/[^/]*'`;\
		FILES="$$dir/cparse $$dir/scparse $$dir/cgram1.c";\
		for f in $(NONSEG_OBJS) $(SEG_OBJS); do FILES="$$FILES $$dir/$$f"; done;\
		rm -f $$FILES;\
	done
	rm -f scrt0.o

install: $(ALL_TARGETS)
	sh ../../../../mkdirs.sh $(PREFIX)/lib
	cp build/nonseg/cparse $(PREFIX)/lib/cparse
	$(STRIP) $(PREFIX)/lib/cparse
	cp build/seg/scparse   $(PREFIX)/lib/scparse
	$(STRIP) $(PREFIX)/lib/scparse

#################
# SCRT0 Target
##################
# the scrt0.o of the libc (ZEUS's /lib/scrt0.o)
scrt0.o: $(LIBCRT0)
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/scrt0.o $@; else cp $(LIBCRT0) $@; fi

##################
# bin targets
##################

cparse: $(NONSEG_OBJS) ../../scrt0.o
	$(SLD) $(SLDFLAGS) -o $@ ../../scrt0.o $(NONSEG_OBJS) $(LIBC)

scparse: $(SEG_OBJS) ../../scrt0.o
	$(SLD) $(SLDFLAGS) -o $@ ../../scrt0.o $(SEG_OBJS)    $(LIBC)

###################
# obj targets
###################

$(NONSEG_OBJS): ../../mfile1 ../../../mip/manifest ../../../z8000/macdefs

cgram1.c: ../../cgram1.y
	$(YACC) ../../cgram1.y
	mv y.tab.c cgram1.c
cgram1.o: cgram1.c
	$(SCC) $(CFLAGS) -I../../ -c $(INC) cgram1.c
xdefs1.o: ../../xdefs1.c
	$(SCC) $(CFLAGS) -c $(INC) ../../xdefs1.c
scan1.o: ../../scan1.c
	$(SCC) $(CFLAGS) -c $(INC) ../../scan1.c
pftn1.o: ../../pftn1.c
	$(SCC) $(CFLAGS) -c $(INC) ../../pftn1.c
trees1.o: ../../trees1.c
	$(SCC) $(CFLAGS) -c $(INC) ../../trees1.c
optim1.o: ../../optim1.c ../../../mip/optim.2.5
	$(SCC) $(CFLAGS) -c $(INC) ../../optim1.c
code1.o: ../../code1.c
	$(SCC) $(CFLAGS) -c $(INC) ../../code1.c
local1.o: ../../local1.c
	$(SCC) $(CFLAGS) -c $(INC) ../../local1.c
comm1.o: ../../comm1.c ../../../mip/common.2.5
	$(SCC) $(CFLAGS) -c $(INC) ../../comm1.c
vinit1.o: ../../vinit1.c
	$(SCC) $(CFLAGS) -c $(INC) ../../vinit1.c
sym1.o: ../../sym1.c
	$(SCC) $(CFLAGS) -c $(INC) ../../sym1.c
sym2.o: ../../sym2.c
	$(SCC) $(CFLAGS) -c $(INC) ../../sym2.c

FORCE:

.PHONY: all install clean
