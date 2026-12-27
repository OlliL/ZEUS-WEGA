# zeus/cmd: the commands of ZEUS 3.21 that are not for WEGA too: dump, dumpdir, restor, tar (WEGA keeps its own, ../../wega/cmd), crash (the tables of
# the kernel of ZEUS), icp (its ICP 8/02), sysgen (its kernel; WEGA has a script), frec, volcopy (tapes), the scripts for the disks and tapes of the S8000 (makenewfs, mkmt, package, reservrc, voldump), reserv (its tape drives),
# mktape, model, wbz (its tape units, its CPU board, block 0 of its disks);
# all others are in ../../common/cmd, also those WEGA 3.1 did not have (owner 2026-12-24).
# A command with a single source file is a file here, as there.
#
#   make                       build everything
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects and the programs

SHELL = /bin/sh

include ../../common/cmd/Make.vars

# the headers of src, never those of the system that builds (increment 210)
VARIANT = zeus
SRCTOP = ../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
VDEF = -DZEUS
# the libc of the system and the start-up files, seen from here
LIBC = /lib/libc.a
SLIBC = /lib/slibc.a
SCC = scc
AS = as
CRT = ../../common/lib/libc/nonseg/crt

PROGS = dump frec mktape model reserv restor sysgen tar volcopy wbz
SUBDIRS = BOOT0 crash icp learn standalone

all: $(PROGS)
	for d in $(SUBDIRS) ; do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all) || exit 1 ; done

.SUFFIXES:

# tar: tar.c 2.9 of 05/28/84, System III with the changes of Zilog
tar.o: tar.c
	$(CC) $(CFLAGS) -c $(INC) tar.c

tar: crt0-tar.o tar.o $(LIBC)
	$(LD) -e start -o $@ crt0-tar.o tar.o $(LIBC)

# dump: dump.c 2.11 of 06/16/84; restor: restor.c 2.9 of 08/23/84: System III (Plexus) with the changes of Zilog (a static without a
# value lies in the bss), separate instruction and data space
dump.o: dump.c
	$(CC) $(CFLAGS) -c $(INC) dump.c

dump: crt0-dump.o dump.o $(LIBC)
	$(LD) -i -e start -o $@ crt0-dump.o dump.o $(LIBC)

restor.o: restor.c
	$(CC) $(CFLAGS) -c $(INC) restor.c

restor: crt0-restor.o restor.o $(LIBC)
	$(LD) -i -e start -o $@ crt0-restor.o restor.o $(LIBC)

# frec: frec.c 1.3 of 08/13/84, System V with the cartridge tapes of Zilog and the option -l, ld -i
frec.o: frec.c
	$(CC) $(CFLAGS) -c $(INC) frec.c

frec: crt0-frec.o frec.o $(LIBC)
	$(LD) -i -e start -o $@ crt0-frec.o frec.o $(LIBC)

# reserv (taper is a link): no source known, written from the binary (1.12 05/27/84)
reserv.o: reserv.c
	$(CC) $(CFLAGS) -c $(INC) reserv.c

reserv: crt0-reserv.o reserv.o $(LIBC)
	$(LD) -e start -o $@ crt0-reserv.o reserv.o $(LIBC)

# mktape (1.4 05/28/84), model (1.3 08/21/84), wbz (4.7 08/21/84): no source known, written from the binaries
mktape.o: mktape.c
	$(CC) $(CFLAGS) -c $(INC) mktape.c

mktape: crt0-mktape.o mktape.o $(LIBC)
	$(LD) -e start -o $@ crt0-mktape.o mktape.o $(LIBC)

model.o: model.c
	$(CC) $(CFLAGS) -c $(INC) model.c

model: crt0-model.o model.o $(LIBC)
	$(LD) -e start -o $@ crt0-model.o model.o $(LIBC)

# sysgen: sysgen.c 4.16 of 08/20/84 (WEGA has a script of its own, ../../wega): no source known, written from the binary
sysgen.o: sysgen.c
	$(CC) $(CFLAGS) -c $(INC) sysgen.c

sysgen: crt0-sysgen.o sysgen.o $(LIBC)
	$(LD) -e start -o $@ crt0-sysgen.o sysgen.o $(LIBC)

wbz.o: wbz.c
	$(CC) $(CFLAGS) -c $(INC) wbz.c

wbz: crt0-wbz.o wbz.o $(LIBC)
	$(LD) -e start -o $@ crt0-wbz.o wbz.o $(LIBC)

# volcopy: volcopy.c 1.9 of 08/22/84, System V with the tapes of Zilog, the start-up file from its
# PLZ source. Not stripped in ZEUS 3.21: the names of the objects stand in the symbols
volcopy.o: volcopy.c
	$(SCC) $(CFLAGS) -c $(INC) volcopy.c

sread.o: sread.s
	$(CAS) -u -o $@ sread.s

swrite.o: swrite.s
	$(CAS) -u -o $@ swrite.s

volcopy: scrt0.o volcopy.o sread.o swrite.o $(SLIBC)
	$(SLD) -i -z -e start -o $@ scrt0.o volcopy.o sread.o swrite.o $(SLIBC)

scrt0.o: scrt0vc.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/scrt0.o $@; else $(AS) -o $@ scrt0vc.s; fi

crt0-dump.s crt0-frec.s crt0-mktape.s crt0-model.s crt0-reserv.s crt0-restor.s crt0-sysgen.s crt0-tar.s crt0-wbz.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh `expr $@ : 'crt0-\(.*\).s'` > $@

crt0-dump.o: crt0-dump.s
crt0-restor.o: crt0-restor.s
crt0-tar.o: crt0-tar.s
crt0-frec.o: crt0-frec.s
crt0-reserv.o: crt0-reserv.s
crt0-mktape.o: crt0-mktape.s
crt0-model.o: crt0-model.s
crt0-sysgen.o: crt0-sysgen.s
crt0-wbz.o: crt0-wbz.s

crt0-dump.o crt0-frec.o crt0-mktape.o crt0-model.o crt0-reserv.o crt0-restor.o crt0-sysgen.o crt0-tar.o crt0-wbz.o:
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ `echo $@ | sed -e 's/\.o$$/.s/'`; fi

/lib/libc.a /lib/slibc.a /lib/scrt0.o:

# what is on the installation tape only (host/release/zeus-images.sh)
tape:
	cd BOOT0 ; $(MAKE) tape TAPE=$(TAPE)
	cd standalone ; $(MAKE) tape TAPE=$(TAPE)

install: $(PROGS)
	sh ../../mkdirs.sh $(PREFIX)/bin $(PREFIX)/etc $(PREFIX)/usr/bin $(PREFIX)/usr/pub
	cp tar        $(PREFIX)/bin/tar     ; $(STRIP) $(PREFIX)/bin/tar ; chmod 755 $(PREFIX)/bin/tar
	cp volcopy    $(PREFIX)/etc/volcopy ; chmod 755 $(PREFIX)/etc/volcopy
	cp dump       $(PREFIX)/etc/dump    ; $(STRIP) $(PREFIX)/etc/dump ; chmod 750 $(PREFIX)/etc/dump
	cp dumpdir.sh $(PREFIX)/etc/dumpdir ; chmod 4751 $(PREFIX)/etc/dumpdir
	cp frec       $(PREFIX)/etc/frec    ; $(STRIP) $(PREFIX)/etc/frec ; chmod 750 $(PREFIX)/etc/frec
	cp restor     $(PREFIX)/etc/restor  ; $(STRIP) $(PREFIX)/etc/restor ; chmod 750 $(PREFIX)/etc/restor
	cp reserv     $(PREFIX)/usr/bin/reserv ; $(STRIP) $(PREFIX)/usr/bin/reserv ; chmod 4751 $(PREFIX)/usr/bin/reserv ; rm -f $(PREFIX)/usr/bin/taper ; ln $(PREFIX)/usr/bin/reserv $(PREFIX)/usr/bin/taper
	cp mktape     $(PREFIX)/etc/mktape ; $(STRIP) $(PREFIX)/etc/mktape ; chmod 700 $(PREFIX)/etc/mktape
	cp model      $(PREFIX)/etc/model ; $(STRIP) $(PREFIX)/etc/model ; chmod 700 $(PREFIX)/etc/model
	cp sysgen     $(PREFIX)/etc/sysgen ; $(STRIP) $(PREFIX)/etc/sysgen ; chmod 750 $(PREFIX)/etc/sysgen
	cp wbz        $(PREFIX)/etc/wbz ; $(STRIP) $(PREFIX)/etc/wbz ; chmod 700 $(PREFIX)/etc/wbz
	rm -f $(PREFIX)/etc/ddate ; cp /dev/null $(PREFIX)/etc/ddate ; chmod 600 $(PREFIX)/etc/ddate
	cp makenewfs.sh $(PREFIX)/etc/makenewfs ; chmod 700 $(PREFIX)/etc/makenewfs
	cp mkmt.sh    $(PREFIX)/etc/mkmt    ; chmod 750 $(PREFIX)/etc/mkmt
	cp package.sh $(PREFIX)/etc/package ; chmod 700 $(PREFIX)/etc/package
	cp reservrc.sh $(PREFIX)/etc/reservrc ; chmod 700 $(PREFIX)/etc/reservrc ; rm -f $(PREFIX)/etc/taperrc ; ln $(PREFIX)/etc/reservrc $(PREFIX)/etc/taperrc
	cp voldump.sh $(PREFIX)/usr/pub/voldump ; chmod 755 $(PREFIX)/usr/pub/voldump
	cp voldump.run.sh $(PREFIX)/usr/pub/voldump.run ; chmod 755 $(PREFIX)/usr/pub/voldump.run
	for d in $(SUBDIRS) ; do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX)) || exit 1 ; done

clean:
	rm -f $(PROGS) sysgen.o crt0-sysgen.o crt0-sysgen.s dump.o frec.o mktape.o crt0-mktape.o crt0-mktape.s model.o crt0-model.o crt0-model.s wbz.o crt0-wbz.o crt0-wbz.s reserv.o restor.o tar.o volcopy.o sread.o swrite.o scrt0.o crt0-dump.o crt0-dump.s crt0-frec.o crt0-frec.s crt0-reserv.o crt0-reserv.s crt0-restor.o crt0-restor.s crt0-tar.o crt0-tar.s
	for d in $(SUBDIRS) ; do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) clean) ; done

.PHONY: all tape install clean
