# fse: the full screen editor (Jens-Peter Redlich, Humboldt-Universitaet Berlin) and its documentation (/usr/doc/fse.doc).
# Built as the author meant it: the program is linked to fsen (not installed: the parameter block parm holds
# 1,2,3,4,5,6,7 as its mark), then fsepar, fseinst stripped to the setting of that block, fills it from termcap
# (terminal P8) and encrypts it in a copy, fse. fsepar is a program of the WEGA system that make runs itself
# (RUN: "wrun" under the emulator, empty on WEGA).
#
# fsc and fc: the compile helpers of fse (the same source but the compiler they run: fsc.c /bin/scc, fc.c /bin/cc); both
# segmented, fsc stripped with separate I and D, fc not stripped
#
#   make                       build fse, fsc and fc
#   make install PREFIX=dir    install fse, fsc and fc below dir/bin and the documentation below dir/usr/doc (mode 644)

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = scc
# the libraries and the scrt0.o of the system (3.21), not those of the root the tools run in
SLD = sld
SLIBC = ../../../common/lib/libc/build/seg/slibc.a
SCRT0 = ../../../common/lib/libc/build/seg/scrt0.o
STERMLIB = ../../../common/lib/libtermlib/build/seg/slibtermlib.a
CFLAGS = -O
PREFIX = /
OBJS = fsetty.o fseglob.o fsedmp.o fsetxt0.o fsetxt1.o fsetxt2.o fsemain.o

all: fse fsc fc

fsc.o: fsc.c fseerror.h system
	$(CC) -O $(SHIP) -c $(INC) fsc.c
fsc: fsc.o $(SCRT0) $(SLIBC)
	$(SLD) -z -s -i -e start -o fsc $(SCRT0) fsc.o $(SLIBC)

fc.o: fc.c fseerror.h system
	$(CC) -O $(SHIP) -c $(INC) fc.c
fc: fc.o $(SCRT0) $(SLIBC)
	$(SLD) -X -z -e start -o fc $(SCRT0) fc.o $(SLIBC)

fsen: $(OBJS) $(SCRT0) $(STERMLIB) $(SLIBC)
	$(SLD) -z -s -e start -o fsen $(SCRT0) $(OBJS) $(STERMLIB) $(SLIBC)

fsepar.o: fsepar.c fsetab.h
	$(CC) -O $(SHIP) -c $(INC) fsepar.c
fsepar: fsepar.o $(SCRT0) $(STERMLIB) $(SLIBC)
	$(SLD) -z -s -i -e start -o fsepar $(SCRT0) fsepar.o $(STERMLIB) $(SLIBC)

fse: fsen fsepar
	cp fsen fse
	$(RUN) ./fsepar fse

install: fse fsc fc
	sh ../../../mkdirs.sh $(PREFIX)/bin $(PREFIX)/usr/doc
	cp fse $(PREFIX)/bin/fse
	cp fsc $(PREFIX)/bin/fsc
	cp fc $(PREFIX)/bin/fc
	cp fse.doc $(PREFIX)/usr/doc/fse.doc ; chmod 644 $(PREFIX)/usr/doc/fse.doc

clean:
	rm -f $(OBJS) fsen fsepar fse fsc fc fsc.o fc.o fsepar.o

/lib/libc.a /lib/crt0.o /lib/slibc.a /lib/scrt0.o /usr/lib/slibtermlib.a:

.PHONY: all install clean
