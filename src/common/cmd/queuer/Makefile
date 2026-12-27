# queuer: the files of the spooler queue in /usr/spool/queuer (no source in System III, Plexus or 4.4BSD): config (the
# configuration of dqueuer) and logfile (empty), and the programs of ZEUS 3.21 (05/84; no source known, written from the
# binaries): dqueuer (etc/dqueuer), xq (usr/bin/xq) and nq (usr/bin/nq, its hard link usr/bin/lpr), with the modules
# acfdigest, icom, misc and summary in common. Split I/D.
#
#   make                       build ./dqueuer, ./xq and ./nq
#   make install PREFIX=dir    install dir/etc/dqueuer, dir/usr/bin/xq, dir/usr/bin/nq (4751; lpr a link of nq) and below dir/usr/spool/queuer (config mode 664, logfile mode 640)

# the make rules (.c.o) and $(CC): the cc of the system
# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = cc
# the libc of the system
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
SHELL = /bin/sh

# the system (-DWEGA, -DZEUS; ../../../Makefile): the objects depend on vdef (vdef.sh)
VDEF = -DWEGA
LD = ld
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip

# the modules shared with nq and xq: acfdigest icom misc
DQOBJ = dqueuer.o qparse.o backmgr.o summary.o acfdigest.o icom.o misc.o

# the modules of xq
XQOBJ = xq.o acfdigest.o summary.o icom.o misc.o

# the modules of nq: the get of 11/18/83
NQOBJ = nq.o acfdigest.o icom.o misc.o

all: dqueuer xq nq

dqueuer: $(DQOBJ) $(LIBC)
	$(LD) -i -e start -o $@ $(CRT0) $(DQOBJ) $(LIBC)

.c.o:
	$(CC) $(CFLAGS) $(VDEF) -c $(INC) $<

$(DQOBJ) xq.o nq.o: queuer.h vdef

xq: $(XQOBJ)
	$(LD) -i -e start -o $@ $(CRT0) $(XQOBJ) $(LIBC)

nq: $(NQOBJ)
	$(LD) -i -e start -o $@ $(CRT0) $(NQOBJ) $(LIBC)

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

# the library of the system
/lib/libc.a:

clean:
	rm -f acfdigest.o backmgr.o dqueuer.o icom.o misc.o nq.o qparse.o summary.o xq.o dqueuer xq nq vdef

.PHONY: all install clean
