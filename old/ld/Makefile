# ld: the nonsegmented loader of WEGA 3.1 (/bin/ld, E711, SCCS ld.c 1.18), the loader of the old version vw (increment 205;
# a copy of ../../src/common/cmd/ld of WEGA 3.1: ZEUS 3.21 has a newer ld).
#
#   make link        ld, linked with libc-v9.a
#   make vwinstall PREFIX=dir   dir/lib/vw/ld
#   make install PREFIX=dir
#   make clean

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccv1
CRT = ../../old/lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =
LDBIN = ld
CAS = cas
LIBC = ../lib/libc-v9.a
CFLAGS = -O
PREFIX = /
STRIP = strip

COBJS = ld.o copyname.o printname.o symbols.o
LINKOBJS = crt0.o $(COBJS)

all: ld

link: ld

ld: $(COBJS) $(LINKOBJS)
	$(LDBIN) -i -e start $(LINKOBJS) $(LIBC) -o $@

copyname.o: copyname.c ld.h
	$(CC) $(CFLAGS) -c $(INC) copyname.c

ld.o: ld.c ld.h
	$(CC) $(CFLAGS) -c $(INC) ld.c

printname.o: printname.c ld.h
	$(CC) $(CFLAGS) -c $(INC) printname.c

symbols.o: symbols.c ld.h
	$(CC) $(CFLAGS) -c $(INC) symbols.c

crt0.s: $(CRT)/mkcrt0.sh $(CRT)/crt0.s.in $(CRT)/crt0.list
	sh $(CRT)/mkcrt0.sh ld > $@

crt0.o: crt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0.s; fi

vwinstall: ld
	sh ../../src/mkdirs.sh $(PREFIX)/lib/vw
	cp ld $(PREFIX)/lib/vw/ld

install: ld
	sh ../../src/mkdirs.sh $(PREFIX)/bin
	cp ld $(PREFIX)/bin/ld
	$(STRIP) $(PREFIX)/bin/ld

clean:
	rm -f copyname.o crt0.o ld.o printname.o symbols.o crt0.s ld

# the library of /lib is not made here (make shipped)
/lib/libc.a /lib/slibc.a:
