# popt, spopt: the peephole optimizer of cc and scc, reconstructed from /lib/popt. spopt is the same source with -DSPOPT, the objects in
# seg. As ZEUS 3.21 has them (increment 210): WEGA's source with ZEUS's changes and SCCS strings (z2?.c 1.2 8/27/84), built by
# ccvz (the cparse of ZEUS; ZEUS's own cc gives the same) with ZEUS's headers, linked with the crt0.o of the libc (ZEUS's) and libc-v15.
#
#   make              build/nonseg/popt, build/seg/spopt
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
LD = ldvw
CFLAGS = -O
PREFIX = /
STRIP = strip
LIBC = ../../../../../../../old/lib/libc-v15.a
CRT0 = ../../../../../lib/libc/build/nonseg/crt0.o

NONSEG_OBJS = z20.o z21.o z22.o z23.o
SEG_OBJS = $(NONSEG_OBJS)
ALL_TARGETS = build/nonseg/popt build/seg/spopt

all: $(ALL_TARGETS)

build/nonseg/popt: FORCE
	cd build/nonseg    ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile popt

build/seg/spopt: FORCE
	cd build/seg   ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile spopt CFLAGS="$(CFLAGS) -DSPOPT"

clean:
	for d in $(ALL_TARGETS) ; do\
		dir=`expr $$d : '\(.*\)/[^/]*'`;\
		FILES="$$dir/popt $$dir/spopt";\
		for f in $(NONSEG_OBJS) $(SEG_OBJS); do FILES="$$FILES $$dir/$$f"; done;\
		rm -f $$FILES;\
	done
	rm -f crt0.o crt0.s

install: $(ALL_TARGETS)
	sh ../../../../mkdirs.sh $(PREFIX)/lib
	cp build/nonseg/popt $(PREFIX)/lib/popt
	$(STRIP) $(PREFIX)/lib/popt
	cp build/seg/spopt   $(PREFIX)/lib/spopt
	$(STRIP) $(PREFIX)/lib/spopt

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

$(NONSEG_OBJS): ../../z2.h $(SRCTOP)/common/head/stdio.h

z20.o: ../../z20.c
	$(CC) $(CFLAGS) -c $(INC) ../../z20.c
z21.o: ../../z21.c
	$(CC) $(CFLAGS) -c $(INC) ../../z21.c
z22.o: ../../z22.c
	$(CC) $(CFLAGS) -c $(INC) ../../z22.c
z23.o: ../../z23.c
	$(CC) $(CFLAGS) -c $(INC) ../../z23.c

FORCE:

.PHONY: all install clean
