# backend: the backends of the spooler (backend(M)) of ZEUS 3.21: /usr/lib/lp, lp_ban, lp_nf, text and text_nf, all from
# backend.c (2.10 10/02/84; with -DNF 2.8 07/23/84, the lp_nf and text_nf of the update; no source known: written from the binaries; the banner, bsopt, pr1 and pr2 of V7addenda
# lpr/lpd.c, chrtab.c that of V7addenda lpr with the SCCS line of ZEUS), chosen by -D; each one compiled from a copy NAME.c:
#   lp       chrtab.c               text     -DTEXT
#   lp_ban   -DBANNER, chrtab.c     text_nf  -DTEXT -DNF
#   lp_nf    -DNF, chrtab.c; ZEUS: text_nf under this name, as the update ships it (issue #762)
# ccvz -O (2.8: ccvw -O), the libc of the system, split I/D. They are not stripped: ld -X, and the names of the objects are in the symbol
# table (crt0.o, NAME.o, chrtab.o).
#
#   make                       build the five programs here
#   make install PREFIX=dir    install them to dir/usr/lib (mode 755)

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

# the system (-DWEGA, -DZEUS; ../../../Makefile): the objects depend on vdef (vdef.sh)
VDEF = -DWEGA

SHELL = /bin/sh
CCVZ = ccvz
CC = ccvw
CAS = casvw
LD = ldvw
CFLAGS = -O
PREFIX = /
LIBC = ../../lib/libc/build/nonseg/libc.a
CRT = ../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o), copied by the cp of the guest
# ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =

PROGS = lp lp_ban lp_nf text text_nf

all: $(PROGS)

lp: crt0.o lp.o chrtab.o $(LIBC)
	$(LD) -X -i -e start -o $@ crt0.o lp.o chrtab.o $(LIBC)

lp_ban: crt0.o lp_ban.o chrtab.o $(LIBC)
	$(LD) -X -i -e start -o $@ crt0.o lp_ban.o chrtab.o $(LIBC)

lp_nf: nf.t/crt0.o lp_nf.o chrtab.o text_nf $(LIBC)
	if [ $(VARIANT) = zeus ]; then rm -f $@ ; cp text_nf $@; else $(LD) -X -i -e start -o $@ nf.t/crt0.o lp_nf.o chrtab.o $(LIBC); fi

text: crt0.o text.o $(LIBC)
	$(LD) -X -i -e start -o $@ crt0.o text.o $(LIBC)

text_nf: nf.t/crt0.o text_nf.o $(LIBC)
	$(LD) -X -i -e start -o $@ nf.t/crt0.o text_nf.o $(LIBC)

lp.o: backend.c vdef
	cp backend.c lp.c ; $(CCVZ) $(CFLAGS) $(VDEF) -c $(INC) lp.c ; rm -f lp.c

lp_ban.o: backend.c vdef
	cp backend.c lp_ban.c ; $(CCVZ) $(CFLAGS) $(VDEF) -DBANNER -c $(INC) lp_ban.c ; rm -f lp_ban.c

lp_nf.o: backend.c vdef
	cp backend.c lp_nf.c ; $(CC) $(CFLAGS) $(VDEF) -DNF -c $(INC) lp_nf.c ; rm -f lp_nf.c

text.o: backend.c vdef
	cp backend.c text.c ; $(CCVZ) $(CFLAGS) $(VDEF) -DTEXT -c $(INC) text.c ; rm -f text.c

text_nf.o: backend.c vdef
	cp backend.c text_nf.c ; $(CC) $(CFLAGS) $(VDEF) -DTEXT -DNF -c $(INC) text_nf.c ; rm -f text_nf.c

chrtab.o: chrtab.c
	$(CCVZ) $(CFLAGS) -c $(INC) chrtab.c

# one start-up file for all (the same stamp)
crt0.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh lp > $@

crt0.o: crt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0.s; fi

# the start-up file of lp_nf and text_nf has another stamp; its name in the symbol table is crt0.o too
crt0-nf.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh text_nf > $@

# nf.t stands in git (.keep): make of WEGA and ZEUS reads the directory of a target before its rule
nf.t/crt0.o: crt0-nf.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-nf.s; fi

vdef: FORCE
	sh ../../../vdef.sh '$(VDEF)'

FORCE:

install: $(PROGS)
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib
	for p in $(PROGS) ; do cp $$p $(PREFIX)/usr/lib/$$p ; chmod 755 $(PREFIX)/usr/lib/$$p ; done

# make shipped: LIBC=/lib/libc.a, the library of the guest
/lib/libc.a:

clean:
	rm -f chrtab.o lp_ban.o lp_nf.o lp.o text_nf.o text.o crt0.o crt0.s crt0-nf.s vdef
	rm -f nf.t/crt0.o
	rm -f $(PROGS)

.PHONY: all install clean
