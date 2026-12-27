# cref: the cross reference of System III (usr/src/cmd/cref). So far the three tables of /usr/lib/cref that the WEGA root has, made the way
# System III makes them: ctab by mtab from ctable, cign by mign from csym, eign is a copy of esym (System III makes atab, etab and aign
# as well, and links /usr/lib/eign: the WEGA root has neither). mtab and mign are programs of the WEGA system that make runs itself
# (RUN: "wrun" under the emulator, empty on WEGA). Programs: upost, crpost (07/26/82: System III's upost.c, crpost.c with the WEGA sccsid and two source forms);
# cref (11/18/83: dr.c, put.c, acts.c).
#
#   make install PREFIX=dir    install the tables below dir/usr/lib/cref

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh
SHIP = -DSHIPPED

CC = cc
LD = ld
STRIP = strip
CFLAGS = -O -DSHIPPED
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
# the libc of the system
PREFIX = /

all: ctab cign eign upost crpost cref

upost: upost.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) upost.o $(LIBC)

upost.o: upost.c
	$(CC) $(CFLAGS) -c $(INC) upost.c

crpost: crpost.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) crpost.o $(LIBC)

crpost.o: crpost.c
	$(CC) $(CFLAGS) -c $(INC) crpost.c

# the library of the system
/lib/libc.a:

mtab: mtab.c econs.h
	$(CC) $(SHIP) $(INC) mtab.c -o mtab
mign: mign.c mcons.h
	$(CC) $(SHIP) $(INC) mign.c -o mign

ctab: mtab ctable
	$(RUN) ./mtab ctable ctab
cign: mign csym
	$(RUN) ./mign csym cign
eign: esym
	cp esym eign

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib/cref
	cp cign $(PREFIX)/usr/lib/cref/cign ; chmod 664 $(PREFIX)/usr/lib/cref/cign
	cp ctab $(PREFIX)/usr/lib/cref/ctab ; chmod 664 $(PREFIX)/usr/lib/cref/ctab
	cp eign $(PREFIX)/usr/lib/cref/eign ; chmod 644 $(PREFIX)/usr/lib/cref/eign
	rm -f $(PREFIX)/usr/lib/cref/upost ; cp upost $(PREFIX)/usr/lib/cref/upost ; $(STRIP) $(PREFIX)/usr/lib/cref/upost ; chmod 751 $(PREFIX)/usr/lib/cref/upost
	rm -f $(PREFIX)/usr/lib/cref/crpost ; cp crpost $(PREFIX)/usr/lib/cref/crpost ; $(STRIP) $(PREFIX)/usr/lib/cref/crpost ; chmod 751 $(PREFIX)/usr/lib/cref/crpost

	sh ../../../mkdirs.sh $(PREFIX)/usr/bin
	cp cref $(PREFIX)/usr/bin/cref ; $(STRIP) $(PREFIX)/usr/bin/cref ; chmod 751 $(PREFIX)/usr/bin/cref

# cref (11/18/83): dr.c, put.c, acts.c of System III with the WEGA changes
cref: dr.o put.o acts.o
	$(LD) -e start -o $@ $(CRT0) dr.o put.o acts.o $(LIBC)

dr.o: dr.c ccmn.h mcons.h
	$(CC) $(CFLAGS) -c $(INC) dr.c

put.o: put.c ccmn.h
	$(CC) $(CFLAGS) -c $(INC) put.c

acts.o: acts.c ccmn.h mcons.h
	$(CC) $(CFLAGS) -c $(INC) acts.c

clean:
	rm -f mtab mign ctab cign eign upost crpost cref acts.o crpost.o dr.o put.o upost.o

.PHONY: all install clean
