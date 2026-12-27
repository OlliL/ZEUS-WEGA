# zmenu: the menu system of WEGA (mkmenu(1): "UEBERBLICK UEBER DAS MENUESYSTEM"): mkmenu (a csh script that makes a menu
# file), zmenu (the menu driver) and zmprint (the documentation of a menu); the formats in dotmenu(5) and menupath(5).
# zmenu: no source known (no SCCS lines): written from the binary; split I/D,
# with libcurses and libtermlib; linked as cc links (-X), with the symbol table.
#
#   make                       build the programs
#   make install PREFIX=dir    install below dir/usr/bin (the modes of the WEGA root)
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
LIBCURSES = /usr/lib/libcurses.a
TERMLIB = /usr/lib/libtermlib.a

all: zmenu zmprint

# linked as cc links (-X) with the start-up file as crt0.o (its name is in the symbol table)
zmenu: zmenu.o $(LIBCURSES) $(TERMLIB) $(LIBC)
	$(LD) -X -i -e start -o $@ $(CRT0) zmenu.o $(LIBCURSES) $(TERMLIB) $(LIBC)

# zmprint: as zmenu, without curses
zmprint: zmprint.o $(LIBC)
	$(LD) -X -i -e start -o $@ $(CRT0) zmprint.o $(LIBC)

zmprint.o: zmprint.c
	$(CC) $(CFLAGS) -c $(INC) zmprint.c

zmenu.o: zmenu.c
	$(CC) $(CFLAGS) -c $(INC) zmenu.c

/lib/libc.a /usr/lib/libcurses.a /usr/lib/libtermlib.a:

install: zmenu zmprint
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin
	rm -f $(PREFIX)/usr/bin/zmenu ; cp zmenu $(PREFIX)/usr/bin/zmenu ; chmod 751 $(PREFIX)/usr/bin/zmenu
	rm -f $(PREFIX)/usr/bin/zmprint ; cp zmprint $(PREFIX)/usr/bin/zmprint ; chmod 751 $(PREFIX)/usr/bin/zmprint
	rm -f $(PREFIX)/usr/bin/mkmenu ; cp mkmenu.sh $(PREFIX)/usr/bin/mkmenu ; chmod 755 $(PREFIX)/usr/bin/mkmenu

clean:
	rm -f zmenu zmenu.o zmprint zmprint.o

.PHONY: all install clean
