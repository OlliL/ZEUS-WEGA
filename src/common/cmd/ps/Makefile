# ps: /bin/ps (segmented), ps.c 3.2 11/18/83: Plexus' ps.c (System III) as WEGA changed it (/wega with _proc, _swplo,
# _Nproc; -k kcore for a crash dump; the arguments through the user stack), by the shipped scc; kva.c and kpa.c
# (08/25/83, a crash dump: the kernel and the physical addresses) by sccvk, the compiler of the kernel objects
# (old/OLDCC.md, vk). The slibc.a: SLIBC_VX, LIBC. The start-up file from crt0.list (scrt0, _environ in segment 0) with
# _environ as a common of its own: ps is linked in one segment (sld -z) and _environ is the first word of its bss.
#
#   make              build ./ps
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
PREFIX = /
STRIP = strip
LIBC = ../../lib/libc/build/seg/slibc.a
# that of ZEUS 3.21 without its update (its malloc), for ZEUS; ps calls ctime: WEGA keeps the tzset of its own libc
SLIBC_VX = ../../../../old/lib/slibc-v16.a
CRT = ../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =

all: ps

ps: scrt0.o ps.o kva.o kpa.o $(LIBC) $(SLIBC_VX)
	l=$(LIBC) ; if [ $(VARIANT) = zeus ] ; then l=$(SLIBC_VX) ; fi ; $(SLD) -z -e start -o $@ scrt0.o ps.o kva.o kpa.o $$l

scrt0.s: $(CRT)/scrt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh ps | sed -e 's/^	ldl	<<0>>%0000,rr2$$/	ldl	_environ,rr2/' | awk '{ print } /^	.extern	__callex$$/ { print "	.comm	4,_environ" }' > $@

scrt0.o: scrt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/scrt0.o $@; else $(CAS) -u -o $@ scrt0.s; fi

ps.o: ps.c vdef
	$(SCC) $(CFLAGS) $(VDEF) -c $(INC) ps.c

kva.o: kva.c
	$(SCCVK) $(CFLAGS) -c $(INC) kva.c

kpa.o: kpa.c
	$(SCCVK) $(CFLAGS) -c $(INC) kpa.c

vdef: FORCE
	sh ../../../vdef.sh '$(VDEF)'

FORCE:

install: ps
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp ps $(PREFIX)/bin/ps
	$(STRIP) $(PREFIX)/bin/ps

clean:
	rm -f kpa.o kva.o ps.o scrt0.o scrt0.s vdef ps

# the library of /lib is not made here (the shipped build)
/lib/slibc.a:
