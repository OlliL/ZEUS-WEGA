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
CAS = cas
LD = ld
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT = ../../lib/libc/nonseg/crt
# CRT0MODE=1: the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE = 1
OBJS = errorfilter.o errorinput.o errormain.o errorpi.o errorsubr.o errortouch.o

all: error

error: crt0.o $(OBJS) $(LIBC)
	$(LD) -e start -o $@ crt0.o $(OBJS) $(LIBC)

crt0.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh error > $@

crt0.o: crt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0.s; fi

$(OBJS): error.h

.c.o:
	$(CC) $(CFLAGS) -c $(INC) $<

install: error
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin
	rm -f $(PREFIX)/usr/bin/error ; cp error $(PREFIX)/usr/bin/error ; $(STRIP) $(PREFIX)/usr/bin/error ; chmod 751 $(PREFIX)/usr/bin/error

clean:
	rm -f error $(OBJS) crt0.s crt0.o

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a /lib/slibc.a:
