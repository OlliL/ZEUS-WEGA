# plz: the driver of PLZ/SYS (/usr/bin/plz), a program of Zilog (patched in its strings for WEGA). No source known:
# written from the binary in nplz.c (its SCCS line: /z/joseph/u/nplz.c 1.2 12/10/81). See
# compare/plz/findings.json.
# The parts of the PLZ family are in the directories below (README.md); src/cmd/Makefile makes each of them.
#
#   make                       build plz
#   make install PREFIX=dir    install below dir/usr/bin (mode 751, stripped)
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

all: plz

plz: nplz.o $(LIBC)
	$(LD) -X -e start -o $@ $(CRT0) nplz.o $(LIBC)

nplz.o: nplz.c
	$(CC) $(CFLAGS) -c $(INC) nplz.c

/lib/libc.a:

install: plz
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin
	if [ $(VARIANT) = wega ]; then rm -f $(PREFIX)/usr/bin/plz ; cp plz $(PREFIX)/usr/bin/plz ; $(STRIP) $(PREFIX)/usr/bin/plz ; chmod 751 $(PREFIX)/usr/bin/plz ; fi	# ZEUS does not have it

clean:
	rm -f plz nplz.o

.PHONY: all install clean
