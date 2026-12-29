# sld: the segmented loader of WEGA, reconstructed from /bin/sld.
#
#   make link        sld, linked with slibc-v9.a
#   make old         sldo, an old sld (ldm.c with -DOLD_SLDS: a stack segment of -Ms without contents gets no table
#                    entry; the header of /lib/gopt; -DOLD_SLDP: the segment that a bss block does not fit behind is
#                    padded to 256, the header of /usr/bin/yacc); make oldinstall PREFIX=dir puts it to dir/bin/sldo
#   make install PREFIX=dir
#   make clean

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

# not the scc of the system: that of ZEUS 3.21 UPDATE ends in ld.c with "rbusy: register to be made busy not found" (286);
# sccvz gives the bytes the scc of 3.21 gave
SCC = sccvz
CRT = ../../old/lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =
LDBIN = sld
CAS = cas
LIBC = ../lib/slibc-v9.a
CFLAGS = -O
PREFIX = /
STRIP = strip

# the name in crt0.list
CRTNAME = sld

COBJS = copyname.o dump.o ext.o ld.o ldm.o printname.o swap.o symbols.o
SRCS = copyname.c dump.c ext.c ld.c ld.h ldm.c printname.c swap.c symbols.c
LINKOBJS = scrt0.o $(COBJS)

all: sld

link: sld

sld: $(LINKOBJS) $(LIBC)
	$(LDBIN) -i -z -e start $(LINKOBJS) $(LIBC) -o $@

install: sld
	sh ../../src/mkdirs.sh $(PREFIX)/bin
	cp sld $(PREFIX)/bin/sld
	$(STRIP) $(PREFIX)/bin/sld

old: sldo

sldo: scrt0.o copyname.o dump.o ext.o ld.o ldmo.o printname.o swap.o symbols.o $(LIBC)
	$(LDBIN) -i -z -e start scrt0.o copyname.o dump.o ext.o ld.o ldmo.o printname.o swap.o symbols.o $(LIBC) -o $@

ldmo.o: ldm.c ld.h
	cp ldm.c ldmo.c
	$(SCC) $(CFLAGS) -DOLD_SLDS -DOLD_SLDP -c $(INC) ldmo.c
	rm -f ldmo.c

# vw: the shipped sld of WEGA 3.1, the old version vw (increment 205), dir/lib/vw; after make lib (its compiler and libc are old ones)
vwinstall: sld
	sh ../../src/mkdirs.sh $(PREFIX)/lib/vw
	cp sld $(PREFIX)/lib/vw/sld

# vx: the sld of ZEUS 3.21 without its update (increment 282): the switch OLD_VX, built by sccvw with slibc-v16 as there; dir/lib/vx, after make vw
vx/sld: FORCE
	cp $(SRCS) vx
	cd vx ; $(MAKE) SRCTOP=../$(SRCTOP) $(MAKEARGS) -f ../Makefile SCC=sccvw LDBIN=sldvw CAS=casvw LIBC=../../lib/slibc-v16.a CFLAGS="-O -DOLD_VX" CRT=../$(CRT) CRTNAME=sldvx INC='-I../$(SRCTOP)/zeus/head -I../$(SRCTOP)/common/head' sld

vxinstall: vx/sld
	sh ../../src/mkdirs.sh $(PREFIX)/lib/vx
	cp vx/sld $(PREFIX)/lib/vx/sld

FORCE:

oldinstall: sldo
	sh ../../src/mkdirs.sh $(PREFIX)/bin
	cp sldo $(PREFIX)/bin/sldo

copyname.o: copyname.c ld.h
	$(SCC) $(CFLAGS) -c $(INC) copyname.c

dump.o: dump.c ld.h
	$(SCC) $(CFLAGS) -c $(INC) dump.c

ext.o: ext.c ld.h
	$(SCC) $(CFLAGS) -c $(INC) ext.c

ld.o: ld.c ld.h
	$(SCC) $(CFLAGS) -c $(INC) ld.c

ldm.o: ldm.c ld.h
	$(SCC) $(CFLAGS) -c $(INC) ldm.c

printname.o: printname.c ld.h
	$(SCC) $(CFLAGS) -c $(INC) printname.c

swap.o: swap.c ld.h
	$(SCC) $(CFLAGS) -c $(INC) swap.c

symbols.o: symbols.c ld.h
	$(SCC) $(CFLAGS) -c $(INC) symbols.c

scrt0.s: $(CRT)/mkcrt0.sh $(CRT)/scrt0.s.in $(CRT)/crt0.list
	sh $(CRT)/mkcrt0.sh $(CRTNAME) > $@

scrt0.o: scrt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/scrt0.o $@; else $(CAS) -u -o $@ scrt0.s; fi

clean:
	rm -f copyname.o dump.o ext.o ld.o ldm.o ldmo.o printname.o scrt0.o swap.o symbols.o scrt0.s sld sldo
	for f in $(SRCS) $(LINKOBJS) scrt0.s sld ; do rm -f vx/$$f ; done

# the library of /lib is not made here (make shipped)
/lib/libc.a /lib/slibc.a:
