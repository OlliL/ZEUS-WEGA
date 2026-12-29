# pburn: PROM burner. Compiled with the WEGA cc, linked with the crt0.o and libc.a
# of the build.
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

CC = cc
# the libc.a and the plain crt0.o of the system (3.21), not those of the root the tools run in
LD = ld
LIBC_SYS = ../../../../common/lib/libc/build/nonseg/libc.a
CRT0_SYS = ../../../../common/lib/libc/build/nonseg/crt0.o
PREFIX = /

OBJECTS = pb.o pb.command.o pb.cmdline.o pb.file.o pb.buf.o pb.devud.o

all: pburn

.c.o:
	$(CC) $(SHIP) -c $(INC) $<

pb.buf.c.o: pb.buf.c
pb.c.o: pb.c
pb.cmdline.c.o: pb.cmdline.c
pb.command.c.o: pb.command.c
pb.devud.c.o: pb.devud.c
pb.file.c.o: pb.file.c

pburn: $(OBJECTS) $(CRT0_SYS) $(LIBC_SYS)
	$(LD) -X -e start -o $@ $(CRT0_SYS) $(OBJECTS) $(LIBC_SYS)

install: pburn
	sh ../../../../mkdirs.sh $(PREFIX)/bin
	cp pburn $(PREFIX)/bin/pburn

clean:
	rm -f pburn $(OBJECTS)

/lib/libc.a /lib/crt0.o /lib/slibc.a /lib/scrt0.o:

.PHONY: all install clean
