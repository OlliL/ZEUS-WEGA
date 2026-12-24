# text: the text subsystem of System III (usr/src/cmd/text): the macro packages (macros.d), the terminal driving
# tables (roff.d/terms.d) and neqn, eqn, tbl, nroffv7, troffv7 and mmchek (neqn.d, eqn.d, tbl.d, roffv7.d, mmchek). The files are the ones of the WEGA root, except where System III makes them from sources (the tables).
#
#   make install PREFIX=dir    install below dir/usr/lib and dir/usr/bin

SHELL = /bin/sh

PREFIX = /
SUBDIRS = macros.d roff.d shells.d neqn.d eqn.d tbl.d mmchek
# nroffv7 and troffv7 are WEGA's; nroff and troff of both systems are those of ZEUS (owner 2026-12-24): ../../../zeus/cmd/roff, made by zeus/cmd
# itself for ZEUS, from here for WEGA
VARIANT = wega
WEGADIRS = roffv7.d ../../../zeus/cmd/roff

all:
	for d in $(SUBDIRS) ; do cd $$d ; $(MAKE) all ; cd .. ; done
	if [ $(VARIANT) = wega ]; then for d in $(WEGADIRS) ; do (cd $$d ; $(MAKE) all VARIANT=wega VDEF=-DWEGA) || exit 1 ; done ; fi

install:
	for d in $(SUBDIRS) ; do cd $$d ; $(MAKE) install PREFIX=$(PREFIX) ; cd .. ; done
	if [ $(VARIANT) = wega ]; then for d in $(WEGADIRS) ; do (cd $$d ; $(MAKE) install PREFIX=$(PREFIX) VARIANT=wega VDEF=-DWEGA) || exit 1 ; done ; fi

clean:
	for d in $(SUBDIRS) ; do cd $$d ; $(MAKE) clean ; cd .. ; done
	for d in $(WEGADIRS) ; do (cd $$d ; $(MAKE) clean) ; done

.PHONY: all install clean
