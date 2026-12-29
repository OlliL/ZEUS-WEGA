# zeus/etc: the configuration of ZEUS 3.21 in /etc that WEGA has as its own in ../../wega/etc (the files of both systems are in
# ../../common/etc): motd, termcap, ttytype, and an empty mnttab, made only where there is none (increment 272).
#
#   make install PREFIX=dir    install below dir (default /) with the modes of the installation tape

SHELL = /bin/sh

PREFIX = /

all:

install:
	sh ../../mkdirs.sh $(PREFIX)/etc
	cp motd $(PREFIX)/etc/motd ; chmod 664 $(PREFIX)/etc/motd
	cp termcap $(PREFIX)/etc/termcap ; chmod 644 $(PREFIX)/etc/termcap
	cp ttytype $(PREFIX)/etc/ttytype ; chmod 644 $(PREFIX)/etc/ttytype
	if [ ! -f $(PREFIX)/etc/mnttab ] ; then cp /dev/null $(PREFIX)/etc/mnttab ; chmod 644 $(PREFIX)/etc/mnttab ; fi

floppies:

clean:

.PHONY: all install floppies clean
