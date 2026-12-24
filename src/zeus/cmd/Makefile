# zeus/cmd: the commands only of ZEUS 3.21, and those WEGA developed itself (its own stand in ../../wega/cmd): dump, dumpdir, restor, tar; and those WEGA
# does not have: crash, learn and roff (nroff, troff; directories), ff, frec, volcopy; the others are in
# ../../common/cmd. A command with a single source file is a file here, as there; its compiler and libc are those of ../../common/cmd/Make.vars.
#
#   make                       build everything
#   make install PREFIX=dir    install below dir (default /)
#   make shipped               everything with the shipped cc and scc (-DSHIPPED), as ../../common/cmd
#   make clean                 remove the objects and the programs

SHELL = /bin/sh

include ../../common/cmd/Make.vars

# the headers of src, never those of the system that builds (increment 210)
VARIANT = zeus
SRCTOP = ../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
VDEF = -DZEUS
# the libc of the system and the start-up files, seen from here
LIBC_SYS = ../../common/lib/libc/build/nonseg/libc.a
SLIBC_SYS = ../../common/lib/libc/build/seg/slibc.a
SCCVL = sccvl
SCCVZ = sccvz
AS = as
CRT = ../../common/lib/libc/nonseg/crt

PROGS = dump ff frec restor tar volcopy
SUBDIRS = crash learn roff

all: $(PROGS)
	for d in $(SUBDIRS) ; do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all) || exit 1 ; done

.SUFFIXES:

SHIPFLAGS = -O -DSHIPPED
# as in ../../common/cmd/Makefile
SHIPCC = SHIP=-DSHIPPED CRT0MODE=1 PLZ= LIBC=/lib/libc.a LIBC1=/lib/libc.a CC=cc SCC=scc CAS=cas LD=ld SLD=sld CCV0=cc CCVM=cc CCVZ=cc CFLAGS="$(SHIPFLAGS)" SCCVL=scc SCCVZ=scc SCCVW=scc LIBC_SYS=/lib/libc.a SLIBC_SYS=/lib/slibc.a

shipped:
	$(MAKE) $(MAKEARGS) $(PROGS) $(SHIPCC)
	for d in $(SUBDIRS) ; do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all $(SHIPCC)) || exit 1 ; done

shipinstall: shipped
	$(MAKE) $(MAKEARGS) install SUBDIRS= PREFIX=$(PREFIX) $(SHIPCC)
	for d in $(SUBDIRS) ; do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX) $(SHIPCC)) || exit 1 ; done

# tar: tar.c 2.9 of 05/28/84, System III with the changes of Zilog; ccvm, the libc of the system
tar.o: tar.c
	$(CCVM) $(CFLAGS) -c $(INC) tar.c

tar: crt0-tar.o tar.o $(LIBC_SYS)
	$(LD) -e start -o $@ crt0-tar.o tar.o $(LIBC_SYS)

# dump: dump.c 2.11 of 06/16/84; restor: restor.c 2.9 of 08/23/84: System III (Plexus) with the changes of Zilog; ccvz (a static without a
# value lies in the bss), separate instruction and data space
dump.o: dump.c
	$(CCVZ) $(CFLAGS) -c $(INC) dump.c

dump: crt0-dump.o dump.o $(LIBC_SYS)
	$(LD) -i -e start -o $@ crt0-dump.o dump.o $(LIBC_SYS)

restor.o: restor.c
	$(CCVZ) $(CFLAGS) -c $(INC) restor.c

restor: crt0-restor.o restor.o $(LIBC_SYS)
	$(LD) -i -e start -o $@ crt0-restor.o restor.o $(LIBC_SYS)

# ff: ff.c 1.2 of 05/28/84, System V with the tables of Zilog in pieces of a segment; sccvl, the start-up file with the common _environ
ff.o: ff.c
	$(SCCVL) $(CFLAGS) -c $(INC) ff.c

ff: crt0-ff.o ff.o $(SLIBC_SYS)
	$(SLD) -i -z -e start -o $@ crt0-ff.o ff.o $(SLIBC_SYS)

crt0-ff.s: $(CRT)/scrt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh `expr $@ : 'crt0-\(.*\).s'` | sed -e 's/^	ldl	<<[0-9]>>%0000,rr2$$/	ldl	_environ,rr2/' | awk '{ print } /^	.extern	__callex$$/ { print "	.comm	4,_environ" }' > $@

crt0-ff.o: crt0-ff.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/scrt0.o $@; else $(CAS) -u -o $@ crt0-ff.s; fi

# frec: frec.c 1.3 of 08/13/84, System V with the cartridge tapes of Zilog and the option -l; ccvm, the libc of the system, ld -i
frec.o: frec.c
	$(CCVM) $(CFLAGS) -c $(INC) frec.c

frec: crt0-frec.o frec.o $(LIBC_SYS)
	$(LD) -i -e start -o $@ crt0-frec.o frec.o $(LIBC_SYS)

# volcopy: volcopy.c 1.9 of 08/22/84, System V with the tapes of Zilog; sccvz, the segmented libc of the system, the start-up file from its
# PLZ source. Not stripped in ZEUS 3.21: the names of the objects stand in the symbols
volcopy.o: volcopy.c
	$(SCCVZ) $(CFLAGS) -c $(INC) volcopy.c

sread.o: sread.s
	$(CAS) -u -o $@ sread.s

swrite.o: swrite.s
	$(CAS) -u -o $@ swrite.s

volcopy: scrt0.o volcopy.o sread.o swrite.o $(SLIBC_SYS)
	$(SLD) -i -z -e start -o $@ scrt0.o volcopy.o sread.o swrite.o $(SLIBC_SYS)

scrt0.o: scrt0vc.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/scrt0.o $@; else $(AS) -o $@ scrt0vc.s; fi

crt0-dump.s crt0-frec.s crt0-restor.s crt0-tar.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh `expr $@ : 'crt0-\(.*\).s'` > $@

crt0-dump.o: crt0-dump.s
crt0-restor.o: crt0-restor.s
crt0-tar.o: crt0-tar.s
crt0-frec.o: crt0-frec.s

crt0-dump.o crt0-frec.o crt0-restor.o crt0-tar.o:
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ `echo $@ | sed -e 's/\.o$$/.s/'`; fi

/lib/libc.a /lib/slibc.a /lib/scrt0.o:

install: $(PROGS)
	sh ../../mkdirs.sh $(PREFIX)/bin $(PREFIX)/etc
	cp tar        $(PREFIX)/bin/tar     ; $(STRIP) $(PREFIX)/bin/tar ; chmod 755 $(PREFIX)/bin/tar
	cp volcopy    $(PREFIX)/etc/volcopy ; chmod 755 $(PREFIX)/etc/volcopy
	cp dump       $(PREFIX)/etc/dump    ; $(STRIP) $(PREFIX)/etc/dump ; chmod 754 $(PREFIX)/etc/dump
	cp dumpdir.sh $(PREFIX)/etc/dumpdir ; chmod 4755 $(PREFIX)/etc/dumpdir
	cp ff         $(PREFIX)/etc/ff      ; $(STRIP) $(PREFIX)/etc/ff ; chmod 754 $(PREFIX)/etc/ff
	cp frec       $(PREFIX)/etc/frec    ; $(STRIP) $(PREFIX)/etc/frec ; chmod 754 $(PREFIX)/etc/frec
	cp restor     $(PREFIX)/etc/restor  ; $(STRIP) $(PREFIX)/etc/restor ; chmod 754 $(PREFIX)/etc/restor
	for d in $(SUBDIRS) ; do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX)) || exit 1 ; done

clean:
	rm -f $(PROGS) dump.o ff.o frec.o restor.o tar.o volcopy.o sread.o swrite.o scrt0.o crt0-dump.o crt0-dump.s crt0-ff.o crt0-ff.s crt0-frec.o crt0-frec.s crt0-restor.o crt0-restor.s crt0-tar.o crt0-tar.s
	for d in $(SUBDIRS) ; do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) clean) ; done

.PHONY: all shipped shipinstall install clean
