# copydisk: copy Floppy to Floppy. Compiled with the WEGA cc, linked through the cc
# driver (crt0 and libc).
#
#   make                       build copydisk
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects and the program

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = cc
CFLAGS = -O
PREFIX = /
STRIP = strip

all: copydisk

copydisk.o: copydisk.c

copydisk: copydisk.o
	$(CC) $(CFLAGS) $(INC) copydisk.o -o $@

install: copydisk
	sh ../../../../mkdirs.sh $(PREFIX)/bin
	cp copydisk $(PREFIX)/bin/copydisk
	$(STRIP) $(PREFIX)/bin/copydisk

clean:
	rm -f copydisk copydisk.o

.PHONY: all install clean
