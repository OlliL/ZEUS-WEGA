# wega/cmd: the commands only of WEGA (increment 178; the others are in ../../common/cmd), in the V7 layout: a command with a
# single source file is a file here (its rules below), a command with several files has its own subdirectory with its own
# Makefile (BOOT0, doscopy, pburn, standalone, verify, copydisk, format, fse, uucp, learn).
#
#   make                       build everything
#   make install PREFIX=dir    install below dir (default /)
#   make shipped               everything with the shipped cc and scc (-DSHIPPED), as ../../common/cmd
#   make clean                 remove the objects and the programs

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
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
CFLAGS = -O
PREFIX = /
SLIBC = ../../common/lib/libc/build/seg/slibc.a
SCRT0 = ../../common/lib/libc/build/seg/scrt0.o
# the libc.a and the plain crt0.o of the system (3.21), not those of the root the tools run in
LIBC_SYS = ../../common/lib/libc/build/nonseg/libc.a
CRT0_SYS = ../../common/lib/libc/build/nonseg/crt0.o
CRT = ../../common/lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o), copied by the cp of the guest ($(RUN):
# the emulator; empty on WEGA itself); SHIP: -DSHIPPED for the rules that do not take CFLAGS (empty in the byte-identical build)
CRT0MODE =
SHIP =

PROGS = getud putud bcmp bd dump dumpdir restor tar gld dfilter

SUBDIRS=	doscopy BOOT0 pburn standalone verify copydisk format fse uucp learn

all: $(PROGS) subdirs

.SUFFIXES:

SHIPFLAGS = -O -DSHIPPED
# LINTINC: the lint libraries from the headers of /usr/include.
# SHIP: -DSHIPPED for the rules that do not take CFLAGS (empty in the byte-identical build; a variable of the command
# line, so every sub-make has it)
SHIPCC = PLZ= OLDV7= NOOPT=-DSHIPPED SHIP=-DSHIPPED LINTINC= CCS=cc CRT0MODE=1 CC=cc CCV0=cc CCV0P=cc CCV1=cc \
	CCV1P=cc CCV1L=cc CCV1J=cc CCVM=cc CCVQ=cc CCVZ=cc CFLAGS="$(SHIPFLAGS)" LIBC_V1=/lib/libc.a \
	LIBC_V2=/lib/libc.a LIBC_V3=/lib/libc.a LIBC_V4=/lib/libc.a LIBC_V6=/lib/libc.a LIBC_V10=/lib/libc.a \
	LIBC_V11=/lib/libc.a LIBC_V7=/lib/libc.a LIBC_V8=/lib/libc.a LIBC_V9=/lib/libc.a LIBC_V12=/lib/libc.a \
	LIBC_V13=/lib/libc.a LIBC_V15=/lib/libc.a LIBC_V16=/lib/libc.a LIBPW=/usr/lib/libPW.a \
	LIBPW_V1=/usr/lib/libPW.a TERMLIB=/usr/lib/libtermlib.a LIBCISAM=/usr/lib/libcisam.a SLIBC=/lib/slibc.a \
	SCRT0=/lib/scrt0.o LIBC_SYS=/lib/libc.a CRT0_SYS=/lib/crt0.o

# SHIPT, shipinstall: as in ../../common/cmd/Makefile
SHIPT = all
shipped:
	$(MAKE) $(MAKEARGS) $(PROGS) $(SHIPCC) LIBC=/lib/libc.a
	for d in $(SUBDIRS) ; do \
		case $$d in \
		fse) X="CC=scc" ;; \
		*) X="" ;; \
		esac ; \
		(cd $$d ; eval $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) $(SHIPT) '$(SHIPCC)' $$X) || exit 1 ; \
	done

subdirs:
	for d in $(SUBDIRS); do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all) || exit 1 ; done

shipinstall: shipped
	$(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install SUBDIRS= PREFIX=$(PREFIX) $(SHIPCC) LIBC=/lib/libc.a
	$(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) shipped SHIPT=install PREFIX=$(PREFIX) VDEF=$(VDEF)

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
	rm -f dfilter.o dump.o dumpdir.o gld.o restor.o tar.o crt0-dfilter.o crt0-dfilter.s
	for d in $(SUBDIRS) ; do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) clean) ; done


# getud, putud, bcmp, bd (and local in remote/, fc in fse/): the name of the scratch file of the original cc is patched in at
# a fixed offset of the byte-identical build; make shipped ($(SHIP) set) has another layout, there the offset is other data
# (in bd, getud, putud the statics of malloc: the first malloc looped)
getud: getud.c
	$(CC) $(SHIP) -o $@ $(INC) getud.c
	@if [ -z "$(SHIP)" ]; then \
		echo "Patching getud with scratchfilename used in original cc (contains PID)" ; \
		dd if=getud of=getud1 bs=1 count=6975 >/dev/null 2>&1 ; \
		/bin/echo -n '524.o' >>getud1 ; \
		dd if=getud of=getud2 bs=1 skip=6980 >/dev/null 2>&1 ; \
		cat getud2 >> getud1 ; \
		mv getud1 getud ; \
		rm getud2 ; \
	fi

putud: putud.c
	$(CC) $(SHIP) -o $@ $(INC) putud.c
	@if [ -z "$(SHIP)" ]; then \
		echo "Patching putud with scratchfilename used in original cc (contains PID)" ; \
		dd if=putud of=putud1 bs=1 count=6885 >/dev/null 2>&1 ; \
		/bin/echo -n '330.o' >>putud1 ; \
		dd if=putud of=putud2 bs=1 skip=6890 >/dev/null 2>&1 ; \
		cat putud2 >> putud1 ; \
		mv putud1 putud ; \
		rm putud2 ; \
	fi

# bcmp: a WEGA program (no System III source), separate I and D (-i), not stripped: the name of its object in the symbol table
# is the scratch file of the original cc, cc.211.o (the PID)
bcmp: bcmp.c
	$(CC) -i -O $(SHIP) -o $@ $(INC) bcmp.c
	@if [ -z "$(SHIP)" ]; then \
		echo "Patching bcmp with scratchfilename used in original cc (contains PID)" ; \
		dd if=bcmp of=bcmp1 bs=1 count=6965 >/dev/null 2>&1 ; \
		/bin/echo -n '211.o' >>bcmp1 ; \
		dd if=bcmp of=bcmp2 bs=1 skip=6970 >/dev/null 2>&1 ; \
		cat bcmp2 >> bcmp1 ; \
		mv bcmp1 bcmp ; \
		rm bcmp2 ; \
	fi

# bd: a WEGA program (no System III source), not stripped: the name of its object in the symbol table is the scratch file of
# the original cc, cc.818.o (the PID)
bd: bd.c
	$(CC) -O $(SHIP) -o $@ $(INC) bd.c
	@if [ -z "$(SHIP)" ]; then \
		echo "Patching bd with scratchfilename used in original cc (contains PID)" ; \
		dd if=bd of=bd1 bs=1 count=6539 >/dev/null 2>&1 ; \
		/bin/echo -n '818.o' >>bd1 ; \
		dd if=bd of=bd2 bs=1 skip=6544 >/dev/null 2>&1 ; \
		cat bd2 >> bd1 ; \
		mv bd1 bd ; \
		rm bd2 ; \
	fi

dump.o: dump.c
	$(CC) $(CFLAGS) -c $(INC) dump.c
dump: dump.o $(CRT0_SYS) $(LIBC_SYS)
	$(LD) -e start -o $@ $(CRT0_SYS) dump.o $(LIBC_SYS)

dumpdir.o: dumpdir.c
	$(CC) $(CFLAGS) -c $(INC) $@ dumpdir.c
dumpdir: dumpdir.o $(CRT0_SYS) $(LIBC_SYS)
	$(LD) -e start -o $@ $(CRT0_SYS) dumpdir.o $(LIBC_SYS)

restor.o: restor.c
	$(CC) $(CFLAGS) -c $(INC) $@ restor.c
restor: restor.o $(CRT0_SYS) $(LIBC_SYS)
	$(LD) -e start -o $@ $(CRT0_SYS) restor.o $(LIBC_SYS)

tar.o: tar.c
	$(CC) $(CFLAGS) -c $(INC) $@ tar.c
tar: tar.o $(CRT0_SYS) $(LIBC_SYS)
	$(LD) -e start -o $@ $(CRT0_SYS) tar.o $(LIBC_SYS)

# gld: /bin/gld (segmented), the loader of the segmented programs, "wega 6/22/88 09:30 gld.c V1.0 (C) ZFT-KEAW" (its
# identification string; no SCCS stamp, no crt0 stamp). WEGA's own development; the source is the lld of the Akademie
# der Wissenschaften (contrib/lcc/cmd/lld.c, "string table version for P8000"; its later version, a guess), taken back: the
# default directories /lib, /usr/lib, /z/bin/lib, no file symbols (mkfsym, fsyms), fixed origins of data and bss, round
# with an int, signed counts in bwrite and bflush1, int sizes in load2td, the order of some cases. By the shipped scc
# without -O, the plain scrt0.o and the shipped slibc.a; sld -z as ps.
gld: gld.o $(SCRT0) $(SLIBC)
	$(SLD) -z -e start -o $@ $(SCRT0) gld.o $(SLIBC)

gld.o: gld.c
	$(SCC) $(SHIP) -c $(INC) gld.c


# dfilter: no source in WEGA 3.1 (the printer filter of dfilter.1): written from the binary, the names from its symbol
# table (not stripped); the shipped cc without -O, linked as cc -o links (ld -X: no section names of PLZ/ASM) with an
# older /lib/crt0.o (crt0.list: old; as dfilter.t/crt0.o, the name in the symbol table); the PID of the scratch file
# of the original cc (cc.1315.o) and the stamp of malloc.c of its libc.a ("WEGA2 187") are patched in, not in make shipped
dfilter: crt0-dfilter.o dfilter.c
	if [ -d dfilter.t ] ; then : ; else mkdir dfilter.t ; fi ; cp crt0-dfilter.o dfilter.t/crt0.o
	$(CC) $(SHIP) -TFdfilter.t/crt0.o -o $@ $(INC) dfilter.c
	rm -rf dfilter.t
	@if [ -z "$(SHIP)" ]; then \
		echo "Patching dfilter with scratchfilename used in original cc (contains PID) and the stamp of malloc.c" ; \
		dd if=dfilter of=dfilter1 bs=1 count=6952 >/dev/null 2>&1 ; \
		/bin/echo -n 'WEGA2 187' >>dfilter1 ; \
		dd if=dfilter of=dfilter2 bs=1 skip=6961 count=44 >/dev/null 2>&1 ; \
		cat dfilter2 >> dfilter1 ; \
		/bin/echo -n '1315.' >>dfilter1 ; \
		dd if=dfilter of=dfilter2 bs=1 skip=7010 >/dev/null 2>&1 ; \
		cat dfilter2 >> dfilter1 ; \
		mv dfilter1 dfilter ; \
		rm dfilter2 ; \
	fi
crt0-dfilter.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh dfilter > $@

crt0-dfilter.o: crt0-dfilter.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-dfilter.s; fi

/lib/libc.a /lib/crt0.o /lib/slibc.a /lib/scrt0.o /usr/lib/libtermlib.a /usr/lib/libPW.a /usr/lib/libcisam.a:

.PHONY: all shipped subdirs clean install
