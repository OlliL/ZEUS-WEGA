# popt, spopt: the peephole optimizer of cc and scc, reconstructed from /lib/popt. spopt is the same source with -DSPOPT, the objects in
# seg. Byte-identical with the originals.
#
#   make              build/nonseg/popt, build/seg/spopt
#   make install PREFIX=dir
#   make clean

SHELL = /bin/sh

CC = ccv0p
LD = ldvw
CFLAGS = -O -I../../../../../../../old/head/oldv7
PREFIX = /
STRIP = strip
LIBC = ../../../../../../../old/lib/libc-v5.a
CRT0 = /lib/crt0.o

NONSEG_OBJS = z20.o z21.o z22.o z23.o
SEG_OBJS = $(NONSEG_OBJS)
ALL_TARGETS = build/nonseg/popt build/seg/spopt

all: $(ALL_TARGETS)

build/nonseg/popt: FORCE
	cd build/nonseg    ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile popt

build/seg/spopt: FORCE
	cd build/seg   ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile spopt CFLAGS="$(CFLAGS) -DSPOPT"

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

$(NONSEG_OBJS): ../../z2.h ../../../../../../../old/head/oldv7/stdio.h

z20.o: ../../z20.c
	$(CC) $(CFLAGS) -c ../../z20.c
z21.o: ../../z21.c
	$(CC) $(CFLAGS) -c ../../z21.c
z22.o: ../../z22.c
	$(CC) $(CFLAGS) -c ../../z22.c
z23.o: ../../z23.c
	$(CC) $(CFLAGS) -c ../../z23.c

FORCE:

.PHONY: all install clean
