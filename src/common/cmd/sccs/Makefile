# sccs: the SCCS of System III (usr/src/cmd/sccs), in its layout: src (the commands), lib (comobj, its Makefile names
# WEGA's changes), hdr, help.d (the help files of the command help); this Makefile in place of sccs.mk. WEGA has no vc.
# WEGA's own source control is not SCCS: src/cmd/zsc.
#   what (System III src/what.c with the WEGA sccsid; ccv1, libPW, libc-v4.a); sccsdiff (the script, with the WEGA sccsid);
#   bdiff, comb, help, unget (with the link sact): the commands of 01/83 (ccv1, comobj-v1.a of ../../../../old/lib/oldcomobj,
#   libPW-v1.a, libc-v4.a); admin, rmchg (with the links cdc and rmdel) of 05/29/84 (ZEUS 3.21): ccvm,
#   comobjm.t/lib/comobj.a (the sources of lib by ccvm), the libPW of the system, the gets of 05/84 (libc-v22.a); get, delta, prs, val of 05/84 (the update of ZEUS 3.21):
#   ccvw, lib/comobj.a, libPW-v3.a, libc-v27.a, with their symbols (ld -X; the name of the object is that of the temporary file of cc). The sccsid in place of
#   SCCSID(), setret(Fjmp) for setjmp(Fjmp) (fatal.h); the other changes in compare/<command>/SYSIII.md. All byte-identical.
#
#   make              build
#   make install PREFIX=dir
#   make clean

# the make rules (.c.o) and $(CC): the shipped cc of WEGA 3.1 (vw, increment 205)
# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = ccvw
SHELL = /bin/sh

CCV1 = ccv1
CCVM = ccvm
CAS = casvw
LD = ldvw
CFLAGS = -O -I../../../../old/head/oldv7
CFLAGS84 = -O $(SHIP)
PREFIX = /
STRIP = strip
LIBC_V4 = ../../../../old/lib/libc-v4.a
LIBC_SYS = ../../lib/libc/build/nonseg/libc.a
# the libc of the system with the gets of 05/84
LIBC_GETS = ../../../../old/lib/libc-v22.a
LIBPW = ../../../../old/lib/libPW-v2.a
# get, delta, prs, val of the update (old/lib/oldlibc84, oldlibPW)
LIBC_V27 = ../../../../old/lib/libc-v27.a
LIBPW_V3 = ../../../../old/lib/libPW-v3.a
# libc-v27.a is not the same for ZEUS and WEGA (issue 763): linked anew when it changes; make shipped: empty, its libraries are paths of the guest
DEP_V27 = $(LIBC_V27) $(LIBPW_V3)
LIBPW_V1 = ../../../../old/lib/libPW-v1.a
LIBPW_SYS = ../../lib/libPW/build/nonseg/libPW.a
COMOBJ_V1 = ../../../../old/lib/comobj-v1.a
CRT = ../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =
SUBDIRS = help.d

all: what admin bdiff comb delta get help prs rmchg unget val
	for d in $(SUBDIRS) ; do cd $$d ; $(MAKE) all ; cd .. ; done

what: crt0-what.o what.o $(LIBC_V4)
	$(LD) -e start -o $@ crt0-what.o what.o $(LIBPW) $(LIBC_V4)

crt0-what.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh what > $@

crt0-what.o: crt0-what.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-what.s; fi

admin: crt0-admin.o admin.o comobjm.t/lib/comobj.a $(LIBC_GETS)
	$(LD) -e start -o $@ crt0-admin.o admin.o comobjm.t/lib/comobj.a $(LIBPW_SYS) $(LIBC_GETS)

crt0-admin.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh admin > $@

crt0-admin.o: crt0-admin.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-admin.s; fi

admin.o: src/admin.c hdr/defines.h hdr/had.h
	$(CCVM) $(CFLAGS84) -c $(INC) src/admin.c

bdiff: crt0-bdiff.o bdiff.o $(COMOBJ_V1) $(LIBC_V4)
	$(LD) -e start -o $@ crt0-bdiff.o bdiff.o $(COMOBJ_V1) $(LIBPW_V1) $(LIBC_V4)

crt0-bdiff.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh bdiff > $@

crt0-bdiff.o: crt0-bdiff.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-bdiff.s; fi

bdiff.o: src/bdiff.c hdr/defines.h hdr/had.h
	$(CCV1) $(CFLAGS) -I../../head -c $(INC) src/bdiff.c

comb: crt0-comb.o comb.o $(COMOBJ_V1) $(LIBC_V4)
	$(LD) -e start -o $@ crt0-comb.o comb.o $(COMOBJ_V1) $(LIBPW_V1) $(LIBC_V4)

crt0-comb.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh comb > $@

crt0-comb.o: crt0-comb.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-comb.s; fi

comb.o: src/comb.c hdr/defines.h hdr/had.h
	$(CCV1) $(CFLAGS) -I../../head -c $(INC) src/comb.c

delta: crt0-delta.o delta.o lib/comobj.a $(DEP_V27)
	if [ -d delta.t ]; then : ; else mkdir delta.t; fi ; cp crt0-delta.o delta.t/crt0.o ; cp delta.o delta.t/cc.651.o
	$(LD) -X -e start -o $@ delta.t/crt0.o delta.t/cc.651.o lib/comobj.a $(LIBPW_V3) $(LIBC_V27)

crt0-delta.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh delta > $@

crt0-delta.o: crt0-delta.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-delta.s; fi

delta.o: src/delta.c hdr/defines.h hdr/had.h
	$(CC) $(CFLAGS84) -c $(INC) src/delta.c

get: crt0-get.o get.o lib/comobj.a $(DEP_V27)
	if [ -d get.t ]; then : ; else mkdir get.t; fi ; cp crt0-get.o get.t/crt0.o ; cp get.o get.t/cc.151.o
	$(LD) -X -e start -o $@ get.t/crt0.o get.t/cc.151.o lib/comobj.a $(LIBPW_V3) $(LIBC_V27)

crt0-get.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh get > $@

crt0-get.o: crt0-get.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-get.s; fi

get.o: src/get.c hdr/defines.h hdr/had.h
	$(CC) $(CFLAGS84) -c $(INC) src/get.c

help: crt0-help.o help.o $(COMOBJ_V1) $(LIBC_V4)
	$(LD) -e start -o $@ crt0-help.o help.o $(COMOBJ_V1) $(LIBPW_V1) $(LIBC_V4)

crt0-help.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh help > $@

crt0-help.o: crt0-help.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-help.s; fi

help.o: src/help.c hdr/defines.h hdr/had.h
	$(CCV1) $(CFLAGS) -I../../head -c $(INC) src/help.c

prs: crt0-prs.o prs.o lib/comobj.a $(DEP_V27)
	if [ -d prs.t ]; then : ; else mkdir prs.t; fi ; cp crt0-prs.o prs.t/crt0.o ; cp prs.o prs.t/cc.489.o
	$(LD) -X -e start -o $@ prs.t/crt0.o prs.t/cc.489.o lib/comobj.a $(LIBPW_V3) $(LIBC_V27)

crt0-prs.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh prs > $@

crt0-prs.o: crt0-prs.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-prs.s; fi

prs.o: src/prs.c hdr/defines.h hdr/had.h
	$(CC) $(CFLAGS84) -c $(INC) src/prs.c

rmchg: crt0-rmchg.o rmchg.o comobjm.t/lib/comobj.a $(LIBC_GETS)
	$(LD) -e start -o $@ crt0-rmchg.o rmchg.o comobjm.t/lib/comobj.a $(LIBPW_SYS) $(LIBC_GETS)

crt0-rmchg.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh rmchg > $@

crt0-rmchg.o: crt0-rmchg.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-rmchg.s; fi

rmchg.o: src/rmchg.c hdr/defines.h hdr/had.h
	$(CCVM) $(CFLAGS84) -c $(INC) src/rmchg.c

unget: crt0-unget.o unget.o $(COMOBJ_V1) $(LIBC_V4)
	$(LD) -e start -o $@ crt0-unget.o unget.o $(COMOBJ_V1) $(LIBPW_V1) $(LIBC_V4)

crt0-unget.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh unget > $@

crt0-unget.o: crt0-unget.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-unget.s; fi

unget.o: src/unget.c hdr/defines.h hdr/had.h
	$(CCV1) $(CFLAGS) -I../../head -c $(INC) src/unget.c

val: crt0-val.o val.o lib/comobj.a $(DEP_V27)
	if [ -d val.t ]; then : ; else mkdir val.t; fi ; cp crt0-val.o val.t/crt0.o ; cp val.o val.t/cc.193.o
	$(LD) -X -e start -o $@ val.t/crt0.o val.t/cc.193.o lib/comobj.a $(LIBPW_V3) $(LIBC_V27)

crt0-val.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh val > $@

crt0-val.o: crt0-val.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-val.s; fi

val.o: src/val.c hdr/defines.h hdr/had.h
	$(CC) $(CFLAGS84) -c $(INC) src/val.c

# the modules of lib
COMODS = auxf chkid chksid date_ab date_ba del_ab del_ba dodelt dofile dohist doie dolist eqsid flushto fmterr getline logname \
	newstats permiss pf_ab putline rdmod setup sid_ab sid_ba sidtoser sinit stats_ab

comobjm.t/lib/comobj.a: FORCE
	for f in $(COMODS) ; do cp lib/$$f.c comobjm.t/lib/$$f.c ; done
	cp lib/Makefile comobjm.t/lib ; cp hdr/defines.h hdr/had.h comobjm.t/hdr
	cd comobjm.t/lib ; $(MAKE) SRCTOP=../../../../../.. VARIANT=$(VARIANT) CC=$(CCVM) comobj.a

lib/comobj.a: FORCE
	cd lib ; $(MAKE) VARIANT=$(VARIANT) CC=$(CC) comobj.a

FORCE:

# macros.h (src/head) declares Statbuf: the bss of the original has it
what.o: src/what.c
	$(CCV1) $(CFLAGS) -I../../head -c $(INC) src/what.c

install: what admin bdiff comb delta get help prs rmchg unget val
	for d in $(SUBDIRS) ; do cd $$d ; $(MAKE) install PREFIX=$(PREFIX) ; cd .. ; done
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin
	rm -f $(PREFIX)/usr/bin/what ; cp what $(PREFIX)/usr/bin/what ; $(STRIP) $(PREFIX)/usr/bin/what ; chmod 751 $(PREFIX)/usr/bin/what
	rm -f $(PREFIX)/usr/bin/sccsdiff ; cp src/sccsdiff $(PREFIX)/usr/bin/sccsdiff ; chmod 755 $(PREFIX)/usr/bin/sccsdiff
	rm -f $(PREFIX)/usr/bin/admin ; cp admin $(PREFIX)/usr/bin/admin ; $(STRIP) $(PREFIX)/usr/bin/admin ; chmod 751 $(PREFIX)/usr/bin/admin
	rm -f $(PREFIX)/usr/bin/bdiff ; cp bdiff $(PREFIX)/usr/bin/bdiff ; $(STRIP) $(PREFIX)/usr/bin/bdiff ; chmod 751 $(PREFIX)/usr/bin/bdiff
	rm -f $(PREFIX)/usr/bin/comb ; cp comb $(PREFIX)/usr/bin/comb ; $(STRIP) $(PREFIX)/usr/bin/comb ; chmod 751 $(PREFIX)/usr/bin/comb
	rm -f $(PREFIX)/usr/bin/delta ; cp delta $(PREFIX)/usr/bin/delta ; chmod 751 $(PREFIX)/usr/bin/delta
	rm -f $(PREFIX)/usr/bin/get ; cp get $(PREFIX)/usr/bin/get ; chmod 751 $(PREFIX)/usr/bin/get
	rm -f $(PREFIX)/usr/bin/help ; cp help $(PREFIX)/usr/bin/help ; $(STRIP) $(PREFIX)/usr/bin/help ; chmod 751 $(PREFIX)/usr/bin/help
	rm -f $(PREFIX)/usr/bin/prs ; cp prs $(PREFIX)/usr/bin/prs ; chmod 751 $(PREFIX)/usr/bin/prs
	rm -f $(PREFIX)/usr/bin/rmchg ; cp rmchg $(PREFIX)/usr/bin/rmchg ; $(STRIP) $(PREFIX)/usr/bin/rmchg ; chmod 751 $(PREFIX)/usr/bin/rmchg
	rm -f $(PREFIX)/usr/bin/cdc ; ln $(PREFIX)/usr/bin/rmchg $(PREFIX)/usr/bin/cdc
	rm -f $(PREFIX)/usr/bin/rmdel ; ln $(PREFIX)/usr/bin/rmchg $(PREFIX)/usr/bin/rmdel
	rm -f $(PREFIX)/usr/bin/unget ; cp unget $(PREFIX)/usr/bin/unget ; $(STRIP) $(PREFIX)/usr/bin/unget ; chmod 751 $(PREFIX)/usr/bin/unget
	rm -f $(PREFIX)/usr/bin/sact ; ln $(PREFIX)/usr/bin/unget $(PREFIX)/usr/bin/sact
	rm -f $(PREFIX)/usr/bin/val ; cp val $(PREFIX)/usr/bin/val ; chmod 751 $(PREFIX)/usr/bin/val

clean:
	for d in $(SUBDIRS) ; do cd $$d ; $(MAKE) clean ; cd .. ; done
	cd lib ; $(MAKE) clean
	rm -f what what.o crt0-what.s crt0-what.o
	for p in admin bdiff comb delta get help prs rmchg unget val ; do rm -f $$p $$p.o crt0-$$p.s crt0-$$p.o ; rm -rf $$p.t ; done
	for f in $(COMODS) ; do rm -f comobjm.t/lib/$$f.c comobjm.t/lib/$$f.o ; done
	rm -f comobjm.t/lib/Makefile comobjm.t/lib/comobj.a comobjm.t/hdr/defines.h comobjm.t/hdr/had.h

.PHONY: all install clean FORCE

# the library of /lib is not made here (make shipped)
/lib/libc.a:
