# ld: the nonsegmented loader of ZEUS 3.21 (/bin/ld, E711, SCCS ld.c 1.18 05/26/84).
#
#   make link        ld, linked with the libc of the system (../../lib/libc)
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
LDBIN = ld
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip

COBJS = ld.o copyname.o printname.o symbols.o

all: ld

link: ld

ld: $(COBJS) $(LIBC)
	$(LDBIN) -i -e start $(CRT0) $(COBJS) $(LIBC) -o $@

copyname.o: copyname.c ld.h
	$(CC) $(CFLAGS) -c $(INC) copyname.c

ld.o: ld.c ld.h
	$(CC) $(CFLAGS) -c $(INC) ld.c

printname.o: printname.c ld.h
	$(CC) $(CFLAGS) -c $(INC) printname.c

symbols.o: symbols.c ld.h
	$(CC) $(CFLAGS) -c $(INC) symbols.c

install: ld
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp ld $(PREFIX)/bin/ld
	$(STRIP) $(PREFIX)/bin/ld

clean:
	rm -f copyname.o ld.o printname.o symbols.o ld

# the library of /lib is not made here
/lib/libc.a /lib/slibc.a:
