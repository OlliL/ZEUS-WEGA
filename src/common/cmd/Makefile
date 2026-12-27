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

# single-file commands
SUBDIRS=	remote ps pstat csh sh adb cc cas cc/cpp cc/cparse cc/codgen cc/popt cc/gopt dc ed make ld sld text sccs zsc cref spell lint ex me yacc more bc m4 error acct uucp tabset pub plz plz/cg plz/uimage plz/asm plz/sys units news queuer backend problems screen lex sed ctags awk comm.d zmenu learn games games/adv

all: single subdirs

single:
	for p in $(PARTS) ; do $(MAKE) $(MAKEARGS) -f Make.$$p all || exit 1 ; done

# no built-in rules: they would make NAME from NAME.c with the plain cc. set +e: make runs sh -ce, whose -e also ends at a grep in an if
.SUFFIXES:

.DEFAULT:
	@set +e ; for p in $(PARTS) ; do if grep "^$@:" Make.$$p >/dev/null ; then $(MAKE) -f Make.$$p $@ ; exit ; fi ; done ; echo "no part makes $@" ; exit 1

subdirs:
	for d in $(SUBDIRS); do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all) || exit 1 ; done

install: single
	for p in $(PARTS) ; do $(MAKE) $(MAKEARGS) -f Make.$$p install PREFIX=$(PREFIX) || exit 1 ; done
	for d in $(SUBDIRS) ; do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX)) || exit 1 ; done

clean:
	for p in $(PARTS) ; do $(MAKE) -f Make.$$p clean ; done
	for d in $(SUBDIRS) ; do (cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) clean) ; done

.PHONY: all single subdirs clean install
