# head: the headers of the WEGA root (usr/include, usr/include/sys, usr/include/local), as they are, mode 444 as the
# originals. oldv7, oldcptr and oldnfile40 are the headers of the old compilers (the stdio.h and sys/param.h of their time ...): they are
# used by the builds of src only and not installed.
#
# bsd: the headers for the programs of the network (its Makefile; 4.0).
#
#   make install PREFIX=dir    install below dir/usr/include

SHELL = /bin/sh

PREFIX = /
DIRS = . sys local

all:

install:
	for d in $(DIRS) ; do sh ../../mkdirs.sh $(PREFIX)/usr/include/$$d ; for n in `ls $$d` ; do f=$$d/$$n ; if [ -f $$f ] && [ $$f != ./Makefile ] ; then cp $$f $(PREFIX)/usr/include/$$f ; chmod 444 $(PREFIX)/usr/include/$$f ; fi ; done ; done
	cd bsd ; $(MAKE) install PREFIX=$(PREFIX)

.PHONY: all install
