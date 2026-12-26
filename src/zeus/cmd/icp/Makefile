# icp: /etc/icpcntrl (starts and stops the protocols of the ICP 8/01 and 8/02) and /etc/icpload (loads its kernel and its protocols) of ZEUS
# 3.21; no source known, written from the binaries. Both have the tables of icptab.c. icpcntrl: icpcntrl.c 2.1 of 07/29/83, ccv1, libc-v9
# (as uuclean, uuname); icpload: icpload.c 2.9 of 05/27/84, ccvq, the libc of the system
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
OLDV7 = -I$(SRCTOP)/../old/head/oldv7
LIBC_SYS = $(SRCTOP)/common/lib/libc/build/nonseg/libc.a
LIBC_V9 = $(SRCTOP)/../old/lib/libc-v9.a
CRT = $(SRCTOP)/common/lib/libc/nonseg/crt

PROGS = icpcntrl icpload

all: $(PROGS)

.SUFFIXES:

icpcntrl.o: icpcntrl.c icptab.h
	$(CCV1) $(CFLAGS) -c $(OLDV7) $(INC) icpcntrl.c

icpload.o: icpload.c icptab.h
	$(CCVQ) $(CFLAGS) -c $(INC) icpload.c

# the tables, each time by the compiler of the program: ccv1 puts the strings behind them, ccvq in front
icptab.o: icptab.c icptab.h
	$(CCVQ) $(CFLAGS) -c $(INC) icptab.c

icptab1.o: icptab.c icptab.h
	cp icptab.c icptab1.c
	$(CCV1) $(CFLAGS) -c $(OLDV7) $(INC) icptab1.c
	rm -f icptab1.c

icpcntrl: crt0-icpcntrl.o icpcntrl.o icptab1.o $(LIBC_V9)
	$(LD) -e start -o $@ crt0-icpcntrl.o icpcntrl.o icptab1.o $(LIBC_V9)

icpload: crt0-icpload.o icpload.o icptab.o $(LIBC_SYS)
	$(LD) -e start -o $@ crt0-icpload.o icpload.o icptab.o $(LIBC_SYS)

crt0-icpcntrl.s crt0-icpload.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh `expr $@ : 'crt0-\(.*\).s'` > $@

crt0-icpcntrl.o: crt0-icpcntrl.s
crt0-icpload.o: crt0-icpload.s

crt0-icpcntrl.o crt0-icpload.o:
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ `echo $@ | sed -e 's/\.o$$/.s/'`; fi

/lib/libc.a:

install: $(PROGS)
	sh ../../../mkdirs.sh $(PREFIX)/etc
	cp icpcntrl $(PREFIX)/etc/icpcntrl ; $(STRIP) $(PREFIX)/etc/icpcntrl ; chmod 500 $(PREFIX)/etc/icpcntrl
	cp icpload $(PREFIX)/etc/icpload ; $(STRIP) $(PREFIX)/etc/icpload ; chmod 500 $(PREFIX)/etc/icpload

clean:
	rm -f $(PROGS) icpcntrl.o icpload.o icptab.o icptab1.o icptab1.c crt0-icpcntrl.o crt0-icpcntrl.s crt0-icpload.o crt0-icpload.s

.PHONY: all install clean
