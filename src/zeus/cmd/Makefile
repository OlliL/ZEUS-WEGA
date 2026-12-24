# zeus/cmd: the commands only of ZEUS 3.21, and those WEGA developed itself (its own stand in ../../wega/cmd): tar, dumpdir; the others are in
# ../../common/cmd. A command with a single source file is a file here, as there; its compiler and libc are those of ../../common/cmd/Make.vars.
#
#   make                       build everything
#   make install PREFIX=dir    install below dir (default /)
#   make shipped               everything with the shipped cc and scc (-DSHIPPED), as ../../common/cmd
#   make clean                 remove the objects and the programs

SHELL = /bin/sh

include ../../common/cmd/Make.vars

# the headers of src, never those of the system that builds (increment 210)
VARIANT = zeus
SRCTOP = ../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
VDEF = -DZEUS
# the libc of the system and the start-up files, seen from here
LIBC_SYS = ../../common/lib/libc/build/nonseg/libc.a
CRT = ../../common/lib/libc/nonseg/crt

PROGS = tar

all: $(PROGS)

.SUFFIXES:

SHIPFLAGS = -O -DSHIPPED
# as in ../../common/cmd/Makefile
SHIPCC = SHIP=-DSHIPPED CRT0MODE=1 CC=cc SCC=scc CAS=cas LD=ld SLD=sld CCVM=cc CCVZ=cc CFLAGS="$(SHIPFLAGS)" LIBC_SYS=/lib/libc.a

shipped:
	$(MAKE) $(MAKEARGS) $(PROGS) $(SHIPCC)

shipinstall: shipped
	$(MAKE) $(MAKEARGS) install PREFIX=$(PREFIX) $(SHIPCC)

# tar: tar.c 2.9 of 05/28/84, System III with the changes of Zilog; ccvm, the libc of the system
tar.o: tar.c
	$(CCVM) $(CFLAGS) -c $(INC) tar.c

tar: crt0-tar.o tar.o $(LIBC_SYS)
	$(LD) -e start -o $@ crt0-tar.o tar.o $(LIBC_SYS)

crt0-tar.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh `expr $@ : 'crt0-\(.*\).s'` > $@

crt0-tar.o: crt0-tar.s

crt0-tar.o:
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ `echo $@ | sed -e 's/\.o$$/.s/'`; fi

/lib/libc.a /lib/slibc.a /lib/scrt0.o:

install: $(PROGS)
	sh ../../mkdirs.sh $(PREFIX)/bin $(PREFIX)/etc
	cp tar        $(PREFIX)/bin/tar     ; $(STRIP) $(PREFIX)/bin/tar ; chmod 755 $(PREFIX)/bin/tar
	cp dumpdir.sh $(PREFIX)/etc/dumpdir ; chmod 4755 $(PREFIX)/etc/dumpdir

clean:
	rm -f $(PROGS) tar.o crt0-tar.o crt0-tar.s

.PHONY: all shipped shipinstall install clean
