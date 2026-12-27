# pstat: /bin/pstat (segmented), pstat.c 3.2 11/18/83 (no source known: rebuilt from the binary on the frame of V7's
# pstat.c; the table sizes from the kernel (_Ninode ...), calloc, the sio lines, -u with the WEGA user structure, a crash
# dump through kva.c and kpa.c of ps) (../ps). The start-up file of the system with _environ as a common of its own, as ps.
#
#   make              build ./pstat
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
# pstat.c is compiled without -O
NOOPT = -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/slibc.a
SCRT0 = /lib/scrt0.o

all: pstat

pstat: pstat.o kva.o kpa.o $(LIBC)
	$(SLD) -z -e start -o $@ $(SCRT0) pstat.o kva.o kpa.o $(LIBC)

pstat.o: pstat.c vdef
	$(SCC) $(NOOPT) $(VDEF) -c $(INC) pstat.c

kva.o: ../ps/kva.c
	cp ../ps/kva.c kva.c ; $(SCC) $(CFLAGS) -c $(INC) kva.c ; rm -f kva.c

kpa.o: ../ps/kpa.c
	cp ../ps/kpa.c kpa.c ; $(SCC) $(CFLAGS) -c $(INC) kpa.c ; rm -f kpa.c

vdef: FORCE
	sh ../../../vdef.sh '$(VDEF)'

FORCE:

install: pstat
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp pstat $(PREFIX)/bin/pstat
	$(STRIP) $(PREFIX)/bin/pstat

clean:
	rm -f kpa.o kva.o pstat.o vdef pstat

# the library of /lib is not made here
/lib/slibc.a:
