# wega/cmd: the commands only of WEGA (increment 178; the others are in ../../common/cmd), in the V7 layout: a command with a
# single source file is a file here (its rules in Make.1), a command with several files has its own subdirectory with its own
# Makefile (BOOT0, doscopy, pburn, standalone, verify, copydisk, format, fse). The tools and libraries: Make.vars (the libraries
# of ../../common/lib).
#
#   make                       build everything
#   make install PREFIX=dir    install below dir (default /)
#   make shipped               everything with the shipped cc and scc (-DSHIPPED), as ../../common/cmd
#   make clean                 remove the objects and the programs

SHELL = /bin/sh

include Make.vars

PARTS = 1

SUBDIRS=	doscopy BOOT0 pburn standalone verify copydisk format fse

all: single subdirs

single:
	for p in $(PARTS) ; do $(MAKE) $(MAKEARGS) -f Make.$$p all || exit 1 ; done

.SUFFIXES:

.DEFAULT:
	@set +e ; for p in $(PARTS) ; do if grep "^$@:" Make.$$p >/dev/null ; then $(MAKE) -f Make.$$p $@ ; exit ; fi ; done ; echo "no part makes $@" ; exit 1

SHIPFLAGS = -O -DSHIPPED
# LINTINC: the lint libraries from the headers of /usr/include.
# SHIP: -DSHIPPED for the rules that do not take CFLAGS (empty in the byte-identical build; a variable of the command
# line, so every sub-make has it)
SHIPCC = PLZ= OLDV7= NOOPT=-DSHIPPED SHIP=-DSHIPPED LINTINC= CCS=cc CRT0MODE=1 CC=cc CCV0=cc CCV0P=cc CCV1=cc \
	CCV1P=cc CCV1L=cc CCV1J=cc CCVM=cc CCVQ=cc CCVZ=cc CFLAGS="$(SHIPFLAGS)" LIBC_V1=/lib/libc.a \
	LIBC_V2=/lib/libc.a LIBC_V3=/lib/libc.a LIBC_V4=/lib/libc.a LIBC_V6=/lib/libc.a LIBC_V10=/lib/libc.a \
	LIBC_V11=/lib/libc.a LIBC_V7=/lib/libc.a LIBC_V8=/lib/libc.a LIBC_V9=/lib/libc.a LIBC_V12=/lib/libc.a \
	LIBC_V13=/lib/libc.a LIBC_V15=/lib/libc.a LIBC_V16=/lib/libc.a LIBPW=/usr/lib/libPW.a \
	LIBPW_V1=/usr/lib/libPW.a TERMLIB=/usr/lib/libtermlib.a LIBCISAM=/usr/lib/libcisam.a SLIBC=/lib/slibc.a \
	SCRT0=/lib/scrt0.o

shipped:
	for p in $(PARTS) ; do $(MAKE) $(MAKEARGS) -f Make.$$p all $(SHIPCC) LIBC=/lib/libc.a || exit 1 ; done
	for d in $(SUBDIRS) ; do \
		case $$d in \
		fse) X="CC=scc" ;; \
		*) X="" ;; \
		esac ; \
		(cd $$d ; eval $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all '$(SHIPCC)' $$X) || exit 1 ; \
	done

subdirs:
	for d in $(SUBDIRS); do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all) || exit 1 ; done

install: single
	sh ../../mkdirs.sh $(PREFIX)/bin $(PREFIX)/etc $(PREFIX)/usr/bin

	cp uuclear.sh $(PREFIX)/bin/uuclear ; chmod 755 $(PREFIX)/bin/uuclear
	cp bcmp  $(PREFIX)/bin/bcmp
	cp bd    $(PREFIX)/bin/bd
	cp getud $(PREFIX)/bin/getud
	cp putud $(PREFIX)/bin/putud
	cp gld      $(PREFIX)/bin/gld      ; $(STRIP) $(PREFIX)/bin/gld
	cp tar      $(PREFIX)/bin/tar      ; $(STRIP) $(PREFIX)/bin/tar

	cp dump      $(PREFIX)/etc/dump      ; $(STRIP) $(PREFIX)/etc/dump
	cp dumpdir   $(PREFIX)/etc/dumpdir   ; $(STRIP) $(PREFIX)/etc/dumpdir
	cp restor    $(PREFIX)/etc/restor    ; $(STRIP) $(PREFIX)/etc/restor
	cp UGETT1.sh      $(PREFIX)/etc/UGETT1         ; chmod 700 $(PREFIX)/etc/UGETT1
	cp mlf.sh         $(PREFIX)/etc/makelost+found ; chmod 700 $(PREFIX)/etc/makelost+found; rm -f $(PREFIX)/etc/mlf ; ln $(PREFIX)/etc/makelost+found $(PREFIX)/etc/mlf
	cp new.install.sh $(PREFIX)/etc/new.install    ; chmod 700 $(PREFIX)/etc/new.install
	cp sysgen.sh      $(PREFIX)/etc/sysgen         ; chmod 751 $(PREFIX)/etc/sysgen

	cp dfilter  $(PREFIX)/usr/bin/dfilter ; chmod  751 $(PREFIX)/usr/bin/dfilter

	for d in $(SUBDIRS) ; do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX)) || exit 1 ; done

clean:
	rm -f bcmp bd dfilter dump dumpdir getud gld putud restor tar
	rm -f dfilter.o dump.o dumpdir.o gld.o restor.o tar.o crt0-dfilter.o crt0-dfilter.s
	for d in $(SUBDIRS) ; do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) clean) ; done

.PHONY: all single shipped subdirs clean install
