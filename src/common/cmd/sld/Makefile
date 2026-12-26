# sld: the segmented loader of ZEUS 3.21, byte-identical with /bin/sld.
#
#   make link        sld, linked with the slibc.a of ZEUS 3.21 (old/lib/slibc-v16.a)
#   (sldo, the old sld of the old compilers, is in ../../../../old/sld)
#   make install PREFIX=dir
#   make clean

# the make rules (.c.o) and $(CC): the shipped cc of WEGA 3.1 (vw, increment 205)
# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = ccvw
SHELL = /bin/sh

SCC = sccvw
CRT = ../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =
LDBIN = sldvw
CAS = casvw
LIBC = ../../../../old/lib/slibc-v16.a
CFLAGS = -O
PREFIX = /
STRIP = strip

COBJS = copyname.o dump.o ext.o ld.o ldm.o printname.o swap.o symbols.o
LINKOBJS = scrt0.o $(COBJS)

all: sld

link: sld

sld: $(LINKOBJS) $(LIBC)
	$(LDBIN) -i -z -e start $(LINKOBJS) $(LIBC) -o $@

install: sld
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp sld $(PREFIX)/bin/sld
	$(STRIP) $(PREFIX)/bin/sld

copyname.o: copyname.c ld.h
	$(SCC) $(CFLAGS) -c $(INC) copyname.c

dump.o: dump.c ld.h
	$(SCC) $(CFLAGS) -c $(INC) dump.c

ext.o: ext.c ld.h
	$(SCC) $(CFLAGS) -c $(INC) ext.c

ld.o: ld.c ld.h
	$(SCC) $(CFLAGS) -c $(INC) ld.c

ldm.o: ldm.c ld.h
	$(SCC) $(CFLAGS) -c $(INC) ldm.c

printname.o: printname.c ld.h
	$(SCC) $(CFLAGS) -c $(INC) printname.c

swap.o: swap.c ld.h
	$(SCC) $(CFLAGS) -c $(INC) swap.c

symbols.o: symbols.c ld.h
	$(SCC) $(CFLAGS) -c $(INC) symbols.c

scrt0.s: $(CRT)/mkcrt0.sh $(CRT)/scrt0.s.in $(CRT)/crt0.list
	sh $(CRT)/mkcrt0.sh sld > $@

scrt0.o: scrt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/scrt0.o $@; else $(CAS) -u -o $@ scrt0.s; fi

clean:
	rm -f copyname.o dump.o ext.o ld.o ldm.o printname.o scrt0.o swap.o symbols.o scrt0.s sld

# the library of /lib is not made here (make shipped)
/lib/libc.a /lib/slibc.a:
