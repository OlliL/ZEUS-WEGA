# zsc: the commands of ZSC, the Zilog Source Control (WEGA renamed it qcv, "Quellcodeverwaltung", by editing the binaries;
# qcv(5)): chkwhat, chkout, chkin; common.c is in both (chkout: -DCHKOUT).
# No common base with SCCS (src/cmd/sccs).
#
#   make              build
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
SHIP = -DSHIPPED

CC = cc
CAS = cas
LD = ld
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT = ../../lib/libc/nonseg/crt
# CRT0MODE=1: the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE = 1

all: chkwhat chkout chkin

chkwhat: crt0-chkwhat.o chkwhat.o $(LIBC)
	$(LD) -e start -o $@ crt0-chkwhat.o chkwhat.o $(LIBC)

crt0-chkwhat.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh chkwhat > $@

crt0-chkwhat.o: crt0-chkwhat.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-chkwhat.s; fi

chkwhat.o: chkwhat.c
	$(CC) $(CFLAGS) -c $(INC) chkwhat.c

chkout: crt0-chkout.o chkout.o chkout-com.o $(LIBC)
	$(LD) -e start -o $@ crt0-chkout.o chkout.o chkout-com.o $(LIBC)

crt0-chkout.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh chkout > $@

crt0-chkout.o: crt0-chkout.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-chkout.s; fi

chkout.o: chkout.c chkout.h
	$(CC) $(CFLAGS) -c $(INC) chkout.c

chkout-com.o: common.c chkout.h
	cp common.c chkout-com.c ; $(CC) $(CFLAGS) -DCHKOUT -c $(INC) chkout-com.c ; rm -f chkout-com.c

chkin: crt0-chkin.o chkin.o chkin-com.o $(LIBC)
	$(LD) -e start -o $@ crt0-chkin.o chkin.o chkin-com.o $(LIBC)

crt0-chkin.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh chkin > $@

crt0-chkin.o: crt0-chkin.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-chkin.s; fi

chkin.o: chkin.c chkout.h
	$(CC) -O $(SHIP) -c $(INC) chkin.c

chkin-com.o: common.c chkout.h
	cp common.c chkin-com.c ; $(CC) -O $(SHIP) -c $(INC) chkin-com.c ; rm -f chkin-com.c

install: chkwhat chkout chkin
	sh ../../../mkdirs.sh $(PREFIX)/bin
	rm -f $(PREFIX)/bin/chkwhat ; cp chkwhat $(PREFIX)/bin/chkwhat ; $(STRIP) $(PREFIX)/bin/chkwhat ; chmod 755 $(PREFIX)/bin/chkwhat
	rm -f $(PREFIX)/bin/chkout ; cp chkout $(PREFIX)/bin/chkout ; $(STRIP) $(PREFIX)/bin/chkout ; chmod 751 $(PREFIX)/bin/chkout
	rm -f $(PREFIX)/bin/chkin ; cp chkin $(PREFIX)/bin/chkin ; $(STRIP) $(PREFIX)/bin/chkin ; chmod 751 $(PREFIX)/bin/chkin

clean:
	rm -f chkwhat chkwhat.o crt0-chkwhat.s crt0-chkwhat.o chkout chkout.o chkout-com.o crt0-chkout.s crt0-chkout.o chkin chkin.o chkin-com.o crt0-chkin.s crt0-chkin.o

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a /lib/slibc.a:
