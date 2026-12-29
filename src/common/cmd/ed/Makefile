# ed: /bin/ed of ZEUS 3.21 (ed.nocrypt.c 1.1): ed.c of System V without its encryption, made from ed.c of Ultrix 3.1 (System V, 1.23) without
# what DEC changed, and from System III (fspec, the hooks of the encryption); ccvz -DPWB (fspec), the libc of the system.
# DEFS stays in a shipped build. ed.mk and edfun are the System III build files (not used).
#
#   make              build ./ed
#   make install PREFIX=dir
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccvz
CAS = casvw
LD = ldvw
CFLAGS = -O
DEFS = -DPWB
# the system (-DWEGA, -DZEUS; ../../../Makefile): -x and X only in WEGA; ed.o depends on vdef (vdef.sh)
VDEF = -DWEGA
PREFIX = /
STRIP = strip
LIBC = ../../lib/libc/build/nonseg/libc.a
CRT = ../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =

all: ed

ed: crt0.o ed.o $(LIBC)
	$(LD) -e start -o $@ crt0.o ed.o $(LIBC)

crt0.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh ed > $@

crt0.o: crt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0.s; fi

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
	rm -f crt0.o ed.o crt0.s vdef ed

.PHONY: all install clean

# the library of /lib is not made here (the shipped build)
/lib/libc.a:
