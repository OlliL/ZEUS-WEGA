# pstat: /bin/pstat (segmented), pstat.c 3.2 11/18/83 (no source known: rebuilt from the binary on the frame of V7's
# pstat.c; the table sizes from the kernel (_Ninode ...), calloc, the sio lines, -u with the WEGA user structure, a crash
# dump through kva.c and kpa.c of ps), by the shipped scc; kva.c and kpa.c (../ps) by sccvk as for ps. The shipped
# slibc.a. The start-up file from crt0.list (scrt0, _environ in segment 0) with _environ as a common of its own, as ps.
#
#   make              build ./pstat
#   make install PREFIX=dir
#   make clean

# the make rules (.c.o) and $(CC): the shipped cc of WEGA 3.1 (vw, increment 205)
# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = ccvw
SHELL = /bin/sh

# the system (-DWEGA, -DZEUS; ../../../Makefile): the object depends on vdef (vdef.sh)
VDEF = -DWEGA

SCC = sccvw
SCCVK = sccvk
CAS = casvw
SLD = sldvw
CFLAGS = -O -I../../head
# pstat.c is compiled without -O (make shipped: -DSHIPPED and /usr/include)
NOOPT = -I../../head
PREFIX = /
STRIP = strip
LIBC = ../../lib/libc/build/seg/slibc.a
CRT = ../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =

all: pstat

pstat: scrt0.o pstat.o kva.o kpa.o $(LIBC)
	$(SLD) -z -e start -o $@ scrt0.o pstat.o kva.o kpa.o $(LIBC)

scrt0.s: $(CRT)/scrt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh pstat | sed -e 's/^	ldl	<<0>>%0000,rr2$$/	ldl	_environ,rr2/' | awk '{ print } /^	.extern	__callex$$/ { print "	.comm	4,_environ" }' > $@

scrt0.o: scrt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/scrt0.o $@; else $(CAS) -u -o $@ scrt0.s; fi

pstat.o: pstat.c vdef
	$(SCC) $(NOOPT) $(VDEF) -DNETKERN -c $(INC) pstat.c

kva.o: ../ps/kva.c
	cp ../ps/kva.c kva.c ; $(SCCVK) $(CFLAGS) -c $(INC) kva.c ; rm -f kva.c

kpa.o: ../ps/kpa.c
	cp ../ps/kpa.c kpa.c ; $(SCCVK) $(CFLAGS) -c $(INC) kpa.c ; rm -f kpa.c

vdef: FORCE
	sh ../../../vdef.sh '$(VDEF)'

FORCE:

install: pstat
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp pstat $(PREFIX)/bin/pstat
	$(STRIP) $(PREFIX)/bin/pstat

clean:
	rm -f kpa.o kva.o pstat.o scrt0.o scrt0.s vdef pstat

# the library of /lib is not made here (the shipped build)
/lib/slibc.a:
