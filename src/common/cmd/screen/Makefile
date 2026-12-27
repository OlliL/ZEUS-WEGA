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
LD = ld
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
LIBSCREEN = /usr/lib/libscreen.a
LIBCURSES = /usr/lib/libcurses.a
TERMLIB = /usr/lib/libtermlib.a

all: vnews vls

vnews: vnews.o $(LIBSCREEN) $(LIBCURSES) $(TERMLIB) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) vnews.o $(LIBSCREEN) $(LIBCURSES) $(TERMLIB) $(LIBC)
	$(STRIP) $@

vnews.o: vnews.c
	$(CC) $(CFLAGS) -c $(INC) vnews.c

vls: vls.o $(LIBSCREEN) $(LIBCURSES) $(TERMLIB) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) vls.o $(LIBSCREEN) $(LIBCURSES) $(TERMLIB) $(LIBC)
	$(STRIP) $@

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
	rm -f vnews vnews.o vls vls.o

.PHONY: all install clean
