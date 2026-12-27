# comm.d: the WEGA-Kommunikationspaket (WEGA-Dienstprogramme A, ch. 4 "COMM"): transfer between WEGA and an in-circuit
# emulator over V.24 in the standard T format. LOAD (an s.out file into the emulator) and SEND (the memory of the U8000
# emulator as an s.out file, send.1); U8SEND of the book (the U881/882 emulator) is not in WEGA 3.1. Both are binaries
# of Zilog (ZEUS 3.21 has them with "Zilog Inc" in the SCCS lines; WEGA patched those lines).
# LOAD: no source anywhere: written from the binary. LOAD.c 1.3 11/18/83 (blanked in WEGA).
# SEND: no source in WEGA 3.1, System III, Plexus or the unix-history-archive: written from the binary. SEND.c 1.2
# 07/23/82 and a second module without an SCCS line (getch.c, the name a guess: getch and the two buffers lie behind the
# strings of SEND.c).
#
#   make              build ./SEND and ./LOAD
#   make install PREFIX=dir    install below dir/ (the modes of the WEGA root)
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

# the system (-DWEGA, -DZEUS; ../Makefile) for a source that differs by it: its object depends on vdef (vdef.sh)
VDEF = -DWEGA
SHELL = /bin/sh

CC = cc
SHIP = -DSHIPPED
# the libc of the system
LIBCS = /lib/libc.a
CAS = cas
LD = ld
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT = ../../lib/libc/nonseg/crt
# CRT0MODE=1: the start-up file is the one of the system (/lib/crt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE = 1

all: SEND LOAD

SEND: crt0-SEND.o SEND.o getch.o $(LIBC)
	$(LD) -e start -o $@ crt0-SEND.o SEND.o getch.o $(LIBC)

LOAD: crt0-LOAD.o LOAD.o $(LIBCS)
	$(LD) -e start -o $@ crt0-LOAD.o LOAD.o $(LIBCS)
	@if [ -z "$(SHIP)" ]; then \
		echo "Patching LOAD: the sccsid of malloc.c as in the original of ZEUS (the old libc has the string of WEGA)" ; \
		dd if=LOAD of=LOAD1 bs=1 count=8055 >/dev/null 2>&1 ; \
		/bin/echo -n '3.3  09/12/83 10:32:30 - Zilog Inc' >>LOAD1 ; \
		dd if=LOAD of=LOAD2 bs=1 skip=8089 >/dev/null 2>&1 ; \
		cat LOAD2 >> LOAD1 ; \
		mv LOAD1 LOAD ; \
		rm LOAD2 ; \
	fi

crt0-SEND.s crt0-LOAD.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh `echo $@ | sed -e 's/^crt0-//' -e 's/\.s$$//'` > $@

crt0-SEND.o crt0-LOAD.o: crt0-SEND.s crt0-LOAD.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ `echo $@ | sed -e 's/\.o$$/.s/'`; fi

SEND.o: SEND.c
	$(CC) $(CFLAGS) -c $(INC) SEND.c

getch.o: getch.c
	$(CC) $(CFLAGS) -c $(INC) getch.c

LOAD.o: LOAD.c vdef
	$(CC) -O $(VDEF) $(SHIP) -c $(INC) LOAD.c

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin
	rm -f $(PREFIX)/usr/bin/SEND ; cp SEND $(PREFIX)/usr/bin/SEND ; $(STRIP) $(PREFIX)/usr/bin/SEND ; chmod 751 $(PREFIX)/usr/bin/SEND
	rm -f $(PREFIX)/usr/bin/LOAD ; cp LOAD $(PREFIX)/usr/bin/LOAD ; $(STRIP) $(PREFIX)/usr/bin/LOAD ; chmod 751 $(PREFIX)/usr/bin/LOAD

clean:
	rm -f SEND SEND.o getch.o LOAD LOAD.o LOAD1 LOAD2 crt0-SEND.s crt0-SEND.o crt0-LOAD.s crt0-LOAD.o

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a:

vdef: FORCE
	sh ../../../vdef.sh '$(VDEF)'

FORCE:
