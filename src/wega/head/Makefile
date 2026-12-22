# wega/head: the headers only of WEGA (usr/include/sys: koppel.h, sio.h, sioconst.h, z.out.h; increment 178; the others are in
# ../../common/head), as they are, mode 444 as the originals.
#
#   make install PREFIX=dir    install below dir/usr/include

SHELL = /bin/sh

PREFIX = /
DIRS = sys

all:

install:
	for d in $(DIRS) ; do sh ../../mkdirs.sh $(PREFIX)/usr/include/$$d ; for f in $$d/* ; do if [ -f $$f ] && [ $$f != ./Makefile ] ; then cp $$f $(PREFIX)/usr/include/$$f ; chmod 444 $(PREFIX)/usr/include/$$f ; fi ; done ; done

.PHONY: all install
