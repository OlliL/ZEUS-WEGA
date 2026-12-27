# screen: the full screen programs vnews and vls (vnews.c, vls.c 1.2 07/26/82) and their help texts (/usr/lib/screen/vlshelp,
# vnewshelp: the files of the WEGA root; no source in System III, Plexus or 4.4BSD).
# vnews, vls: no source known: written from the binaries (vnews: the parts of news.c of System III as there); with
# libscreen, libcurses and libtermlib; stripped.
#
#   make                       build vnews and vls
#   make install PREFIX=dir    install dir/usr/bin/vnews, vls (751) and below dir/usr/lib/screen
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
SHIP = -DSHIPPED
LD = ld
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
LIBSCREEN = /usr/lib/libscreen.a
LIBCURSES = /usr/lib/libcurses.a
TERMLIB = /usr/lib/libtermlib.a
CRT = ../../lib/libc/nonseg/crt
# CRT0MODE=1: the start-up file is the one of the system (/lib/crt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE = 1

all: vnews vls

vnews: crt0-vnews.o vnews.o $(LIBSCREEN) $(LIBCURSES) $(TERMLIB) $(LIBC)
	$(LD) -e start -o $@ crt0-vnews.o vnews.o $(LIBSCREEN) $(LIBCURSES) $(TERMLIB) $(LIBC)
	$(STRIP) $@

crt0-vnews.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh vnews > $@

crt0-vnews.o: crt0-vnews.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-vnews.s; fi

vnews.o: vnews.c
	$(CC) $(CFLAGS) -c $(INC) vnews.c

vls: crt0-vls.o vls.o $(LIBSCREEN) $(LIBCURSES) $(TERMLIB) $(LIBC)
	$(LD) -e start -o $@ crt0-vls.o vls.o $(LIBSCREEN) $(LIBCURSES) $(TERMLIB) $(LIBC)
	$(STRIP) $@

crt0-vls.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh vls > $@

crt0-vls.o: crt0-vls.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-vls.s; fi

vls.o: vls.c
	$(CC) $(CFLAGS) -c $(INC) vls.c

/lib/libc.a /usr/lib/libscreen.a /usr/lib/libcurses.a /usr/lib/libtermlib.a:

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin $(PREFIX)/usr/lib/screen
	rm -f $(PREFIX)/usr/bin/vnews ; cp vnews $(PREFIX)/usr/bin/vnews ; chmod 751 $(PREFIX)/usr/bin/vnews
	rm -f $(PREFIX)/usr/bin/vls ; cp vls $(PREFIX)/usr/bin/vls ; chmod 751 $(PREFIX)/usr/bin/vls
	cp vlshelp $(PREFIX)/usr/lib/screen/vlshelp ; chmod 644 $(PREFIX)/usr/lib/screen/vlshelp
	cp vnewshelp $(PREFIX)/usr/lib/screen/vnewshelp ; chmod 644 $(PREFIX)/usr/lib/screen/vnewshelp

clean:
	rm -f vnews vnews.o crt0-vnews.s crt0-vnews.o vls vls.o crt0-vls.s crt0-vls.o

.PHONY: all install clean
