# sccs: the SCCS of System III (usr/src/cmd/sccs), in its layout: src (the commands), lib (comobj, its Makefile names
# WEGA's changes), hdr, help.d (the help files of the command help); this Makefile in place of sccs.mk. WEGA has no vc.
# WEGA's own source control is not SCCS: src/cmd/zsc.
#   what (System III src/what.c with the WEGA sccsid); sccsdiff (the script, with the WEGA sccsid);
#   bdiff, comb, help, unget (with the link sact): the commands of 01/83; admin, rmchg (with the links cdc and rmdel) of 05/29/84 (ZEUS 3.21); get, delta, prs, val of 05/84 (the update of ZEUS 3.21),
#   with their symbols (ld -X; the name of the object is that of the temporary file of cc). The sccsid in place of
#   SCCSID(), setret(Fjmp) for setjmp(Fjmp) (fatal.h); the other changes in compare/<command>/SYSIII.md.
#
#   make              build
#   make install PREFIX=dir
#   make clean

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
CFLAGS = -O -DSHIPPED
CFLAGS84 = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
# the libc of the system with the gets of 05/84
LIBPW = /usr/lib/libPW.a
COMOBJ = lib/comobj.a
SUBDIRS = help.d

all: what admin bdiff comb delta get help prs rmchg unget val
	for d in $(SUBDIRS) ; do cd $$d ; $(MAKE) all ; cd .. ; done

what: what.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) what.o $(LIBPW) $(LIBC)

admin: admin.o comobjm.t/lib/comobj.a $(LIBC)
	$(LD) -e start -o $@ $(CRT0) admin.o comobjm.t/lib/comobj.a $(LIBPW) $(LIBC)

admin.o: src/admin.c hdr/defines.h hdr/had.h
	$(CC) $(CFLAGS84) -c $(INC) src/admin.c

bdiff: bdiff.o $(COMOBJ) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) bdiff.o $(COMOBJ) $(LIBPW) $(LIBC)

bdiff.o: src/bdiff.c hdr/defines.h hdr/had.h
	$(CC) $(CFLAGS) -I../../head -c $(INC) src/bdiff.c

comb: comb.o $(COMOBJ) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) comb.o $(COMOBJ) $(LIBPW) $(LIBC)

comb.o: src/comb.c hdr/defines.h hdr/had.h
	$(CC) $(CFLAGS) -I../../head -c $(INC) src/comb.c

delta: delta.o lib/comobj.a $(LIBC)
	$(LD) -X -e start -o $@ $(CRT0) delta.o lib/comobj.a $(LIBPW) $(LIBC)

delta.o: src/delta.c hdr/defines.h hdr/had.h
	$(CC) $(CFLAGS84) -c $(INC) src/delta.c

get: get.o lib/comobj.a $(LIBC)
	$(LD) -X -e start -o $@ $(CRT0) get.o lib/comobj.a $(LIBPW) $(LIBC)

get.o: src/get.c hdr/defines.h hdr/had.h
	$(CC) $(CFLAGS84) -c $(INC) src/get.c

help: help.o $(COMOBJ) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) help.o $(COMOBJ) $(LIBPW) $(LIBC)

help.o: src/help.c hdr/defines.h hdr/had.h
	$(CC) $(CFLAGS) -I../../head -c $(INC) src/help.c

prs: prs.o lib/comobj.a $(LIBC)
	$(LD) -X -e start -o $@ $(CRT0) prs.o lib/comobj.a $(LIBPW) $(LIBC)

prs.o: src/prs.c hdr/defines.h hdr/had.h
	$(CC) $(CFLAGS84) -c $(INC) src/prs.c

rmchg: rmchg.o comobjm.t/lib/comobj.a $(LIBC)
	$(LD) -e start -o $@ $(CRT0) rmchg.o comobjm.t/lib/comobj.a $(LIBPW) $(LIBC)

rmchg.o: src/rmchg.c hdr/defines.h hdr/had.h
	$(CC) $(CFLAGS84) -c $(INC) src/rmchg.c

unget: unget.o $(COMOBJ) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) unget.o $(COMOBJ) $(LIBPW) $(LIBC)

unget.o: src/unget.c hdr/defines.h hdr/had.h
	$(CC) $(CFLAGS) -I../../head -c $(INC) src/unget.c

val: val.o lib/comobj.a $(LIBC)
	$(LD) -X -e start -o $@ $(CRT0) val.o lib/comobj.a $(LIBPW) $(LIBC)

val.o: src/val.c hdr/defines.h hdr/had.h
	$(CC) $(CFLAGS84) -c $(INC) src/val.c

# the modules of lib
COMODS = auxf chkid chksid date_ab date_ba del_ab del_ba dodelt dofile dohist doie dolist eqsid flushto fmterr getline logname \
	newstats permiss pf_ab putline rdmod setup sid_ab sid_ba sidtoser sinit stats_ab

comobjm.t/lib/comobj.a: FORCE
	for f in $(COMODS) ; do cp lib/$$f.c comobjm.t/lib/$$f.c ; done
	cp lib/Makefile comobjm.t/lib ; cp hdr/defines.h hdr/had.h comobjm.t/hdr
	cd comobjm.t/lib ; $(MAKE) SRCTOP=../../../../../.. VARIANT=$(VARIANT) CC=$(CC) comobj.a

lib/comobj.a: FORCE
	cd lib ; $(MAKE) VARIANT=$(VARIANT) CC=$(CC) comobj.a

FORCE:

# macros.h (src/head) declares Statbuf: the bss of the original has it
what.o: src/what.c
	$(CC) $(CFLAGS) -I../../head -c $(INC) src/what.c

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
	rm -f what what.o
	for p in admin bdiff comb delta get help prs rmchg unget val ; do rm -f $$p $$p.o ; done
	for f in $(COMODS) ; do rm -f comobjm.t/lib/$$f.c comobjm.t/lib/$$f.o ; done
	rm -f comobjm.t/lib/Makefile comobjm.t/lib/comobj.a comobjm.t/hdr/defines.h comobjm.t/hdr/had.h

.PHONY: all install clean FORCE

# the library of /lib is not made here
/lib/libc.a:
