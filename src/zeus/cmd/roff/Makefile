# roff: nroff and troff of ZEUS 3.21, from one source: roff.src 1.123 of 02/26/81 (System V) with the start-up and the sccsids 2.2 of Zilog
# (05/30/84); base the System III version of ../../../common/cmd/text/roff.d (nroff of WEGA) and the 1.123 of Ultrix 3.1. The other files of the text
# subsystem (tables of the terminals and fonts, suftab, macros) are those of ../../../common/cmd/text. See compare/nroff/findings.json.
#
#   make                       build ./nroff and ./troff
#   make install PREFIX=dir    install dir/usr/bin/nroff and dir/usr/bin/troff (755, stripped)
#   make clean
#
# n1.c to n5.c, n7.c to n9.c and ni.c know the program by NROFF: the objects of nroff are
# made in the directory nobj, those of troff in tobj (the cc has no -o together with -c).

# the headers of src, never those of the system that builds (increment 210)
VARIANT = zeus
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
# the same, seen from nobj and tobj
OINC = -I.. -I../$(SRCTOP)/$(VARIANT)/head -I../$(SRCTOP)/common/head
VDEF = -DZEUS

SHELL = /bin/sh

CC = ccvw
CAS = casvw
LD = ldvw
CFLAGS = -O
STRIP = strip
PREFIX = /
LIBC_SYS = ../../../common/lib/libc/build/nonseg/libc.a
CRT = ../../../common/lib/libc/nonseg/crt
# bldtab (a program of the build) and the names of the requests and registers are the same as in the nroff of WEGA
ROFF = ../../../common/cmd/text/roff.d
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o)
CRT0MODE =
NOBJS = nobj/n1.o nobj/n2.o nobj/n3.o nobj/n4.o nobj/n5.o nobj/n6.o nobj/n7.o nobj/n8.o nobj/n9.o nobj/n10.o nobj/ni.o nobj/nii.o nobj/ntab.o nobj/hytab.o nobj/suftab.o
TOBJS = tobj/n1.o tobj/n2.o tobj/n3.o tobj/n4.o tobj/n5.o tobj/t6.o tobj/n7.o tobj/n8.o tobj/n9.o tobj/t10.o tobj/ni.o tobj/nii.o tobj/tab3.o tobj/hytab.o tobj/suftab.o
HDRS = tdef.hd strs.hd tw.hd uns.hd
FONTS = fonts/ftR.c fonts/ftI.c fonts/ftB.c fonts/ftS.c

# the macros mm in the compacted form (-cm): what nroff and troff -k write from mmn and mmt (macrunch); they hold addresses of the program, so each
# build makes its own. the file machine: the time for the emulator, the registers of the date are in the file (ZEUS: 08/13/84)
MACROS = ../../../common/cmd/text/macros.d
CMP = cmp.n.d.m cmp.n.t.m cmp.t.d.m cmp.t.t.m
SHIP =

all: nroff troff cmp.n.d.m cmp.t.d.m

nroff: crt0-nroff.o $(NOBJS) $(LIBC_SYS)
	$(LD) -i -e start -o $@ crt0-nroff.o $(NOBJS) $(LIBC_SYS)

troff: crt0-troff.o $(TOBJS) $(LIBC_SYS)
	$(LD) -i -e start -o $@ crt0-troff.o $(TOBJS) $(LIBC_SYS)

crt0-nroff.s crt0-troff.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh `expr $@ : 'crt0-\(.*\).s'` > $@

crt0-nroff.o: crt0-nroff.s
crt0-troff.o: crt0-troff.s

crt0-nroff.o crt0-troff.o:
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ `echo $@ | sed -e 's/\.o$$/.s/'`; fi

nobj/n1.o: n1.c $(HDRS)
	[ -d nobj ] || mkdir nobj || [ -d nobj ]
	cd nobj ; $(CC) $(CFLAGS) $(VDEF) -DNROFF -c $(OINC) ../n1.c

nobj/n2.o: n2.c $(HDRS)
	[ -d nobj ] || mkdir nobj || [ -d nobj ]
	cd nobj ; $(CC) $(CFLAGS) $(VDEF) -DNROFF -c $(OINC) ../n2.c

nobj/n3.o: n3.c $(HDRS)
	[ -d nobj ] || mkdir nobj || [ -d nobj ]
	cd nobj ; $(CC) $(CFLAGS) $(VDEF) -DNROFF -c $(OINC) ../n3.c

nobj/n4.o: n4.c $(HDRS)
	[ -d nobj ] || mkdir nobj || [ -d nobj ]
	cd nobj ; $(CC) $(CFLAGS) $(VDEF) -DNROFF -c $(OINC) ../n4.c

nobj/n5.o: n5.c $(HDRS)
	[ -d nobj ] || mkdir nobj || [ -d nobj ]
	cd nobj ; $(CC) $(CFLAGS) $(VDEF) -DNROFF -c $(OINC) ../n5.c

nobj/n6.o: n6.c $(HDRS)
	[ -d nobj ] || mkdir nobj || [ -d nobj ]
	cd nobj ; $(CC) $(CFLAGS) $(VDEF) -DNROFF -c $(OINC) ../n6.c

nobj/n7.o: n7.c $(HDRS)
	[ -d nobj ] || mkdir nobj || [ -d nobj ]
	cd nobj ; $(CC) $(CFLAGS) $(VDEF) -DNROFF -c $(OINC) ../n7.c

nobj/n8.o: n8.c $(HDRS)
	[ -d nobj ] || mkdir nobj || [ -d nobj ]
	cd nobj ; $(CC) $(CFLAGS) $(VDEF) -DNROFF -c $(OINC) ../n8.c

nobj/n9.o: n9.c $(HDRS)
	[ -d nobj ] || mkdir nobj || [ -d nobj ]
	cd nobj ; $(CC) $(CFLAGS) $(VDEF) -DNROFF -c $(OINC) ../n9.c

nobj/n10.o: n10.c $(HDRS)
	[ -d nobj ] || mkdir nobj || [ -d nobj ]
	cd nobj ; $(CC) $(CFLAGS) $(VDEF) -DNROFF -c $(OINC) ../n10.c

nobj/ni.o: ni.c $(HDRS) nrtab.dt rqtab.dt
	[ -d nobj ] || mkdir nobj || [ -d nobj ]
	cd nobj ; $(CC) $(CFLAGS) $(VDEF) -DNROFF -c $(OINC) ../ni.c

nobj/nii.o: nii.c $(HDRS)
	[ -d nobj ] || mkdir nobj || [ -d nobj ]
	cd nobj ; $(CC) $(CFLAGS) $(VDEF) -DNROFF -c $(OINC) ../nii.c

nobj/ntab.o: ntab.c $(HDRS)
	[ -d nobj ] || mkdir nobj || [ -d nobj ]
	cd nobj ; $(CC) $(CFLAGS) $(VDEF) -DNROFF -c $(OINC) ../ntab.c

nobj/hytab.o: hytab.c $(HDRS)
	[ -d nobj ] || mkdir nobj || [ -d nobj ]
	cd nobj ; $(CC) $(CFLAGS) $(VDEF) -DNROFF -c $(OINC) ../hytab.c

nobj/suftab.o: suftab.c $(HDRS)
	[ -d nobj ] || mkdir nobj || [ -d nobj ]
	cd nobj ; $(CC) $(CFLAGS) $(VDEF) -DNROFF -c $(OINC) ../suftab.c

tobj/n1.o: n1.c $(HDRS)
	[ -d tobj ] || mkdir tobj || [ -d tobj ]
	cd tobj ; $(CC) $(CFLAGS) $(VDEF) -c $(OINC) ../n1.c

tobj/n2.o: n2.c $(HDRS)
	[ -d tobj ] || mkdir tobj || [ -d tobj ]
	cd tobj ; $(CC) $(CFLAGS) $(VDEF) -c $(OINC) ../n2.c

tobj/n3.o: n3.c $(HDRS)
	[ -d tobj ] || mkdir tobj || [ -d tobj ]
	cd tobj ; $(CC) $(CFLAGS) $(VDEF) -c $(OINC) ../n3.c

tobj/n4.o: n4.c $(HDRS)
	[ -d tobj ] || mkdir tobj || [ -d tobj ]
	cd tobj ; $(CC) $(CFLAGS) $(VDEF) -c $(OINC) ../n4.c

tobj/n5.o: n5.c $(HDRS)
	[ -d tobj ] || mkdir tobj || [ -d tobj ]
	cd tobj ; $(CC) $(CFLAGS) $(VDEF) -c $(OINC) ../n5.c

tobj/t6.o: t6.c $(HDRS)
	[ -d tobj ] || mkdir tobj || [ -d tobj ]
	cd tobj ; $(CC) $(CFLAGS) $(VDEF) -c $(OINC) ../t6.c

tobj/n7.o: n7.c $(HDRS)
	[ -d tobj ] || mkdir tobj || [ -d tobj ]
	cd tobj ; $(CC) $(CFLAGS) $(VDEF) -c $(OINC) ../n7.c

tobj/n8.o: n8.c $(HDRS)
	[ -d tobj ] || mkdir tobj || [ -d tobj ]
	cd tobj ; $(CC) $(CFLAGS) $(VDEF) -c $(OINC) ../n8.c

tobj/n9.o: n9.c $(HDRS)
	[ -d tobj ] || mkdir tobj || [ -d tobj ]
	cd tobj ; $(CC) $(CFLAGS) $(VDEF) -c $(OINC) ../n9.c

tobj/t10.o: t10.c $(HDRS)
	[ -d tobj ] || mkdir tobj || [ -d tobj ]
	cd tobj ; $(CC) $(CFLAGS) $(VDEF) -c $(OINC) ../t10.c

tobj/ni.o: ni.c $(HDRS) nrtab.dt rqtab.dt
	[ -d tobj ] || mkdir tobj || [ -d tobj ]
	cd tobj ; $(CC) $(CFLAGS) $(VDEF) -c $(OINC) ../ni.c

tobj/nii.o: nii.c $(HDRS)
	[ -d tobj ] || mkdir tobj || [ -d tobj ]
	cd tobj ; $(CC) $(CFLAGS) $(VDEF) -c $(OINC) ../nii.c

tobj/tab3.o: tab3.c $(HDRS) $(FONTS)
	[ -d tobj ] || mkdir tobj || [ -d tobj ]
	cd tobj ; $(CC) $(CFLAGS) $(VDEF) -c $(OINC) ../tab3.c

tobj/hytab.o: hytab.c $(HDRS)
	[ -d tobj ] || mkdir tobj || [ -d tobj ]
	cd tobj ; $(CC) $(CFLAGS) $(VDEF) -c $(OINC) ../hytab.c

tobj/suftab.o: suftab.c $(HDRS)
	[ -d tobj ] || mkdir tobj || [ -d tobj ]
	cd tobj ; $(CC) $(CFLAGS) $(VDEF) -c $(OINC) ../suftab.c

# the 300 and 350 are NN and NM of tdef.hd
nrtab.dt: bldtab $(ROFF)/def.nr.names
	$(RUN) ./bldtab 300 $(ROFF)/def.nr.names > $@

rqtab.dt: bldtab $(ROFF)/def.rq.names
	$(RUN) ./bldtab 350 $(ROFF)/def.rq.names > $@

bldtab: $(ROFF)/bldtab.c $(ROFF)/tdef.hd
	$(CC) $(CFLAGS) $(VDEF) -o bldtab $(INC) $(ROFF)/bldtab.c

ntar: $(MACROS)/ntar.c
	$(CC) $(CFLAGS) -o ntar $(INC) $(MACROS)/ntar.c

cmp.n.d.m: nroff ntar $(MACROS)/mmn.src $(MACROS)/macrunch
	rm -rf mac.n ; mkdir mac.n ; echo "time 461264400" > mac.n/machine
	cp $(MACROS)/mmn.src $(MACROS)/macrunch nroff ntar mac.n
	cd mac.n ; Z8K_MACHINE=. ROFF="$(RUN) ./" RUN="$(RUN)" sh ./macrunch -n m mmn
	cp mac.n/cmp.n.t.m cmp.n.t.m ; cp mac.n/cmp.n.d.m $@
	rm -rf mac.n

# the data file of ZEUS 3.21 is that of another troff (issue #682): kept as it is; the shipped build makes its own, and WEGA, whose mmt works
cmp.t.d.m: troff ntar $(MACROS)/mmt.src $(MACROS)/macrunch
	rm -rf mac.t ; mkdir mac.t ; echo "time 461264400" > mac.t/machine
	cp $(MACROS)/mmt.src $(MACROS)/macrunch troff ntar mac.t
	cd mac.t ; Z8K_MACHINE=. ROFF="$(RUN) ./" RUN="$(RUN)" sh ./macrunch -t m mmt
	cp mac.t/cmp.t.t.m cmp.t.t.m
	if [ -n "$(SHIP)" ] || [ $(VARIANT) = wega ]; then cp mac.t/cmp.t.d.m $@ ; else cp orig/cmp.t.d.m $@ ; fi
	rm -rf mac.t

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin $(PREFIX)/usr/lib/macros
	for f in $(CMP) ; do cp $$f $(PREFIX)/usr/lib/macros/$$f ; chmod 644 $(PREFIX)/usr/lib/macros/$$f ; done
	cp nroff $(PREFIX)/usr/bin/nroff ; $(STRIP) $(PREFIX)/usr/bin/nroff ; chmod 755 $(PREFIX)/usr/bin/nroff
	cp troff $(PREFIX)/usr/bin/troff ; $(STRIP) $(PREFIX)/usr/bin/troff ; chmod 755 $(PREFIX)/usr/bin/troff

clean:
	rm -rf nobj tobj mac.n mac.t
	rm -f $(CMP) ntar nroff troff bldtab nrtab.dt rqtab.dt crt0-nroff.o crt0-nroff.s crt0-troff.o crt0-troff.s

# the library of /lib is not made here (make shipped)
/lib/libc.a:

.PHONY: all install clean
