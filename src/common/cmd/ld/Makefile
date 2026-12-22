# ld: the nonsegmented loader of ZEUS 3.21 (/bin/ld, E711, SCCS ld.c 1.18 05/26/84), byte-identical.
#
#   make link        ld, linked with the libc of the system (../../lib/libc)
#   make install PREFIX=dir
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccvm
CRT = ../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =
LDBIN = ldvw
CAS = casvw
LIBC = ../../lib/libc/build/nonseg/libc.a
CFLAGS = -O
PREFIX = /
STRIP = strip

COBJS = ld.o copyname.o printname.o symbols.o
LINKOBJS = crt0.o $(COBJS)

all: ld

link: ld

ld: $(COBJS) $(LINKOBJS) $(LIBC)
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

install: ld
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp ld $(PREFIX)/bin/ld
	$(STRIP) $(PREFIX)/bin/ld

clean:
	rm -f copyname.o crt0.o ld.o printname.o symbols.o crt0.s ld

# the library of /lib is not made here (make shipped)
/lib/libc.a /lib/slibc.a:
