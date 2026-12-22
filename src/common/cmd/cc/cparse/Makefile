# cparse, scparse: pass 1 of cc and scc (PCC front end) of WEGA, reconstructed from /lib/cparse. scparse is the same source with -DSEG,
# the objects in seg. Byte-identical as installed (stripped).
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
CC = ccv0p
CAS = casvw
LD = ldvw
YACC = yacc
CFLAGS = -O -I../../../../../../../old/head/oldv7
PREFIX = /
STRIP = strip
LIBC = ../../../../../../../old/lib/libc-v7.a
CRT = ../../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =

NONSEG_OBJS = cgram1.o xdefs1.o scan1.o pftn1.o trees1.o optim1.o code1.o local1.o comm1.o vinit1.o sym1.o sym2.o
SEG_OBJS = $(NONSEG_OBJS)
ALL_TARGETS = build/nonseg/cparse build/seg/scparse

all: $(ALL_TARGETS)

build/nonseg/cparse: crt0.o FORCE
	cd build/nonseg    ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile cparse

build/seg/scparse: crt0.o FORCE
	cd build/seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scparse CFLAGS="$(CFLAGS) -DSEG"

clean:
	for d in $(ALL_TARGETS) ; do\
		dir=`expr $$d : '\(.*\)/[^/]*'`;\
		FILES="$$dir/cparse $$dir/scparse $$dir/cgram1.c";\
		for f in $(NONSEG_OBJS) $(SEG_OBJS); do FILES="$$FILES $$dir/$$f"; done;\
		rm -f $$FILES;\
	done
	rm -f crt0.o crt0.s

install: $(ALL_TARGETS)
	sh ../../../../mkdirs.sh $(PREFIX)/lib
	cp build/nonseg/cparse $(PREFIX)/lib/cparse
	$(STRIP) $(PREFIX)/lib/cparse
	cp build/seg/scparse   $(PREFIX)/lib/scparse
	$(STRIP) $(PREFIX)/lib/scparse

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

cparse: $(NONSEG_OBJS) ../../crt0.o
	$(LD) -e start -i -o $@ ../../crt0.o $(NONSEG_OBJS) $(LIBC)

scparse: $(SEG_OBJS) ../../crt0.o
	$(LD) -e start -i -o $@ ../../crt0.o $(SEG_OBJS)    $(LIBC)

###################
# obj targets
###################

$(NONSEG_OBJS): ../../mfile1 ../../../mip/manifest ../../../z8000/macdefs ../../../../../../../old/head/oldv7/stdio.h

cgram1.c: ../../cgram1.y
	$(YACC) ../../cgram1.y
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

.PHONY: all install clean
