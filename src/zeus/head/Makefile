# zeus/head: the headers only of ZEUS 3.21 (dial.h, whoami.h, sys/block0.h, cio.h, kcore.h, scc.h, sched.h, signal.h,
# sys/icp/icp.h, icpcomm.h, iih.h) and ZEUS's version of those that differ in content from WEGA's (WEGA's in ../../wega/head;
# increment 210); the others are in ../../common/head. As they are, mode 444 as the originals.
#
#   make install PREFIX=dir    install below dir/usr/include

SHELL = /bin/sh

PREFIX = /
DIRS = . sys sys/icp

all:

install:
	for d in $(DIRS) ; do sh ../../mkdirs.sh $(PREFIX)/usr/include/$$d ; for f in $$d/* ; do if [ -f $$f ] && [ $$f != ./Makefile ] ; then cp $$f $(PREFIX)/usr/include/$$f ; chmod 444 $(PREFIX)/usr/include/$$f ; fi ; done ; done

clean:

.PHONY: all install clean
