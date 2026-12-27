# sed: the program /usr/bin/sed (sed0.c 1.2, sed1.c 1.2 of 11/18/83: System III sed with the WEGA sccsids), compare/sed/findings.json.
#
#   make                       build ./sed
#   make install PREFIX=dir    install dir/usr/bin/sed (751, stripped)
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = cc
LD = ld
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
# the libc of the system
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o

all: sed

sed: sed0.o sed1.o
	$(LD) -e start -o $@ $(CRT0) sed0.o sed1.o $(LIBC)

sed0.o: sed0.c sed.h
	$(CC) $(CFLAGS) -c $(INC) sed0.c
sed1.o: sed1.c sed.h
	$(CC) $(CFLAGS) -c $(INC) sed1.c

install: sed
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin
	cp sed $(PREFIX)/usr/bin/sed ; $(STRIP) $(PREFIX)/usr/bin/sed ; chmod 751 $(PREFIX)/usr/bin/sed

clean:
	rm -f sed sed0.o sed1.o
