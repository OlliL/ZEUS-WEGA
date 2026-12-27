# copydisk: copy Floppy to Floppy. Compiled with the WEGA cc, linked with the crt0.o and libc.a
# of the build.
#
#   make                       build copydisk
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects and the program
SHELL = /bin/sh

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = cc
# the libc.a and the plain crt0.o of the system (3.21), not those of the root the tools run in
LD = ld
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip

all: copydisk

copydisk.o: copydisk.c

copydisk: copydisk.o $(CRT0) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) copydisk.o $(LIBC)

install: copydisk
	sh ../../../../mkdirs.sh $(PREFIX)/bin
	cp copydisk $(PREFIX)/bin/copydisk
	$(STRIP) $(PREFIX)/bin/copydisk

clean:
	rm -f copydisk copydisk.o

/lib/libc.a /lib/crt0.o /lib/slibc.a /lib/scrt0.o:

.PHONY: all install clean
