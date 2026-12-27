# wega/cmd: the commands only of WEGA (increment 178; the others are in ../../common/cmd), in the V7 layout: a command with a
# single source file is a file here (its rules below), a command with several files has its own subdirectory with its own
# Makefile (BOOT0, doscopy, pburn, standalone, verify, copydisk, format, fse, uucp, learn).
#
#   make                       build everything
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects and the programs

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CAS = cas
CC  = cc
SCC = scc
LD  = ld
SLD = sld
STRIP = strip
CFLAGS = -O -DSHIPPED
PREFIX = /
SLIBC = /lib/slibc.a
SCRT0 = /lib/scrt0.o
# the libc.a and the plain crt0.o of the system (3.21), not those of the root the tools run in
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
# CRT0MODE=1: the start-up file is the one of the system (/lib/crt0.o), copied by the cp of the guest ($(RUN):
# the emulator; empty on WEGA itself); SHIP: -DSHIPPED for the rules that do not take CFLAGS
CRT0MODE = 1
SHIP = -DSHIPPED

PROGS = getud putud bcmp bd dump dumpdir restor tar gld dfilter

SUBDIRS=	doscopy BOOT0 pburn standalone verify copydisk format fse uucp learn

all: $(PROGS) subdirs

.SUFFIXES:

subdirs:
	for d in $(SUBDIRS); do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all) || exit 1 ; done

install: $(PROGS)
	sh ../../mkdirs.sh $(PREFIX)/bin $(PREFIX)/etc $(PREFIX)/usr/bin

	cp uuclear.sh $(PREFIX)/bin/uuclear ; chmod 755 $(PREFIX)/bin/uuclear
	cp bcmp  $(PREFIX)/bin/bcmp
	cp bd    $(PREFIX)/bin/bd
	cp getud $(PREFIX)/bin/getud
	cp putud $(PREFIX)/bin/putud
	cp gld      $(PREFIX)/bin/gld      ; $(STRIP) $(PREFIX)/bin/gld
	cp tar      $(PREFIX)/bin/tar      ; $(STRIP) $(PREFIX)/bin/tar

	cp dump      $(PREFIX)/etc/dump      ; $(STRIP) $(PREFIX)/etc/dump
	cp dumpdir   $(PREFIX)/etc/dumpdir   ; $(STRIP) $(PREFIX)/etc/dumpdir
	cp restor    $(PREFIX)/etc/restor    ; $(STRIP) $(PREFIX)/etc/restor
	cp UGETT1.sh      $(PREFIX)/etc/UGETT1         ; chmod 700 $(PREFIX)/etc/UGETT1
	cp mlf.sh         $(PREFIX)/etc/makelost+found ; chmod 700 $(PREFIX)/etc/makelost+found; rm -f $(PREFIX)/etc/mlf ; ln $(PREFIX)/etc/makelost+found $(PREFIX)/etc/mlf
	cp new.install.sh $(PREFIX)/etc/new.install    ; chmod 700 $(PREFIX)/etc/new.install
	cp sysgen.sh      $(PREFIX)/etc/sysgen         ; chmod 751 $(PREFIX)/etc/sysgen

	cp dfilter  $(PREFIX)/usr/bin/dfilter ; chmod  751 $(PREFIX)/usr/bin/dfilter

	for d in $(SUBDIRS) ; do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX)) || exit 1 ; done

clean:
	rm -f bcmp bd dfilter dump dumpdir getud gld putud restor tar
	rm -f bcmp.o bd.o dfilter.o dump.o dumpdir.o getud.o gld.o putud.o restor.o tar.o
	for d in $(SUBDIRS) ; do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) clean) ; done


# getud, putud, bcmp, bd: WEGA programs (no System III source), not stripped (ld -X as cc calls it: no section names in the symbol table); bcmp with separate I and D (-i)
getud.o: getud.c
	$(CC) $(SHIP) -c $(INC) getud.c
getud: getud.o $(CRT0) $(LIBC)
	$(LD) -X -e start -o $@ $(CRT0) getud.o $(LIBC)

putud.o: putud.c
	$(CC) $(SHIP) -c $(INC) putud.c
putud: putud.o $(CRT0) $(LIBC)
	$(LD) -X -e start -o $@ $(CRT0) putud.o $(LIBC)

bcmp.o: bcmp.c
	$(CC) -O $(SHIP) -c $(INC) bcmp.c
bcmp: bcmp.o $(CRT0) $(LIBC)
	$(LD) -X -i -e start -o $@ $(CRT0) bcmp.o $(LIBC)

bd.o: bd.c
	$(CC) -O $(SHIP) -c $(INC) bd.c
bd: bd.o $(CRT0) $(LIBC)
	$(LD) -X -e start -o $@ $(CRT0) bd.o $(LIBC)

dump.o: dump.c
	$(CC) $(CFLAGS) -c $(INC) dump.c
dump: dump.o $(CRT0) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) dump.o $(LIBC)

dumpdir.o: dumpdir.c
	$(CC) $(CFLAGS) -c $(INC) $@ dumpdir.c
dumpdir: dumpdir.o $(CRT0) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) dumpdir.o $(LIBC)

restor.o: restor.c
	$(CC) $(CFLAGS) -c $(INC) $@ restor.c
restor: restor.o $(CRT0) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) restor.o $(LIBC)

tar.o: tar.c
	$(CC) $(CFLAGS) -c $(INC) $@ tar.c
tar: tar.o $(CRT0) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) tar.o $(LIBC)

# gld: /bin/gld (segmented), the loader of the segmented programs, "wega 6/22/88 09:30 gld.c V1.0 (C) ZFT-KEAW" (its
# identification string; no SCCS stamp, no crt0 stamp). WEGA's own development; the source is the lld of the Akademie
# der Wissenschaften (contrib/lcc/cmd/lld.c, "string table version for P8000"; its later version, a guess), taken back: the
# default directories /lib, /usr/lib, /z/bin/lib, no file symbols (mkfsym, fsyms), fixed origins of data and bss, round
# with an int, signed counts in bwrite and bflush1, int sizes in load2td, the order of some cases. By scc
# without -O, the plain scrt0.o and slibc.a; sld -z as ps.
gld: gld.o $(SCRT0) $(SLIBC)
	$(SLD) -z -e start -o $@ $(SCRT0) gld.o $(SLIBC)

gld.o: gld.c
	$(SCC) $(SHIP) -c $(INC) gld.c


# dfilter: no source in WEGA 3.1 (the printer filter of dfilter.1): written from the binary, the names from its symbol
# table (not stripped); without -O
dfilter.o: dfilter.c
	$(CC) $(SHIP) -c $(INC) dfilter.c
dfilter: dfilter.o $(CRT0) $(LIBC)
	$(LD) -X -e start -o $@ $(CRT0) dfilter.o $(LIBC)

/lib/libc.a /lib/crt0.o /lib/slibc.a /lib/scrt0.o /usr/lib/libtermlib.a /usr/lib/libPW.a /usr/lib/libcisam.a:

.PHONY: all subdirs clean install
