# roff.d: nroff of System III (n1.c ... hytab.c, the WEGA sccsids 2.1 07/08/83; see compare/nroff/findings.json); the
# terminal driving tables (terms.d, termv7.d), the troff width tables (fonts.d) and suftab, the table of the suffixes for
# the hyphenation of nroff/troff (/usr/lib/suftab): suftabmake.c includes the tables of suftab.c and writes the file suftab
# (a program of the WEGA system, run by make: RUN is what runs it, "wrun" under the emulator, empty on WEGA itself).
# bldtab (cc, a program of the build) writes the hash tables nrtab.dt and rqtab.dt that ni.c includes.
#
#   make                       build ./nroff, suftab and the tables
#   make install PREFIX=dir    install dir/usr/bin/nroff (751, stripped) and below dir/usr/lib (mode 644)

# CC: nroff (the compiler of 07/83: ccv1m, the passes of v1 with the cparse of vm); CCS: the programs of the build (suftabmake, bldtab)
# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccv1m
CCS = ccvw
CAS = casvw
LD = ldvw
CFLAGS = -O
DEFS = -DNROFF
STRIP = strip
PREFIX = /
LIBC = ../../../../../old/lib/libc-v9.a
CRT = ../../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o)
CRT0MODE =
SUBDIRS = terms.d termv7.d fonts.d
NOBJS = n1.o n2.o n3.o n4.o n5.o n6.o n7.o n8.o n9.o n10.o ni.o nii.o ntab.o hytab.o suftab.o
HDRS = tdef.hd strs.hd tw.hd uns.hd

all: all-$(VARIANT) suftab
	for d in $(SUBDIRS) ; do cd $$d ; $(MAKE) all ; cd .. ; done

# nroff here is WEGA's; ZEUS's: ../../../../zeus/cmd/roff
all-wega: nroff

all-zeus:

suftab: suftabmake.c suftab.c
	$(CCS) $(SHIP) -o suftabmake $(INC) suftabmake.c
	$(RUN) ./suftabmake
	rm -f suftabmake

nroff: crt0-nroff.o $(NOBJS)
	$(LD) -i -e start -o $@ crt0-nroff.o $(NOBJS) $(LIBC)

crt0-nroff.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh nroff > $@

crt0-nroff.o: crt0-nroff.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-nroff.s; fi

$(NOBJS): $(HDRS)

ni.o: nrtab.dt rqtab.dt

# the 300 and 350 are NN and NM of tdef.hd
nrtab.dt: bldtab def.nr.names
	$(RUN) ./bldtab 300 def.nr.names > $@

rqtab.dt: bldtab def.rq.names
	$(RUN) ./bldtab 350 def.rq.names > $@

bldtab: bldtab.c tdef.hd
	$(CCS) $(SHIP) -O -o bldtab $(INC) bldtab.c

.c.o:
	$(CC) $(CFLAGS) $(DEFS) -c $(INC) $<

install: all
	sh ../../../../mkdirs.sh $(PREFIX)/usr/bin $(PREFIX)/usr/lib
	if [ $(VARIANT) = wega ]; then cp nroff $(PREFIX)/usr/bin/nroff ; $(STRIP) $(PREFIX)/usr/bin/nroff ; chmod 751 $(PREFIX)/usr/bin/nroff ; fi
	cp suftab $(PREFIX)/usr/lib/suftab ; chmod 644 $(PREFIX)/usr/lib/suftab
	for d in $(SUBDIRS) ; do cd $$d ; $(MAKE) install PREFIX=$(PREFIX) ; cd .. ; done

clean:
	rm -f suftabmake suftab a.out nroff bldtab nrtab.dt rqtab.dt $(NOBJS) crt0-nroff.o crt0-nroff.s
	for d in $(SUBDIRS) ; do cd $$d ; $(MAKE) clean ; cd .. ; done

.PHONY: all all-wega all-zeus install clean

# the library of /lib is not made here (make shipped)
/lib/libc.a:
