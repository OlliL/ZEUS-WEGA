# uucp: the programs of BSD uucp (WEGA's uucp is BSD's: uuname.c of 4BSD with uucp.h of 3BSD, UNAME defined, UUCP
# /bin/uucp; uucpname.c alike in both; uulog and its modules of 3BSD: uucpdefs.h with the version string of WEGA and one
# Sysfiles entry, ulockf.c without lock() and its sccs string, rmlock keeps the result of unlink), built by the
# shipped cc with /lib/libc.a; and SQFILE (/usr/lib/uucp) and remotelines (/usr/spool/uucp) of the WEGA root, and the
# files of uucp in /usr/lib/uucp that System III's uucp.mk copies (cp $(UPATH)/L* $(UPATH)/USERFILE $(INSDIR); chmod
# 400 L.sys USERFILE); the files are those of the WEGA root. Of the programs uuname, uulog, uux, uusend, uucp,
# uuclean, uusetty and uuxqt are here yet (uusetty: setty.c of WEGA, written from the binary). uuclean: 32V uuclean.c
# and sdmail.c (the same in 3BSD and 4BSD). uucp: 3BSD uucp.c and logent.c with the modules of uux and the changes of
# WEGA (no sccs string of uucp.c; versys only without -e; the X line with User and Optns as R and S). uusend: the
# uusend.c of 2.11BSD (RECOVER) with the changes of WEGA (see the file; makedir: the default case first, a return
# behind exit). uux: 3BSD uux.c and modules with the changes of WEGA (fread/fwrite
# of stdin with the count in ret (no variable n), fprintf for the unknown flag, no expfile in the local receive, no sccs strings; gename: sprintf then fprintf; chkpth:
# DEBUG lines in chkperm, no ANYWRITE test, (char *)u in rdpth); uucp.h: PUBDIR /usr/spool/uucp/uucppublic.
#
#   make install PREFIX=dir    install below dir/ (the modes of the WEGA root)

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

PREFIX = /
CC = ccvw
CFLAGS = -O
STRIP = strip

all: uuname uulog uux uusend uucp uuclean uusetty uuxqt uucico

uuname: uuname.o uucpname.o
	$(CC) -o uuname $(INC) uuname.o uucpname.o

uulog: uulog.o prefix.o xqt.o ulockf.o gnamef.o
	$(CC) -o uulog $(INC) uulog.o prefix.o xqt.o ulockf.o gnamef.o

uulog.o: uulog.c uucp.h uucpdefs.h
	$(CC) $(CFLAGS) -c $(INC) uulog.c

prefix.o: prefix.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) prefix.c

xqt.o: xqt.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) xqt.c

ulockf.o: ulockf.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) ulockf.c

gnamef.o: gnamef.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) gnamef.c

UUXO = uux.o gwd.o anyread.o cpmv.o expfile.o gename.o getpwinfo.o index.o lastpart.o prefix.o shio.o ulockf.o xqt.o chkpth.o getargs.o getprm.o uucpname.o versys.o

UUCPO = uucp.o gwd.o cpmv.o expfile.o gename.o getpwinfo.o index.o lastpart.o prefix.o shio.o ulockf.o xqt.o chkpth.o getargs.o logent.o uucpname.o versys.o

uucp: $(UUCPO)
	$(CC) -o uucp $(INC) $(UUCPO)

uucp.o: uucp.c uucp.h uucpdefs.h
	$(CC) $(CFLAGS) -c $(INC) uucp.c

logent.o: logent.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) logent.c

# uuclean: 32V uuclean.c and sdmail.c (the same in 3BSD, 4BSD) with the modules of the others
UUCLEANO = uuclean.o gnamef.o prefix.o sdmail.o getpwinfo.o

uuclean: $(UUCLEANO)
	$(CC) -o uuclean $(INC) $(UUCLEANO)

uuclean.o: uuclean.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) uuclean.c

# uuxqt: 3BSD uuxqt.c with the changes of WEGA (cmdok reads the commands from /usr/lib/uucp/L-cmd, Cmds[] kept unused;
# PATH with /z/bin; notify only for a status not 0; stcico = 1 behind the S line of a remote output; sleep(5) in front of
# xuucico; fprintf for the unknown flag) and the modules of the 3BSD makefile, in its order
UUXQTO = uuxqt.o cpmv.o expfile.o gename.o getpwinfo.o index.o lastpart.o prefix.o shio.o ulockf.o xqt.o sdmail.o getprm.o gnamef.o logent.o uucpname.o

uuxqt: $(UUXQTO)
	$(CC) -o uuxqt $(INC) $(UUXQTO)

uuxqt.o: uuxqt.c uucp.h uucpdefs.h
	$(CC) $(CFLAGS) -c $(INC) uuxqt.c

# uusetty: setty.c (WEGA, D. Gierth 02/22/89; written from the binary, which is not stripped), shipped cc, /lib/libc.a
uusetty: setty.o
	$(CC) -o uusetty $(INC) setty.o

setty.o: setty.c uucp.h uucpdefs.h
	$(CC) $(CFLAGS) -c $(INC) setty.c

sdmail.o: sdmail.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) sdmail.c

# uucico: the modules of the 3BSD makefile, in its order (setret.h for setjmp.h)
UUCICOO = cico.o cntrl.o conn.o pk0.o pk1.o gio.o anyread.o sdmail.o pkon.o cpmv.o expfile.o gename.o getpwinfo.o index.o lastpart.o prefix.o shio.o ulockf.o xqt.o \
	anlwrk.o chkpth.o getargs.o gnamef.o gnsys.o gnxseq.o imsg.o logent.o sysacct.o systat.o uucpname.o

uucico: $(UUCICOO)
	$(CC) -o uucico $(INC) $(UUCICOO)

cico.o cntrl.o conn.o pk0.o pk1.o gio.o pkon.o anlwrk.o gnsys.o gnxseq.o imsg.o sysacct.o systat.o: uucp.h uucpdefs.h

cico.o: cico.c
	$(CC) $(CFLAGS) -c $(INC) cico.c

cntrl.o: cntrl.c
	$(CC) $(CFLAGS) -c $(INC) cntrl.c

conn.o: conn.c
	$(CC) $(CFLAGS) -c $(INC) conn.c

pk0.o: pk0.c pk.h
	$(CC) $(CFLAGS) -c $(INC) pk0.c

pk1.o: pk1.c pk.h
	$(CC) $(CFLAGS) -c $(INC) pk1.c

gio.o: gio.c pk.h
	$(CC) $(CFLAGS) -c $(INC) gio.c

pkon.o: pkon.c
	$(CC) $(CFLAGS) -c $(INC) pkon.c

anlwrk.o: anlwrk.c
	$(CC) $(CFLAGS) -c $(INC) anlwrk.c

gnsys.o: gnsys.c
	$(CC) $(CFLAGS) -c $(INC) gnsys.c

gnxseq.o: gnxseq.c
	$(CC) $(CFLAGS) -c $(INC) gnxseq.c

imsg.o: imsg.c
	$(CC) $(CFLAGS) -c $(INC) imsg.c

sysacct.o: sysacct.c
	$(CC) $(CFLAGS) -c $(INC) sysacct.c

systat.o: systat.c
	$(CC) $(CFLAGS) -c $(INC) systat.c

uusend: uusend.o
	$(CC) -o uusend $(INC) uusend.o

uusend.o: uusend.c
	$(CC) $(CFLAGS) -c $(INC) uusend.c

uux: $(UUXO)
	$(CC) -o uux $(INC) $(UUXO)

uux.o: uux.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) uux.c

gwd.o: gwd.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) gwd.c

anyread.o: anyread.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) anyread.c

cpmv.o: cpmv.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) cpmv.c

expfile.o: expfile.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) expfile.c

gename.o: gename.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) gename.c

getpwinfo.o: getpwinfo.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) getpwinfo.c

index.o: index.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) index.c

lastpart.o: lastpart.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) lastpart.c

shio.o: shio.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) shio.c

chkpth.o: chkpth.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) chkpth.c

getargs.o: getargs.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) getargs.c

getprm.o: getprm.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) getprm.c

versys.o: versys.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) versys.c

uuname.o: uuname.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) uuname.c

uucpname.o: uucpname.c uucp.h
	$(CC) $(CFLAGS) -c $(INC) uucpname.c

install: uuname uulog uux uusend uucp uuclean uusetty uuxqt uucico
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp uucp $(PREFIX)/bin/uucp ; $(STRIP) $(PREFIX)/bin/uucp ; chmod 555 $(PREFIX)/bin/uucp
	cp uusend $(PREFIX)/bin/uusend ; $(STRIP) $(PREFIX)/bin/uusend ; chmod 555 $(PREFIX)/bin/uusend
	cp uux $(PREFIX)/bin/uux ; $(STRIP) $(PREFIX)/bin/uux ; chmod 555 $(PREFIX)/bin/uux
	cp uulog $(PREFIX)/bin/uulog ; $(STRIP) $(PREFIX)/bin/uulog ; chmod 555 $(PREFIX)/bin/uulog
	cp uuname $(PREFIX)/bin/uuname ; $(STRIP) $(PREFIX)/bin/uuname ; chmod 555 $(PREFIX)/bin/uuname
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib/uucp
	cp uuclean $(PREFIX)/usr/lib/uucp/uuclean ; $(STRIP) $(PREFIX)/usr/lib/uucp/uuclean ; chmod 544 $(PREFIX)/usr/lib/uucp/uuclean
	cp uusetty $(PREFIX)/usr/lib/uucp/uusetty ; chmod 554 $(PREFIX)/usr/lib/uucp/uusetty
	cp uuxqt $(PREFIX)/usr/lib/uucp/uuxqt ; $(STRIP) $(PREFIX)/usr/lib/uucp/uuxqt ; chmod 555 $(PREFIX)/usr/lib/uucp/uuxqt
	cp uucico $(PREFIX)/usr/lib/uucp/uucico ; $(STRIP) $(PREFIX)/usr/lib/uucp/uucico ; chmod 555 $(PREFIX)/usr/lib/uucp/uucico
	rm -f $(PREFIX)/usr/lib/uucp/L-cmd ; cp L-cmd $(PREFIX)/usr/lib/uucp/L-cmd ; chmod 400 $(PREFIX)/usr/lib/uucp/L-cmd
	rm -f $(PREFIX)/usr/lib/uucp/L-devices ; sh ../../etc/sys.sh $(VARIANT) < L-devices > $(PREFIX)/usr/lib/uucp/L-devices ; chmod 400 $(PREFIX)/usr/lib/uucp/L-devices
	rm -f $(PREFIX)/usr/lib/uucp/L.sys ; sh ../../etc/sys.sh $(VARIANT) < L.sys > $(PREFIX)/usr/lib/uucp/L.sys ; chmod 400 $(PREFIX)/usr/lib/uucp/L.sys
	rm -f $(PREFIX)/usr/lib/uucp/USERFILE ; cp USERFILE $(PREFIX)/usr/lib/uucp/USERFILE ; chmod 400 $(PREFIX)/usr/lib/uucp/USERFILE
	rm -f $(PREFIX)/usr/lib/uucp/SQFILE ; cp SQFILE $(PREFIX)/usr/lib/uucp/SQFILE ; chmod 440 $(PREFIX)/usr/lib/uucp/SQFILE
	sh ../../../mkdirs.sh $(PREFIX)/usr/spool/uucp
	sh ../../etc/sys.sh $(VARIANT) < remotelines > $(PREFIX)/usr/spool/uucp/remotelines ; chmod 664 $(PREFIX)/usr/spool/uucp/remotelines

clean:
	rm -f uuname uulog uux uusend uucp uuclean uusetty uuxqt uucico anlwrk.o anyread.o chkpth.o cico.o cntrl.o conn.o cpmv.o expfile.o gename.o getargs.o getprm.o getpwinfo.o gio.o gnamef.o gnsys.o gnxseq.o gwd.o imsg.o index.o lastpart.o logent.o pk0.o pk1.o pkon.o prefix.o sdmail.o setty.o shio.o sysacct.o systat.o ulockf.o uuclean.o uucp.o uucpname.o uulog.o uuname.o uusend.o uux.o uuxqt.o versys.o xqt.o

.PHONY: all install clean
