# wega/etc: the configuration of the P8000 in /etc (increment 178; the files of both systems are in ../../common/etc): default/dos,
# motd, termcap, ttytype, whois, mnttab (from the installation floppies, kept as it is there) and the .cshrc of the root directory
# (dot.cshrc), as they are in the WEGA root.
#
# start/: the variants of the start disk for the P8000-compact with its second disk (mfs, rc_csh, checklist with z1 and z2; INSTALL:
# the installation of the second disk); not installed, only put on the start disk (LF here, CR there: host/floppies/mkstart.py).
#
#   make install PREFIX=dir    copy them below dir/etc with the modes of the originals
#   make floppies FLOPPIES=dir put the variants of start/ into dir

SHELL = /bin/sh

PREFIX = /

all:

install:
	sh ../../mkdirs.sh $(PREFIX)/etc/default
	cp default/dos $(PREFIX)/etc/default/dos ; chmod 644 $(PREFIX)/etc/default/dos
	cp motd $(PREFIX)/etc/motd ; chmod 664 $(PREFIX)/etc/motd
	cp termcap $(PREFIX)/etc/termcap ; chmod 644 $(PREFIX)/etc/termcap
	cp ttytype $(PREFIX)/etc/ttytype ; chmod 644 $(PREFIX)/etc/ttytype
	cp whois $(PREFIX)/etc/whois ; chmod 666 $(PREFIX)/etc/whois
	cp mnttab $(PREFIX)/etc/mnttab ; chmod 666 $(PREFIX)/etc/mnttab
	cp dot.cshrc $(PREFIX)/.cshrc ; chmod 640 $(PREFIX)/.cshrc

floppies:
	for f in mfs rc_csh checklist INSTALL; do cp start/$$f $(FLOPPIES)/$$f; done

clean:

.PHONY: all install floppies clean
