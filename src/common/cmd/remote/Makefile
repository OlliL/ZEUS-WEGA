# remote: the S8000 / Development System Communication Package of Zilog (remote, local, putfile, getfile). The sources
# are those of ZEUS 3.21 (/usr/src: remote.c 2.10, local.c 1.3, putfile.c 1.8, getfile.c 1.7).
# See compare/NAME/findings.json.
#
#   make              build ./remote ./local ./putfile ./getfile
#   make install PREFIX=dir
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
CAS = cas
LD = ld
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
# the libc of the system
LIBC = /lib/libc.a
CRT = ../../lib/libc/nonseg/crt
# CRT0MODE=1: the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE = 1

PROGS = remote putfile getfile local

all: $(PROGS)

remote: crt0-remote.o remote.o $(LIBC)
	$(LD) -e start -o $@ crt0-remote.o remote.o $(LIBC)
putfile: crt0-putfile.o putfile.o $(LIBC)
	$(LD) -e start -o $@ crt0-putfile.o putfile.o $(LIBC)
getfile: crt0-getfile.o getfile.o $(LIBC)
	$(LD) -e start -o $@ crt0-getfile.o getfile.o $(LIBC)
local: crt0-local.o local.o $(LIBC)
	$(LD) -e start -o $@ crt0-local.o local.o $(LIBC)

remote.o: remote.c
	$(CC) $(CFLAGS) -c $(INC) remote.c
putfile.o: putfile.c
	$(CC) $(CFLAGS) -c $(INC) putfile.c
getfile.o: getfile.c
	$(CC) $(CFLAGS) -c $(INC) getfile.c
local.o: local.c
	$(CC) $(CFLAGS) -c $(INC) local.c

crt0-remote.s crt0-putfile.s crt0-getfile.s crt0-local.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh `expr $@ : 'crt0-\(.*\)\.s'` > $@

crt0-remote.o crt0-putfile.o crt0-getfile.o crt0-local.o: crt0-remote.s crt0-putfile.s crt0-getfile.s crt0-local.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ `expr $@ : '\(.*\)\.o'`.s; fi

# usr.src: the files of /usr/src as ZEUS 3.21 delivers them, only copied; the programs are built from the sources here
install: $(PROGS)
	sh ../../../mkdirs.sh $(PREFIX)/bin
	for f in $(PROGS) ; do cp $$f $(PREFIX)/bin/$$f ; $(STRIP) $(PREFIX)/bin/$$f ; done
	sh ../../../mkdirs.sh $(PREFIX)/usr/src
	for f in Makefile local.c remote.c getfile.c putfile.c ; do cp usr.src/$$f $(PREFIX)/usr/src/$$f ; chmod 664 $(PREFIX)/usr/src/$$f ; done

clean:
	rm -f crt0-getfile.o crt0-local.o local.o crt0-putfile.o crt0-remote.o getfile.o putfile.o remote.o crt0-getfile.s crt0-local.s crt0-putfile.s crt0-remote.s $(PROGS)

# the library of /lib is not made here
/lib/libc.a:

.PHONY: all install clean
