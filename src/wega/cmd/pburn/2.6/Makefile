# pburn: PROM burner. Compiled with the WEGA scc, linked with gld
# loading module scrt0 and libc.
#
#   make                       build pburn
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects and the program
SHELL = /bin/sh

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SCC = scc
GLD = gld
# the slibc.a and scrt0.o of the system (3.21), not those of the root the tools run in
SCRT0 = ../../../../common/lib/libc/build/seg/scrt0.o
SLIBC = ../../../../common/lib/libc/build/seg/slibc.a
PREFIX = /

OBJECTS = pb.o pb.command.o pb.cmdline.o pb.file.o pb.buf.o pb.devud.o

all: pburn

.c.o:
	$(SCC) $(SHIP) -c $(INC) $<

pb.buf.c.o: pb.buf.c
pb.c.o: pb.c
pb.cmdline.c.o: pb.cmdline.c
pb.command.c.o: pb.command.c
pb.devud.c.o: pb.devud.c
pb.file.c.o: pb.file.c

pburn: $(OBJECTS) $(SCRT0) $(SLIBC)
	$(GLD) $(SCRT0) $(OBJECTS) $(SLIBC) -o $@

install: pburn
	sh ../../../../mkdirs.sh $(PREFIX)/bin
	cp pburn $(PREFIX)/bin/pburn

clean:
	rm -f pburn $(OBJECTS)

/lib/libc.a /lib/crt0.o /lib/slibc.a /lib/scrt0.o:

.PHONY: all install clean
