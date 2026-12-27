# ps: /bin/ps (segmented), ps.c 3.2 11/18/83: Plexus' ps.c (System III) as WEGA changed it (/wega with _proc, _swplo,
# _Nproc; -k kcore for a crash dump; the arguments through the user stack);
# kva.c and kpa.c
# (08/25/83, a crash dump: the kernel and the physical addresses). The start-up file of the system with
# _environ as a common of its own: ps is linked in one segment (sld -z) and _environ is the first word of its bss.
#
#   make              build ./ps
#   make install PREFIX=dir
#   make clean

# the make rules (.c.o) and $(CC): the cc of the system
# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = cc
SHELL = /bin/sh

# the system (-DWEGA, -DZEUS; ../../../Makefile): the object depends on vdef (vdef.sh)
VDEF = -DWEGA

SCC = scc
SLD = sld
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/slibc.a
SCRT0 = /lib/scrt0.o
# that of ZEUS 3.21 without its update (its malloc), for ZEUS; ps calls ctime: WEGA keeps the tzset of its own libc
SLIBC = /lib/slibc.a

all: ps

ps: ps.o kva.o kpa.o $(LIBC) $(SLIBC)
	l=$(LIBC) ; if [ $(VARIANT) = zeus ] ; then l=$(SLIBC) ; fi ; $(SLD) -z -e start -o $@ $(SCRT0) ps.o kva.o kpa.o $$l

ps.o: ps.c vdef
	$(SCC) $(CFLAGS) $(VDEF) -c $(INC) ps.c

kva.o: kva.c
	$(SCC) $(CFLAGS) -c $(INC) kva.c

kpa.o: kpa.c
	$(SCC) $(CFLAGS) -c $(INC) kpa.c

vdef: FORCE
	sh ../../../vdef.sh '$(VDEF)'

FORCE:

install: ps
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp ps $(PREFIX)/bin/ps
	$(STRIP) $(PREFIX)/bin/ps

clean:
	rm -f kpa.o kva.o ps.o vdef ps

# the library of /lib is not made here
/lib/slibc.a:
