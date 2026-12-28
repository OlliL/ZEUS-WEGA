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
LD = ld
CFLAGS = -O
PREFIX = /
STRIP = strip
# the libc of the system
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o

PROGS = remote putfile getfile local

all: $(PROGS)

remote: remote.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) remote.o $(LIBC)
putfile: putfile.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) putfile.o $(LIBC)
getfile: getfile.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) getfile.o $(LIBC)
local: local.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) local.o $(LIBC)

remote.o: remote.c
	$(CC) $(CFLAGS) -c $(INC) remote.c
putfile.o: putfile.c
	$(CC) $(CFLAGS) -c $(INC) putfile.c
getfile.o: getfile.c
	$(CC) $(CFLAGS) -c $(INC) getfile.c
local.o: local.c
	$(CC) $(CFLAGS) -c $(INC) local.c

# /usr/src gets the sources the programs are built from; its Makefile is usr.src/Makefile
install: $(PROGS)
	sh ../../../mkdirs.sh $(PREFIX)/bin
	for f in $(PROGS) ; do cp $$f $(PREFIX)/bin/$$f ; $(STRIP) $(PREFIX)/bin/$$f ; done
	sh ../../../mkdirs.sh $(PREFIX)/usr/src
	cp usr.src/Makefile $(PREFIX)/usr/src/Makefile ; chmod 664 $(PREFIX)/usr/src/Makefile
	for f in local.c remote.c getfile.c putfile.c ; do cp $$f $(PREFIX)/usr/src/$$f ; chmod 664 $(PREFIX)/usr/src/$$f ; done

clean:
	rm -f local.o getfile.o putfile.o remote.o $(PROGS)

# the library of /lib is not made here
/lib/libc.a:

.PHONY: all install clean
