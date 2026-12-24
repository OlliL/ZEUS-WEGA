# roff.d: the files of nroff and troff (../../../../zeus/cmd/roff): the terminal driving tables (terms.d, termv7.d), the troff width tables (fonts.d) and
# suftab, the table of the suffixes for the hyphenation (/usr/lib/suftab): suftabmake.c includes the tables of suftab.c and writes the file suftab
# (a program of the WEGA system, run by make: RUN is what runs it, "wrun" under the emulator, empty on WEGA itself).
# bldtab.c, def.nr.names, def.rq.names: the program that writes the tables of the requests and registers, made in zeus/cmd/roff.
#
#   make                       build suftab and the tables
#   make install PREFIX=dir    install below dir/usr/lib (mode 644)

# CCS: the program of the build (suftabmake)
# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CCS = ccvw
PREFIX = /
SUBDIRS = terms.d termv7.d fonts.d

all: suftab
	for d in $(SUBDIRS) ; do cd $$d ; $(MAKE) all ; cd .. ; done

suftab: suftabmake.c suftab.c
	$(CCS) $(SHIP) -o suftabmake $(INC) suftabmake.c
	$(RUN) ./suftabmake
	rm -f suftabmake

install: all
	sh ../../../../mkdirs.sh $(PREFIX)/usr/lib
	cp suftab $(PREFIX)/usr/lib/suftab ; chmod 644 $(PREFIX)/usr/lib/suftab
	for d in $(SUBDIRS) ; do cd $$d ; $(MAKE) install PREFIX=$(PREFIX) ; cd .. ; done

clean:
	rm -f suftabmake suftab a.out
	for d in $(SUBDIRS) ; do cd $$d ; $(MAKE) clean ; cd .. ; done

.PHONY: all install clean
