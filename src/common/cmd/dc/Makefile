# dc: /bin/dc. dc.h as in System III.
#
#   make              build ./dc
#   make install PREFIX=dir
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = cc
CAS = cas
LD = ld
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT = ../../lib/libc/nonseg/crt
# CRT0MODE=1: the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE = 1

all: dc

dc: crt0.o dc1.o dc2.o $(LIBC)
	$(LD) -e start -o $@ crt0.o dc1.o dc2.o $(LIBC)

crt0.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh dc > $@

crt0.o: crt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0.s; fi

dc1.o: dc1.c
	$(CC) $(CFLAGS) -c $(INC) dc1.c

dc2.o: dc2.c
	$(CC) $(CFLAGS) -c $(INC) dc2.c

dc1.o dc2.o: dc.h

install: dc
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp dc $(PREFIX)/bin/dc
	$(STRIP) $(PREFIX)/bin/dc

clean:
	rm -f crt0.o dc1.o dc2.o crt0.s dc

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a /lib/slibc.a:
