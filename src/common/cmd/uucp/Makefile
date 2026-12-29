# uucp: the programs of ZEUS 3.21 (System III's uucp with the changes of Zilog; the sources of System III, the changes written
# from the binaries), its scripts uupick, uuto, uuclear and uustart and the files of /usr/lib/uucp and /usr/spool/uucp that
# System III's uucp.mk copies. The programs only WEGA has (uusend, uusetty) and its files L-cmds and SQFILE are in
# ../../../wega/cmd/uucp.
#
# ZEUS built the modules three times: on 07/29/83 (uuname, uuclean: ccv1, libc-v9), on 05/26/84 (uulog, uustat, uusub, uucp,
# uux: ccvm, the libc of the system) and on 05/31/84 (uuxqt, uucico: the same, with a DEBUG macro that flushes stderr,
# -DDBFLUSH). The sources are the same in all three, only the SCCS stamps differ: the file stands and stand.sh, which makes the
# objects of the first and the last build in s83 and s31.
#
#   make install PREFIX=dir    install below dir/ (the modes of ZEUS 3.21, but 4555 for 4111:
#                              the owner of a tree must be able to read the programs)

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)
# the same from s83 and s31
INCS = -I.. -I../$(SRCTOP)/$(VARIANT)/head -I../$(SRCTOP)/common/head

SHELL = /bin/sh
CCV1 = ccv1
CCVM = ccvm
CAS = casvw
LD = ldvw
CFLAGS = -O
# the system (../../../Makefile: -DWEGA, -DZEUS): the ZEUS programs empty TZ, their libc then takes the zone of the kernel; the libc of
# WEGA would take EST, so the build for WEGA leaves TZ as it is
VDEF = -DWEGA
PREFIX = /
STRIP = strip
# the libc of the system
LIBC = ../../lib/libc/build/nonseg/libc.a
LIBC_V9 = ../../../../old/lib/libc-v9.a
CRT = ../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o), copied by the cp of the guest
# ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =

PROGS = uuname uuclean uulog uustat uusub uucp uux uuxqt uucico

# vdef: the system of the last build (vdef.sh); no source has an #ifdef of it, but the headers of the two systems differ (sys/param.h, ...)
HDR = uucp.h uust.h uusub.h pk.h pk.p vdef

# the modules in the order of the original programs
UUNAMEO = s83/uuname.o s83/uucpname.o s83/uucpdefs.o
UUCLEANO = s83/uucpdefs.o s83/uuclean.o s83/gnamef.o s83/prefix.o s83/mailst.o s83/getpwinfo.o s83/getargs.o
UULOGO = uucpdefs.o uulog.o prefix.o xqt.o ulockf.o gnamef.o assert.o
UUSTATO = uucpdefs.o uustat.o gnamef.o getpwinfo.o us_open.o lastpart.o cpmv.o
UUSUBO = uucpdefs.o uusub.o getpwinfo.o us_open.o xqt.o uidset.o
UUCPO = uucpdefs.o uucp.o gwd.o chkpth.o getargs.o logent.o uucpname.o versys.o us_crs.o us_open.o assert.o cpmv.o expfile.o \
	gename.o getpwinfo.o lastpart.o prefix.o shio.o ulockf.o xqt.o uidset.o
UUXO = uucpdefs.o uux.o gwd.o anyread.o chkpth.o getargs.o getprm.o logent.o uucpname.o versys.o assert.o cpmv.o expfile.o \
	gename.o getpwinfo.o lastpart.o prefix.o shio.o ulockf.o xqt.o uidset.o
UUXQTO = s31/uucpdefs.o s31/uuxqt.o s31/mailst.o s31/getprm.o s31/gnamef.o s31/logent.o s31/uucpname.o s31/chkpth.o \
	s31/getargs.o s31/anyread.o s31/assert.o s31/cpmv.o s31/expfile.o s31/gename.o s31/getpwinfo.o s31/lastpart.o \
	s31/prefix.o s31/shio.o s31/ulockf.o s31/xqt.o s31/uidset.o
UUCICOO = s31/uucpdefs.o s31/cico.o s31/conn.o s31/cntrl.o s31/pk0.o s31/pk1.o s31/gio.o s31/anyread.o s31/anlwrk.o \
	s31/chkpth.o s31/getargs.o s31/gnamef.o s31/gnsys.o s31/gnxseq.o s31/imsg.o s31/logent.o s31/sysacct.o s31/systat.o \
	s31/versys.o s31/mailst.o s31/uucpname.o s31/us_rrs.o s31/us_sst.o s31/us_open.o s31/ub_sst.o s31/setline.o \
	s31/assert.o s31/cpmv.o s31/expfile.o s31/gename.o s31/getpwinfo.o s31/lastpart.o s31/prefix.o s31/shio.o \
	s31/ulockf.o s31/xqt.o s31/uidset.o s31/pkon.o

M83 = uuname uuclean uucpname uucpdefs gnamef prefix mailst getpwinfo getargs
M31 = uucpdefs uuxqt cico conn cntrl pk0 pk1 gio anyread anlwrk chkpth getargs getprm gnamef gnsys gnxseq imsg logent \
	sysacct systat versys mailst uucpname us_rrs us_sst us_open ub_sst setline assert cpmv expfile gename getpwinfo \
	lastpart prefix shio ulockf xqt uidset pkon
SRC83 = uuname.c uuclean.c uucpname.c uucpdefs.c gnamef.c prefix.c mailst.c getpwinfo.c getargs.c
SRC31 = uucpdefs.c uuxqt.c cico.c conn.c cntrl.c pk0.c pk1.c gio.c anyread.c anlwrk.c chkpth.c getargs.c getprm.c gnamef.c \
	gnsys.c gnxseq.c imsg.c logent.c sysacct.c systat.c versys.c mailst.c uucpname.c us_rrs.c us_sst.c us_open.c \
	ub_sst.c setline.c assert.c cpmv.c expfile.c gename.c getpwinfo.c lastpart.c prefix.c shio.c ulockf.c xqt.c \
	uidset.c pkon.c

all: $(PROGS)

.c.o:
	$(CCVM) $(CFLAGS) -c $(INC) $<

$(UULOGO) uustat.o lastpart.o cpmv.o us_open.o getpwinfo.o uusub.o uidset.o $(UUCPO) uux.o anyread.o getprm.o: $(HDR)

vdef: FORCE
	sh ../../../vdef.sh '$(VDEF)'

FORCE:

s83/done: $(SRC83) $(HDR) stands stand.sh
	sh stand.sh s83 "$(CCV1)" "$(CFLAGS)" "$(INCS)" $(M83)
	echo done > $@

s31/done: $(SRC31) $(HDR) stands stand.sh
	sh stand.sh s31 "$(CCVM)" "$(CFLAGS) -DDBFLUSH" "$(INCS)" $(M31)
	echo done > $@

uuname: crt0-uuname.o s83/done $(LIBC_V9)
	$(LD) -e start -o $@ crt0-uuname.o $(UUNAMEO) $(LIBC_V9)

uuclean: crt0-uuclean.o s83/done $(LIBC_V9)
	$(LD) -e start -o $@ crt0-uuclean.o $(UUCLEANO) $(LIBC_V9)

uulog: crt0-uulog.o $(UULOGO) $(LIBC)
	$(LD) -e start -o $@ crt0-uulog.o $(UULOGO) $(LIBC)

uustat: crt0-uustat.o $(UUSTATO) $(LIBC)
	$(LD) -e start -o $@ crt0-uustat.o $(UUSTATO) $(LIBC)

uusub: crt0-uusub.o $(UUSUBO) $(LIBC)
	$(LD) -e start -o $@ crt0-uusub.o $(UUSUBO) $(LIBC)

uucp: crt0-uucp.o $(UUCPO) $(LIBC)
	$(LD) -i -e start -o $@ crt0-uucp.o $(UUCPO) $(LIBC)

uux: crt0-uux.o $(UUXO) $(LIBC)
	$(LD) -e start -o $@ crt0-uux.o $(UUXO) $(LIBC)

uuxqt: crt0-uuxqt.o s31/done $(LIBC)
	$(LD) -i -e start -o $@ crt0-uuxqt.o $(UUXQTO) $(LIBC)

uucico: crt0-uucico.o s31/done $(LIBC)
	$(LD) -i -e start -o $@ crt0-uucico.o $(UUCICOO) $(LIBC)

crt0-uuname.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh uuname > $@

crt0-uuclean.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh uuclean > $@

crt0-uulog.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh uulog > $@

crt0-uustat.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh uustat > $@

crt0-uusub.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh uusub > $@

crt0-uucp.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh uucp > $@

crt0-uux.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh uux > $@

crt0-uuxqt.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh uuxqt > $@

crt0-uucico.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh uucico > $@

crt0-uuname.o: crt0-uuname.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-uuname.s; fi

crt0-uuclean.o: crt0-uuclean.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-uuclean.s; fi

crt0-uulog.o: crt0-uulog.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-uulog.s; fi

crt0-uustat.o: crt0-uustat.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-uustat.s; fi

crt0-uusub.o: crt0-uusub.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-uusub.s; fi

crt0-uucp.o: crt0-uucp.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-uucp.s; fi

crt0-uux.o: crt0-uux.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-uux.s; fi

crt0-uuxqt.o: crt0-uuxqt.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-uuxqt.s; fi

crt0-uucico.o: crt0-uucico.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-uucico.s; fi

install: $(PROGS)
	sh ../../../mkdirs.sh $(PREFIX)/bin $(PREFIX)/usr/lib/uucp $(PREFIX)/usr/spool/uucp
	for p in uuname uulog uustat uucp uux ; do \
		rm -f $(PREFIX)/bin/$$p ; cp $$p $(PREFIX)/bin/$$p ; $(STRIP) $(PREFIX)/bin/$$p ; chmod 4555 $(PREFIX)/bin/$$p ; \
	done
	for p in uupick uuto ; do \
		rm -f $(PREFIX)/bin/$$p ; cp $$p.sh $(PREFIX)/bin/$$p ; chmod 555 $(PREFIX)/bin/$$p ; \
	done
	for p in uusub uuxqt uucico ; do \
		rm -f $(PREFIX)/usr/lib/uucp/$$p ; cp $$p $(PREFIX)/usr/lib/uucp/$$p ; $(STRIP) $(PREFIX)/usr/lib/uucp/$$p ; \
		chmod 4555 $(PREFIX)/usr/lib/uucp/$$p ; \
	done
	cp uuclean $(PREFIX)/usr/lib/uucp/uuclean ; $(STRIP) $(PREFIX)/usr/lib/uucp/uuclean ; chmod 700 $(PREFIX)/usr/lib/uucp/uuclean
	cp uuclear.sh $(PREFIX)/usr/lib/uucp/uuclear ; chmod 700 $(PREFIX)/usr/lib/uucp/uuclear
	cp uustart.sh $(PREFIX)/usr/lib/uucp/uustart ; chmod 755 $(PREFIX)/usr/lib/uucp/uustart
	for f in L-devices L.sys ; do \
		rm -f $(PREFIX)/usr/lib/uucp/$$f ; sh ../../etc/sys.sh $(VARIANT) < $$f > $(PREFIX)/usr/lib/uucp/$$f ; \
	done
	for f in L-dialcodes USERFILE ; do \
		rm -f $(PREFIX)/usr/lib/uucp/$$f ; cp $$f $(PREFIX)/usr/lib/uucp/$$f ; \
	done
	cd $(PREFIX)/usr/lib/uucp ; chmod 600 L.sys L-dialcodes USERFILE ; chmod 644 L-devices
	sh ../../etc/sys.sh $(VARIANT) < remotelines > $(PREFIX)/usr/spool/uucp/remotelines ; chmod 664 $(PREFIX)/usr/spool/uucp/remotelines
	cp /dev/null $(PREFIX)/usr/spool/uucp/LOGFILE ; chmod 666 $(PREFIX)/usr/spool/uucp/LOGFILE

# make shipped: LIBC=/lib/libc.a, the library of the guest
/lib/libc.a:

clean:
	rm -f $(PROGS) vdef anyread.o assert.o chkpth.o cpmv.o expfile.o gename.o getargs.o getprm.o getpwinfo.o gnamef.o gwd.o lastpart.o \
		logent.o prefix.o shio.o uidset.o ulockf.o us_crs.o us_open.o uucpdefs.o uucpname.o uucp.o uulog.o uustat.o \
		uusub.o uux.o versys.o xqt.o
	rm -f crt0-uuname.o crt0-uuname.s crt0-uuclean.o crt0-uuclean.s crt0-uulog.o crt0-uulog.s crt0-uustat.o \
		crt0-uustat.s crt0-uusub.o crt0-uusub.s crt0-uucp.o crt0-uucp.s crt0-uux.o crt0-uux.s crt0-uuxqt.o \
		crt0-uuxqt.s crt0-uucico.o crt0-uucico.s
	rm -rf s83 s31

.PHONY: all install clean
