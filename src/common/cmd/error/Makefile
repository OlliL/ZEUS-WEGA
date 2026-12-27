# error: /usr/bin/error from the error of 4BSD (System III has none; WEGA's has the SCCS lines of the six files of
# 02/04/83), the WEGA sccsids in place of the Berkeley ones. The files are linked in the order of
# their names (the SCCS strings of the data). WEGA's own: richieccom of 4.1cBSD behind ccom, unquote in eaterrors.
#
#   make              build ./error
#   make install PREFIX=dir    install below dir/ (the modes of the WEGA root)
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
OBJS = errorfilter.o errorinput.o errormain.o errorpi.o errorsubr.o errortouch.o

all: error

error: $(OBJS) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) $(OBJS) $(LIBC)

$(OBJS): error.h

.c.o:
	$(CC) $(CFLAGS) -c $(INC) $<

install: error
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin
	rm -f $(PREFIX)/usr/bin/error ; cp error $(PREFIX)/usr/bin/error ; $(STRIP) $(PREFIX)/usr/bin/error ; chmod 751 $(PREFIX)/usr/bin/error

clean:
	rm -f error $(OBJS)

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a /lib/slibc.a:
