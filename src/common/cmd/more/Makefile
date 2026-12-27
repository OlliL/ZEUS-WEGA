# more (link page): /bin/more, Plexus' more (Berkeley more 4.1) as WEGA changed
# it (built without -DSYS3: the sgtty branch with TIOCSETP; its own SCCS stamps; setret/longret for setjmp/longjmp; stderr
# reopened for reading; printf through xprintf; a fifo shows no percentage; execute by execl; the WEGA magic numbers);
# whoami.h of Plexus. more.c 1.15 and regex.c 1.1 of 05/28/84 (ZEUS 3.21).
# The help text of more (/usr/lib/more.help): more.mk of Plexus copies it; the file is the one of the WEGA root.
#
#   make                       build ./more
#   make install PREFIX=dir    install more and its link page below dir/bin, more.help below dir/usr/lib (the modes of
#                              the WEGA root)

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = cc
CFLAGS = -O -DSHIPPED -I.
LD = ld
STRIP = strip
PREFIX = /
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
TERMLIB = /usr/lib/libtermlib.a

all: more

more: more.o regex.o $(TERMLIB) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) more.o regex.o $(TERMLIB) $(LIBC)

more.o: more.c whoami.h
	$(CC) $(CFLAGS) -c $(INC) more.c

regex.o: regex.c
	$(CC) $(CFLAGS) -c $(INC) regex.c

install: more
	sh ../../../mkdirs.sh $(PREFIX)/bin $(PREFIX)/usr/lib
	rm -f $(PREFIX)/bin/more $(PREFIX)/bin/page
	cp more $(PREFIX)/bin/more ; $(STRIP) $(PREFIX)/bin/more ; ln $(PREFIX)/bin/more $(PREFIX)/bin/page
	rm -f $(PREFIX)/usr/lib/more.help ; sh ../../etc/sys.sh $(VARIANT) < more.help > $(PREFIX)/usr/lib/more.help ; chmod 444 $(PREFIX)/usr/lib/more.help

clean:
	rm -f more.o regex.o more

.PHONY: all install clean

/lib/libc.a /usr/lib/libtermlib.a:
