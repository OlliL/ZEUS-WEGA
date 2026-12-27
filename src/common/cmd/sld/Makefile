# sld: the segmented loader of ZEUS 3.21 (/bin/sld).
#
#   make link        sld, linked with the slibc.a of the system (../../lib/libc)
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

SCC = scc
LDBIN = sld
LIBC = /lib/slibc.a
SCRT0 = /lib/scrt0.o
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip

COBJS = copyname.o dump.o ext.o ld.o ldm.o printname.o swap.o symbols.o

all: sld

link: sld

sld: $(COBJS) $(LIBC)
	$(LDBIN) -i -z -e start $(SCRT0) $(COBJS) $(LIBC) -o $@

install: sld
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp sld $(PREFIX)/bin/sld
	$(STRIP) $(PREFIX)/bin/sld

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

clean:
	rm -f copyname.o dump.o ext.o ld.o ldm.o printname.o swap.o symbols.o sld

# the library of /lib is not made here
/lib/libc.a /lib/slibc.a:
