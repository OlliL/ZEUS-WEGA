# icp: /etc/icpcntrl (starts and stops the protocols of the ICP 8/01 and 8/02) and /etc/icpload (loads its kernel and its protocols) of ZEUS
# 3.21; no source known, written from the binaries. Both have the tables of icptab.c. icpcntrl: icpcntrl.c 2.1 of 07/29/83;
# icpload: icpload.c 2.9 of 05/27/84
#
#   make
#   make install PREFIX=dir
#   make clean

SHELL = /bin/sh

include ../../../common/cmd/Make.vars

VARIANT = zeus
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
VDEF = -DZEUS
LIBC = /lib/libc.a

PROGS = icpcntrl icpload

all: $(PROGS)

.SUFFIXES:

icpcntrl.o: icpcntrl.c icptab.h
	$(CC) $(CFLAGS) -c $(INC) icpcntrl.c

icpload.o: icpload.c icptab.h
	$(CC) $(CFLAGS) -c $(INC) icpload.c

# the tables, compiled for each of the two programs
icptab.o: icptab.c icptab.h
	$(CC) $(CFLAGS) -c $(INC) icptab.c

icptab1.o: icptab.c icptab.h
	cp icptab.c icptab1.c
	$(CC) $(CFLAGS) -c $(INC) icptab1.c
	rm -f icptab1.c

icpcntrl: icpcntrl.o icptab1.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) icpcntrl.o icptab1.o $(LIBC)

icpload: icpload.o icptab.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) icpload.o icptab.o $(LIBC)

/lib/libc.a:

install: $(PROGS)
	sh ../../../mkdirs.sh $(PREFIX)/etc
	cp icpcntrl $(PREFIX)/etc/icpcntrl ; $(STRIP) $(PREFIX)/etc/icpcntrl ; chmod 500 $(PREFIX)/etc/icpcntrl
	cp icpload $(PREFIX)/etc/icpload ; $(STRIP) $(PREFIX)/etc/icpload ; chmod 500 $(PREFIX)/etc/icpload

clean:
	rm -f $(PROGS) icpcntrl.o icpload.o icptab.o icptab1.o icptab1.c

.PHONY: all install clean
