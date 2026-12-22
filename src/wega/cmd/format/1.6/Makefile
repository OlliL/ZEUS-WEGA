# format: Floppy formatter. Compiled with the WEGA cc, linked through the cc
# driver (crt0 and libc).
#
#   make                       build format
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

all: format

format.o: format.c

format: format.o
	$(CC) $(CFLAGS) $(INC) format.o -o $@

install: format
	sh ../../../../mkdirs.sh $(PREFIX)/bin
	cp format $(PREFIX)/bin/format
	$(STRIP) $(PREFIX)/bin/format

clean:
	rm -f format format.o

.PHONY: all install clean
