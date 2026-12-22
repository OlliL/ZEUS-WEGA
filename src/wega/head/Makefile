# wega/head: the headers only of WEGA (usr/include/sys: koppel.h, sio.h, sioconst.h, z.out.h, pk.p; increment 178) and WEGA's
# version of those where the systems really differ (sgtty.h: SHOWFD of the floppy driver; the kernel headers sys/buf.h, conf.h, file.h, ioctl.h, mmu.h, param.h, proc.h, state.h, sysparm.h, systm.h, tty.h, user.h;
# curses.h until the libcurses is ZEUS's; ZEUS's in ../../zeus/head, increment 210); the others are in ../../common/head, ZEUS's text
# (ZEUS leads: stdio.h, segio.h, signal.h, ssignal.h, termio.h, sys/signal.h are ZEUS's for WEGA too;
# termio.h: EXTA 016 for 017 and EXTB, both 19200 in WEGA's siospeed). As they are, mode 444 as the originals.
#
#   make install PREFIX=dir    install below dir/usr/include

SHELL = /bin/sh

PREFIX = /
DIRS = . sys

all:

install:
	for d in $(DIRS) ; do sh ../../mkdirs.sh $(PREFIX)/usr/include/$$d ; for f in $$d/* ; do if [ -f $$f ] && [ $$f != ./Makefile ] ; then cp $$f $(PREFIX)/usr/include/$$f ; chmod 444 $(PREFIX)/usr/include/$$f ; fi ; done ; done

.PHONY: all install
