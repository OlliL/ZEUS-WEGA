# head: the headers of the WEGA root (usr/include, usr/include/sys, usr/include/local), as they are, mode 444 as the
# originals.
#
#   make install PREFIX=dir    install below dir/usr/include

SHELL = /bin/sh

PREFIX = /
DIRS = . sys local

all:

install:
	for d in $(DIRS) ; do sh ../../mkdirs.sh $(PREFIX)/usr/include/$$d ; for n in `ls $$d` ; do f=$$d/$$n ; if [ -f $$f ] && [ $$f != ./Makefile ] ; then cp $$f $(PREFIX)/usr/include/$$f ; chmod 444 $(PREFIX)/usr/include/$$f ; fi ; done ; done

.PHONY: all install
