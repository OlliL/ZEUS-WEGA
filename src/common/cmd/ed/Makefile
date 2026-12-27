# ed: /bin/ed of ZEUS 3.21 (ed.nocrypt.c 1.1): ed.c of System V without its encryption, made from ed.c of Ultrix 3.1 (System V, 1.23) without
# what DEC changed, and from System III (fspec, the hooks of the encryption); -DPWB: fspec.
# ed.mk and edfun are the System III build files (not used).
#
#   make              build ./ed
#   make install PREFIX=dir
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
DEFS = -DPWB
# the system (-DWEGA, -DZEUS; ../../../Makefile): -x and X only in WEGA; ed.o depends on vdef (vdef.sh)
VDEF = -DWEGA
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o

all: ed

ed: ed.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) ed.o $(LIBC)

ed.o: ed.c vdef
	$(CC) $(CFLAGS) $(DEFS) $(VDEF) -c $(INC) ed.c

vdef: FORCE
	sh ../../../vdef.sh '$(VDEF)'

FORCE:

install: ed
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp ed $(PREFIX)/bin/ed
	$(STRIP) $(PREFIX)/bin/ed

clean:
	rm -f ed.o vdef ed

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a:
