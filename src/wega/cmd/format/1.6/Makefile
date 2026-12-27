# format: Floppy formatter. Compiled with the WEGA cc, linked with the crt0.o and libc.a
# of the build.
#
#   make                       build format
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
CFLAGS = -O
PREFIX = /
STRIP = strip

all: format

format.o: format.c

format: format.o $(CRT0_SYS) $(LIBC_SYS)
	$(LD) -e start -o $@ $(CRT0_SYS) format.o $(LIBC_SYS)

install: format
	sh ../../../../mkdirs.sh $(PREFIX)/bin
	cp format $(PREFIX)/bin/format
	$(STRIP) $(PREFIX)/bin/format

clean:
	rm -f format format.o

/lib/libc.a /lib/crt0.o /lib/slibc.a /lib/scrt0.o:

.PHONY: all install clean
