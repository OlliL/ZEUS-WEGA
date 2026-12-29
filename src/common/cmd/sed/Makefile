# sed: the program /usr/bin/sed (sed0.c 1.2, sed1.c 1.2 of 11/18/83: System III sed with the WEGA sccsids; ccvm,
# libc), compare/sed/findings.json.
#
#   make                       build ./sed
#   make install PREFIX=dir    install dir/usr/bin/sed (751, stripped)
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccvm
CAS = casvw
LD = ldvw
CFLAGS = -O
PREFIX = /
STRIP = strip
# the libc of WEGA 3.1 (libc-v21.a, slibc-v14.a: vw, increment 205)
LIBC = ../../../../old/lib/libc-v21.a
CRT = ../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o), copied by the cp of the guest
# ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =

all: sed

sed: crt0.o sed0.o sed1.o
	$(LD) -e start -o $@ crt0.o sed0.o sed1.o $(LIBC)

crt0.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh sed > $@

crt0.o: crt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0.s; fi

sed0.o: sed0.c sed.h
	$(CC) $(CFLAGS) -c $(INC) sed0.c
sed1.o: sed1.c sed.h
	$(CC) $(CFLAGS) -c $(INC) sed1.c

install: sed
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin
	cp sed $(PREFIX)/usr/bin/sed ; $(STRIP) $(PREFIX)/usr/bin/sed ; chmod 751 $(PREFIX)/usr/bin/sed

clean:
	rm -f sed crt0.o sed0.o sed1.o crt0.s
