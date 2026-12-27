# uimage: zobj (t.out of plzcg) to an a.out object (/usr/bin/uimage), a program of Zilog (ZEUS 3.21, patched in its
# strings for WEGA). No source known: written from the binary in ztoc.1.c (the name of its SCCS line, 1.5 11/09/81).
# See
# compare/uimage/findings.json.
#
#   make                       build uimage
#   make install PREFIX=dir    install below dir/usr/bin (mode 751, stripped)
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../../..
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

all: uimage

uimage: ztoc.1.o $(LIBC)
	$(LD) -X -e start -o $@ $(CRT0) ztoc.1.o $(LIBC)

ztoc.1.o: ztoc.1.c
	$(CC) $(CFLAGS) -c $(INC) ztoc.1.c

/lib/libc.a:

install: uimage
	sh ../../../../mkdirs.sh $(PREFIX)/usr/bin
	rm -f $(PREFIX)/usr/bin/uimage ; cp uimage $(PREFIX)/usr/bin/uimage ; $(STRIP) $(PREFIX)/usr/bin/uimage ; chmod 751 $(PREFIX)/usr/bin/uimage

clean:
	rm -f uimage ztoc.1.o

.PHONY: all install clean
