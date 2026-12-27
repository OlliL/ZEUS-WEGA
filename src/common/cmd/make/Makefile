# make: /bin/make from System III's make (usr/src/cmd/make) with WEGA's changes (zeusrules.c), separate
# I and D (-i) as make.mk.
#
#   make              build ./make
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
YACC = yacc
CFLAGS = -O -DSHIPPED
IFLAG = -i
PREFIX = /
STRIP = strip
# the libc of the system
LIBC = /lib/libc.a
CRT = ../../lib/libc/nonseg/crt
# CRT0MODE=1: the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE = 1
RULES = zeusrules

OBJECTS = main.o doname.o misc.o files.o $(RULES).o dosys.o gram.o dyndep.o prtmem.o

all: make

make: crt0.o $(OBJECTS)
	$(LD) $(IFLAG) -e start -o $@ crt0.o $(OBJECTS) $(LIBC)

crt0.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh make > $@

crt0.o: crt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0.s; fi

gram.c: gram.y
	$(YACC) gram.y ; mv y.tab.c gram.c

$(OBJECTS): defs

.c.o:
	$(CC) $(CFLAGS) -c $(INC) $<

install: make
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp make $(PREFIX)/bin/make
	$(STRIP) $(PREFIX)/bin/make

clean:
	rm -f crt0.o doname.o dosys.o dyndep.o files.o gram.o main.o misc.o prtmem.o zeusrules.o crt0.s gram.c make

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a:
