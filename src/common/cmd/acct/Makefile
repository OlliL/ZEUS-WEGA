# acct: the shell scripts of the accounting (/usr/lib/acct, as in System III's acct.mk: cp NAME.sh NAME; install -f /usr/lib/acct NAME; mode 750) and the table of holidays of the accounting (/usr/lib/acct/holidays): acct.mk of Plexus copies it (cp holidays.sh holidays; install); the file is the one of the WEGA root. Programs:
# the programs are those of ZEUS 3.21 (05/84): System III's sources with the sccsids of ZEUS, lib/a.a of
# System III's acct/lib (cat and regex, which only acctcom takes, as in libPW); acctcom lies in /bin as in ZEUS (WEGA 3.1:
# /usr/bin).
#
#   make install PREFIX=dir    install below dir/ (the modes of the WEGA root)

# the make rules (.c.o) and $(CC): the cc of the system
# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = cc
SHELL = /bin/sh

LD = ld
STRIP = strip
CFLAGS = -O
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
PREFIX = /
ACCTLIB = lib/a.a

all: acctdisk accton acctwtmp acctcon2 wtmpfix fwtmp acctdusg acctcms acctprc2 acctmerg acctprc1 acctcon1 acctcom

acctdisk: acctdisk.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) acctdisk.o $(LIBC)

acctdisk.o: acctdisk.c acctdef.h tacct.h
	$(CC) $(CFLAGS) -c $(INC) acctdisk.c

accton: accton.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) accton.o $(LIBC)

accton.o: accton.c
	$(CC) $(CFLAGS) -c $(INC) accton.c

acctwtmp: acctwtmp.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) acctwtmp.o $(LIBC)

acctwtmp.o: acctwtmp.c
	$(CC) $(CFLAGS) -c $(INC) acctwtmp.c

acctcon2: acctcon2.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) acctcon2.o $(LIBC)

acctcon2.o: acctcon2.c acctdef.h ctmp.h tacct.h
	$(CC) $(CFLAGS) -c $(INC) acctcon2.c

wtmpfix: wtmpfix.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) wtmpfix.o $(LIBC)

wtmpfix.o: wtmpfix.c
	$(CC) $(CFLAGS) -c $(INC) wtmpfix.c

fwtmp: fwtmp.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) fwtmp.o $(LIBC)

fwtmp.o: fwtmp.c
	$(CC) $(CFLAGS) -c $(INC) fwtmp.c

acctdusg: acctdusg.o $(ACCTLIB) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) acctdusg.o $(ACCTLIB) $(LIBC)

acctdusg.o: acctdusg.c
	$(CC) $(CFLAGS) -c $(INC) acctdusg.c

acctcms: acctcms.o $(ACCTLIB) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) acctcms.o $(ACCTLIB) $(LIBC)

acctcms.o: acctcms.c acctdef.h
	$(CC) $(CFLAGS) -c $(INC) acctcms.c

acctprc2: acctprc2.o $(ACCTLIB) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) acctprc2.o $(ACCTLIB) $(LIBC)

acctprc2.o: acctprc2.c acctdef.h ptmp.h tacct.h
	$(CC) $(CFLAGS) -c $(INC) acctprc2.c

acctmerg: acctmerg.o $(ACCTLIB) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) acctmerg.o $(ACCTLIB) $(LIBC)

acctmerg.o: acctmerg.c acctdef.h tacct.h
	$(CC) $(CFLAGS) -c $(INC) acctmerg.c

acctprc1: acctprc1.o $(ACCTLIB) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) acctprc1.o $(ACCTLIB) $(LIBC)

acctprc1.o: acctprc1.c acctdef.h ctmp.h ptmp.h
	$(CC) $(CFLAGS) -c $(INC) acctprc1.c

acctcon1: acctcon1.o $(ACCTLIB) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) acctcon1.o $(ACCTLIB) $(LIBC)

acctcon1.o: acctcon1.c acctdef.h ctmp.h
	$(CC) $(CFLAGS) -c $(INC) acctcon1.c

acctcom: acctcom.o $(ACCTLIB) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) acctcom.o $(ACCTLIB) $(LIBC)

acctcom.o: acctcom.c acctdef.h
	$(CC) $(CFLAGS) -c $(INC) acctcom.c

$(ACCTLIB): lib/pnpsplit.c lib/copyn.c lib/devtolin.c lib/expand.c lib/lintodev.c lib/namtouid.c lib/tmless.c lib/tmsecs.c lib/uidtonam.c lib/substr.c ../../lib/libPW/cat.c ../../lib/libPW/regex.c ../../lib/libPW/regcmp.c acctdef.h
	cd lib ; $(MAKE) a.a CC='$(CC)'

# the library of the system
/lib/libc.a:

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib/acct $(PREFIX)/bin
	rm -f $(PREFIX)/usr/lib/acct/acctdisk ; cp acctdisk $(PREFIX)/usr/lib/acct/acctdisk ; $(STRIP) $(PREFIX)/usr/lib/acct/acctdisk ; chmod 750 $(PREFIX)/usr/lib/acct/acctdisk
	rm -f $(PREFIX)/usr/lib/acct/accton ; cp accton $(PREFIX)/usr/lib/acct/accton ; $(STRIP) $(PREFIX)/usr/lib/acct/accton ; chmod 4750 $(PREFIX)/usr/lib/acct/accton
	rm -f $(PREFIX)/usr/lib/acct/acctwtmp ; cp acctwtmp $(PREFIX)/usr/lib/acct/acctwtmp ; $(STRIP) $(PREFIX)/usr/lib/acct/acctwtmp ; chmod 750 $(PREFIX)/usr/lib/acct/acctwtmp
	rm -f $(PREFIX)/usr/lib/acct/acctcon2 ; cp acctcon2 $(PREFIX)/usr/lib/acct/acctcon2 ; $(STRIP) $(PREFIX)/usr/lib/acct/acctcon2 ; chmod 750 $(PREFIX)/usr/lib/acct/acctcon2
	rm -f $(PREFIX)/usr/lib/acct/wtmpfix ; cp wtmpfix $(PREFIX)/usr/lib/acct/wtmpfix ; $(STRIP) $(PREFIX)/usr/lib/acct/wtmpfix ; chmod 750 $(PREFIX)/usr/lib/acct/wtmpfix
	rm -f $(PREFIX)/usr/lib/acct/fwtmp ; cp fwtmp $(PREFIX)/usr/lib/acct/fwtmp ; $(STRIP) $(PREFIX)/usr/lib/acct/fwtmp ; chmod 750 $(PREFIX)/usr/lib/acct/fwtmp
	rm -f $(PREFIX)/usr/lib/acct/acctdusg ; cp acctdusg $(PREFIX)/usr/lib/acct/acctdusg ; $(STRIP) $(PREFIX)/usr/lib/acct/acctdusg ; chmod 750 $(PREFIX)/usr/lib/acct/acctdusg
	rm -f $(PREFIX)/usr/lib/acct/acctcms ; cp acctcms $(PREFIX)/usr/lib/acct/acctcms ; $(STRIP) $(PREFIX)/usr/lib/acct/acctcms ; chmod 750 $(PREFIX)/usr/lib/acct/acctcms
	rm -f $(PREFIX)/usr/lib/acct/acctprc2 ; cp acctprc2 $(PREFIX)/usr/lib/acct/acctprc2 ; $(STRIP) $(PREFIX)/usr/lib/acct/acctprc2 ; chmod 750 $(PREFIX)/usr/lib/acct/acctprc2
	rm -f $(PREFIX)/usr/lib/acct/acctmerg ; cp acctmerg $(PREFIX)/usr/lib/acct/acctmerg ; $(STRIP) $(PREFIX)/usr/lib/acct/acctmerg ; chmod 750 $(PREFIX)/usr/lib/acct/acctmerg
	rm -f $(PREFIX)/usr/lib/acct/acctprc1 ; cp acctprc1 $(PREFIX)/usr/lib/acct/acctprc1 ; $(STRIP) $(PREFIX)/usr/lib/acct/acctprc1 ; chmod 750 $(PREFIX)/usr/lib/acct/acctprc1
	rm -f $(PREFIX)/bin/acctcom ; cp acctcom $(PREFIX)/bin/acctcom ; $(STRIP) $(PREFIX)/bin/acctcom ; chmod 750 $(PREFIX)/bin/acctcom
	rm -f $(PREFIX)/usr/lib/acct/acctcon1 ; cp acctcon1 $(PREFIX)/usr/lib/acct/acctcon1 ; $(STRIP) $(PREFIX)/usr/lib/acct/acctcon1 ; chmod 750 $(PREFIX)/usr/lib/acct/acctcon1
	for f in chargefee ckpacct dodisk lastlogin monacct nulladm prctmp prdaily prtacct remove sdisk shutacct startup turnacct ; do rm -f $(PREFIX)/usr/lib/acct/$$f ; cp $$f.sh $(PREFIX)/usr/lib/acct/$$f ; chmod 750 $(PREFIX)/usr/lib/acct/$$f ; done
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib/acct
	rm -f $(PREFIX)/usr/lib/acct/runacct ; sh ../../etc/sys.sh $(VARIANT) < runacct.sh > $(PREFIX)/usr/lib/acct/runacct ; chmod 750 $(PREFIX)/usr/lib/acct/runacct
	rm -f $(PREFIX)/usr/lib/acct/holidays ; sh ../../etc/sys.sh $(VARIANT) < holidays > $(PREFIX)/usr/lib/acct/holidays ; chmod 750 $(PREFIX)/usr/lib/acct/holidays

clean:
	rm -f acctdisk accton acctwtmp acctcon2 wtmpfix fwtmp acctdusg acctcms acctprc2 acctmerg acctprc1 acctcon1 acctcom
	rm -f acctcms.o acctcom.o acctcon1.o acctcon2.o acctdisk.o acctdusg.o acctmerg.o accton.o acctprc1.o acctprc2.o acctwtmp.o fwtmp.o wtmpfix.o
	cd lib ; $(MAKE) clean

.PHONY: all install clean
