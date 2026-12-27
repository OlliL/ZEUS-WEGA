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
LD = ld
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o

all: dc

dc: dc1.o dc2.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) dc1.o dc2.o $(LIBC)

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
	rm -f dc1.o dc2.o dc

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a /lib/slibc.a:
