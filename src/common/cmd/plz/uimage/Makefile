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
CAS = cas
LD = ld
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT = ../../../lib/libc/nonseg/crt
# CRT0MODE=1: the start-up file is the one of the system (/lib/crt0.o), copied by the cp of the guest
CRT0MODE = 1

all: uimage

uimage: crt0-uimage.o ztoc.1.o $(LIBC)
	$(LD) -X -e start -o $@ crt0-uimage.o ztoc.1.o $(LIBC)

ztoc.1.o: ztoc.1.c
	$(CC) $(CFLAGS) -c $(INC) ztoc.1.c

crt0-uimage.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh uimage > $@

crt0-uimage.o: crt0-uimage.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-uimage.s; fi

/lib/libc.a:

install: uimage
	sh ../../../../mkdirs.sh $(PREFIX)/usr/bin
	rm -f $(PREFIX)/usr/bin/uimage ; cp uimage $(PREFIX)/usr/bin/uimage ; $(STRIP) $(PREFIX)/usr/bin/uimage ; chmod 751 $(PREFIX)/usr/bin/uimage

clean:
	rm -f uimage ztoc.1.o crt0-uimage.s crt0-uimage.o

.PHONY: all install clean
