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
# the libc of the system
LIBCS = /lib/libc.a
LD = ld
CFLAGS = -O
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o

all: SEND LOAD

SEND: SEND.o getch.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) SEND.o getch.o $(LIBC)

LOAD: LOAD.o $(LIBCS)
	$(LD) -e start -o $@ $(CRT0) LOAD.o $(LIBCS)

SEND.o: SEND.c
	$(CC) $(CFLAGS) -c $(INC) SEND.c

getch.o: getch.c
	$(CC) $(CFLAGS) -c $(INC) getch.c

LOAD.o: LOAD.c vdef
	$(CC) -O $(VDEF) -c $(INC) LOAD.c

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin
	rm -f $(PREFIX)/usr/bin/SEND ; cp SEND $(PREFIX)/usr/bin/SEND ; $(STRIP) $(PREFIX)/usr/bin/SEND ; chmod 751 $(PREFIX)/usr/bin/SEND
	rm -f $(PREFIX)/usr/bin/U8SEND ; ln $(PREFIX)/usr/bin/SEND $(PREFIX)/usr/bin/U8SEND
	rm -f $(PREFIX)/usr/bin/LOAD ; cp LOAD $(PREFIX)/usr/bin/LOAD ; $(STRIP) $(PREFIX)/usr/bin/LOAD ; chmod 751 $(PREFIX)/usr/bin/LOAD

clean:
	rm -f SEND SEND.o getch.o LOAD LOAD.o vdef

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a:

vdef: FORCE
	sh ../../../vdef.sh '$(VDEF)'

FORCE:
