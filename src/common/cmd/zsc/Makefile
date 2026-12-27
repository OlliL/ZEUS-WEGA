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
LD = ld
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o

all: chkwhat chkout chkin

chkwhat: chkwhat.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) chkwhat.o $(LIBC)

chkwhat.o: chkwhat.c
	$(CC) $(CFLAGS) -c $(INC) chkwhat.c

chkout: chkout.o chkout-com.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) chkout.o chkout-com.o $(LIBC)

chkout.o: chkout.c chkout.h
	$(CC) $(CFLAGS) -c $(INC) chkout.c

chkout-com.o: common.c chkout.h
	cp common.c chkout-com.c ; $(CC) $(CFLAGS) -DCHKOUT -c $(INC) chkout-com.c ; rm -f chkout-com.c

chkin: chkin.o chkin-com.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) chkin.o chkin-com.o $(LIBC)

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
	rm -f chkwhat chkwhat.o chkout chkout.o chkout-com.o chkin chkin.o chkin-com.o

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a /lib/slibc.a:
