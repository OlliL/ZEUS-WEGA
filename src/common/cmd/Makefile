# cmd: WEGA system commands, in the V7 layout: a command with a single source
# file is a file here (ar.c, mv.c, size.c, ...); a command with several files, several versions or its own
# libc has its own subdirectory with its own Makefile (dc, cc, cas, cc/cpp, cc/cparse, cc/codgen, cc/popt, ld, sld, ...).
# The commands only of WEGA are in ../../wega/cmd (increment 178). Start-up variants of the commands live in
# ../lib/libc/nonseg/crt (crt0.s.in + crt0.list, made into crt0-<command>.s by mkcrt0.sh).
# cc/cc.c is the source of the driver cc; scc is the same program under another name.
#
#   make                       build everything (with the WEGA cc/scc/cas/as/ld/sld/gld/yacc)
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects and the programs

# The parts: the rules of the single-file commands stand in Make.bin.1, .2, Make.usr.bin.1, .2, Make.etc, Make.lib, Make.usr.lib, by the
# directory they are installed to, each with the install lines of its commands and scripts. The make of WEGA has 64K for everything it reads, lines of at
# most 2500 characters (also with the macros filled in) and 100 targets on the left side: one file with all of them ends with "Memory fault".
# A part must also run through for real: make grows with every command and every file of the directory, and when it is full it
# starts the commands with an empty environment (issue #571). The test: WEGA's make under z8k-emu, make -f Make.PART all, the parts in
# their order (host/increments/180-release.md, step 5).
# A new command goes into one of the parts (its name into PROGS there and into SIMPLE here), its crt0-NAME to the two lists at the end.
# make NAME or make NAME.o finds its part (.DEFAULT).

SHELL = /bin/sh

include Make.vars

PARTS = bin.1 bin.2 usr.bin.1 usr.bin.2 usr.bin.3 etc lib usr.lib

# single-file commands, each with its own compiler and its own libc (byte-identical with the original)
SUBDIRS=	remote ps pstat csh sh adb cc cas cc/cpp cc/cparse cc/codgen cc/popt cc/gopt dc ed make ld sld text sccs zsc cref spell lint ex me yacc more bc m4 error acct uucp tabset pub plz plz/cg plz/uimage plz/asm plz/sys units news queuer backend problems screen lex sed ctags awk comm.d zmenu learn games games/adv

all: single subdirs

single:
	for p in $(PARTS) ; do $(MAKE) $(MAKEARGS) -f Make.$$p all || exit 1 ; done

# no built-in rules: they would make NAME from NAME.c with the plain cc. set +e: make runs sh -ce, whose -e also ends at a grep in an if
.SUFFIXES:

.DEFAULT:
	@set +e ; for p in $(PARTS) ; do if grep "^$@:" Make.$$p >/dev/null ; then $(MAKE) -f Make.$$p $@ ; exit ; fi ; done ; echo "no part makes $@" ; exit 1

# shipped: everything built with the shipped cc and scc (and cas, ld, sld of the system, not the vw names of the normal
# build, increment 205) and -DSHIPPED, which switches the sources to what the shipped libc and
# cc need (the old libc's readsym, sprintf value, swap_quad; the exit status of size); the headers of /usr/include (OLDV7
# empty), the start-up files of /lib (CRT0MODE: copied from /lib), the libraries of /lib and /usr/lib. /lib/libc.a,
# crt0.o, slibc.a, scrt0.o are meant to be those of `make shipped` in ../lib/libc (the shipped sources with the bugs of the
# original fixed, -DSHIPPED; checkall puts them over /lib with Z8K_OVERLAY). Without -DSHIPPED the bytes of the originals
# are rebuilt. The files of /lib are not made here: empty rules at the end of the parts.
SHIPFLAGS = -O -DSHIPPED
# LINTINC: the lint libraries from the headers of /usr/include.
# SHIP: -DSHIPPED for the rules that do not take CFLAGS (empty in the byte-identical build; a variable of the command
# line, so every sub-make has it)
SHIPCC = PLZ= OLDV7= OLDLOBYTE= NOOPT=-DSHIPPED SHIP=-DSHIPPED LINTINC= CCS=cc CRT0MODE=1 LIBCRT0= CC=cc SCC=scc SCCVL=scc CAS=cas LD=ld SLD=sld OVCC=cc \
	CCV0=cc CCV0P=cc CCV0Y=cc CCV1=cc \
	CCV1P=cc CCV1L=cc CCV1J=cc CCV1M=cc CCVM=cc CCVQ=cc CCVZ=cc CFLAGS="$(SHIPFLAGS)" LIBC_V1=/lib/libc.a GETCHAR_V1= FPUTC_V1= \
	LIBC_V2=/lib/libc.a LIBC_V3=/lib/libc.a LIBC_V4=/lib/libc.a LIBC_V6=/lib/libc.a LIBC_V10=/lib/libc.a \
	LIBC_V11=/lib/libc.a LIBC_V23=/lib/libc.a LIBC_V7=/lib/libc.a LIBC_V8=/lib/libc.a LIBC_V9=/lib/libc.a LIBC_V12=/lib/libc.a \
	LIBC_V13=/lib/libc.a LIBC_V15=/lib/libc.a LIBC_V16=/lib/libc.a LIBC_V24=/lib/libc.a LIBC_V25=/lib/libc.a LIBC_SYS=/lib/libc.a LIBC_VX=/lib/libc.a SLIBC_SYS=/lib/slibc.a SLIBC_VX=/lib/slibc.a LIBC_GETS=/lib/libc.a LIBC_V27=/lib/libc.a LIBPW_V3=/usr/lib/libPW.a DEP_V27= LIBPW=/usr/lib/libPW.a \
	LIBPW_V1=/usr/lib/libPW.a TERMLIB=/usr/lib/libtermlib.a LIBCISAM=/usr/lib/libcisam.a SLIBC=/lib/slibc.a \
	SCRT0=/lib/scrt0.o LIBPW_SYS=/usr/lib/libPW.a COMOBJ_V1=lib/comobj.a

# SHIPT: what is made in every part and directory; shipinstall: `install` with the same variables, below PREFIX (increment 235)
SHIPT = all
shipped:
	for p in $(PARTS) ; do $(MAKE) $(MAKEARGS) -f Make.$$p $(SHIPT) $(SHIPCC) LIBC=/lib/libc.a || exit 1 ; done
	for d in $(SUBDIRS) ; do \
		case $$d in \
		sld) X="SCC=scc LDBIN=sld LIBC=/lib/slibc.a" ;; \
		ld) X="LDBIN=ld LIBC=/lib/libc.a" ;; \
		more) X='CC=cc CFLAGS="$(SHIPFLAGS) -I." LIBC=/lib/libc.a TERMLIB=/usr/lib/libtermlib.a' ;; \
		ps) X="SCCVK=scc LIBC=/lib/slibc.a" ;; \
		pstat) X="SCC=scc SCCVK=scc LIBC=/lib/slibc.a" ;; \
		cc/gopt) X="SCC=scc SLD=sld LIBC=/lib/slibc.a" ;; \
		cc/popt) X="CRT0=/lib/crt0.o LIBC=/lib/libc.a" ;; \
		cas) X="SCC=scc SLIBC=/lib/slibc.a SCCFLAGS=\"$(SHIPFLAGS)\"" ;; \
		yacc) X="SCCV1=scc SLD=sld SLIBC=/lib/slibc.a SCCFLAGS=\"$(SHIPFLAGS)\"" ;; \
		cc/cparse) X="SCC=scc SLD=sld LIBC=/lib/slibc.a" ;; \
		cc/cpp|cc/codgen|cc|dc|ed|bc|m4|error|sh|csh|units|sed|ctags|cref|make|news|queuer|backend|uucp) X="LIBC=/lib/libc.a" ;; \
		comm.d) X="LIBC=/lib/libc.a LIBCS=/lib/libc.a" ;; \
		text) X="LIBC=/lib/libc.a LIBL=/lib/libl.a" ;; \
		spell) X="LIBC=/lib/libc.a SPLIT=-i" ;; \
		acct|problems) X="LIBC=/lib/libc.a" ;; \
		lex) X="LIBC=/lib/libc.a LIBY=/lib/liby.a" ;; \
		awk) X="LIBC=/lib/libc.a LIBM=/lib/libm.a" ;; \
		remote) X="LIBC=/lib/libc.a" ;; \
		plz|plz/uimage|plz/sys) X="LIBC=/lib/libc.a" ;; \
		plz/asm) X="LIBC=/lib/libc.a BSS=0x6f00" ;; \
		plz/cg) X="LIBC=/lib/libc.a" ;; \
		zmenu) X="LIBC=/lib/libc.a LIBCURSES=/usr/lib/libcurses.a TERMLIB=/usr/lib/libtermlib.a" ;; \
		screen) X="LIBC=/lib/libc.a LIBSCREEN=/usr/lib/libscreen.a LIBCURSES=/usr/lib/libcurses.a TERMLIB=/usr/lib/libtermlib.a" ;; \
		ex) X="CCV0A=cc TERMLIB=/usr/lib/libtermlib.a LIBC_V18=/lib/libc.a" ;; \
		adb) X="LIBU=/usr/lib/libz8000.a LIBC=/lib/libc.a" ;; \
		games/adv) X="CCV0Z=cc OPT=-O CRTLIB=crt0.o" ;; \
		games) X="CRTLIB=crt0-craps.o OLDCURSES= LIBCURSES=/usr/lib/libcurses.a TERMLIB=/usr/lib/libtermlib.a" ;; \
		*) X="" ;; \
		esac ; \
		(cd $$d ; eval $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) $(SHIPT) '$(SHIPCC)' $$X) || exit 1 ; \
	done

shipinstall:
	$(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) shipped SHIPT=install PREFIX=$(PREFIX) VDEF=$(VDEF)

subdirs:
	for d in $(SUBDIRS); do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all) || exit 1 ; done

install: single
	for p in $(PARTS) ; do $(MAKE) $(MAKEARGS) -f Make.$$p install PREFIX=$(PREFIX) || exit 1 ; done
	for d in $(SUBDIRS) ; do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX)) || exit 1 ; done

clean:
	for p in $(PARTS) ; do $(MAKE) -f Make.$$p clean ; done
	for d in $(SUBDIRS) ; do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) clean) ; done

.PHONY: all single shipped shipinstall subdirs clean install
