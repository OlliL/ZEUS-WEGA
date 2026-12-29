# queuer: the files of the spooler queue in /usr/spool/queuer (no source in System III, Plexus or 4.4BSD): config (the
# configuration of dqueuer) and logfile (empty), and the programs of ZEUS 3.21 (05/84; no source known, written from the
# binaries): dqueuer (etc/dqueuer), xq (usr/bin/xq) and nq (usr/bin/nq, its hard link usr/bin/lpr), with the modules
# acfdigest, icom, misc and summary in common. ccvq: the shipped passes with the codgen of OLD_D65; split I/D; the libc of
# the system.
#
#   make                       build ./dqueuer, ./xq and ./nq
#   make install PREFIX=dir    install dir/etc/dqueuer, dir/usr/bin/xq, dir/usr/bin/nq (4751; lpr a link of nq) and below dir/usr/spool/queuer (config mode 664, logfile mode 640)

# the make rules (.c.o) and $(CC): the shipped cc of WEGA 3.1 (vw, increment 205)
# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = ccvw
# the libc of the system
LIBC = ../../lib/libc/build/nonseg/libc.a
SHELL = /bin/sh

CCVQ = ccvq
# the system (-DWEGA, -DZEUS; ../../../Makefile): the objects depend on vdef (vdef.sh)
VDEF = -DWEGA
CAS = casvw
LD = ldvw
CFLAGS = -O
PREFIX = /
STRIP = strip
CRT = ../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o), copied by the cp of the guest
# ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =

# the modules shared with nq and xq: acfdigest icom misc
DQOBJ = dqueuer.o qparse.o backmgr.o summary.o acfdigest.o icom.o misc.o

# the modules of xq
XQOBJ = xq.o acfdigest.o summary.o icom.o misc.o

# the modules of nq: the get of 11/18/83
NQOBJ = nq.o acfdigest.o icom.o misc.o

all: dqueuer xq nq

dqueuer: crt0.o $(DQOBJ) $(LIBC)
	$(LD) -i -e start -o $@ crt0.o $(DQOBJ) $(LIBC)

crt0.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh dqueuer > $@

crt0.o: crt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0.s; fi

.c.o:
	$(CCVQ) $(CFLAGS) $(VDEF) -c $(INC) $<

$(DQOBJ) xq.o nq.o: queuer.h vdef

xq: crt0-xq.o $(XQOBJ)
	$(LD) -i -e start -o $@ crt0-xq.o $(XQOBJ) $(LIBC)

crt0-xq.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh xq > $@

crt0-xq.o: crt0-xq.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-xq.s; fi

nq: crt0-nq.o $(NQOBJ)
	$(LD) -i -e start -o $@ crt0-nq.o $(NQOBJ) $(LIBC)

crt0-nq.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh nq > $@

crt0-nq.o: crt0-nq.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-nq.s; fi

vdef: FORCE
	sh ../../../vdef.sh '$(VDEF)'

FORCE:

install: dqueuer xq nq
	sh ../../../mkdirs.sh $(PREFIX)/etc
	cp dqueuer $(PREFIX)/etc/dqueuer ; $(STRIP) $(PREFIX)/etc/dqueuer ; chmod 700 $(PREFIX)/etc/dqueuer
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin
	rm -f $(PREFIX)/usr/bin/xq ; cp xq $(PREFIX)/usr/bin/xq ; $(STRIP) $(PREFIX)/usr/bin/xq ; chmod 4751 $(PREFIX)/usr/bin/xq
	rm -f $(PREFIX)/usr/bin/nq $(PREFIX)/usr/bin/lpr ; cp nq $(PREFIX)/usr/bin/nq ; $(STRIP) $(PREFIX)/usr/bin/nq ; chmod 4751 $(PREFIX)/usr/bin/nq
	ln $(PREFIX)/usr/bin/nq $(PREFIX)/usr/bin/lpr
	sh ../../../mkdirs.sh $(PREFIX)/usr/spool/queuer
	sh ../../etc/sys.sh $(VARIANT) < config > $(PREFIX)/usr/spool/queuer/config ; chmod 664 $(PREFIX)/usr/spool/queuer/config
	cp logfile $(PREFIX)/usr/spool/queuer/logfile ; chmod 640 $(PREFIX)/usr/spool/queuer/logfile

# make shipped: LIBC=/lib/libc.a, the library of the guest
/lib/libc.a:

clean:
	rm -f acfdigest.o backmgr.o crt0-nq.o crt0-xq.o crt0.o dqueuer.o icom.o misc.o nq.o qparse.o summary.o xq.o crt0.s crt0-xq.s crt0-nq.s dqueuer xq nq vdef

.PHONY: all install clean
