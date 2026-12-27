# tabset: the tab settings of /usr/lib/tabset (read by tabs): 4.4BSD-Lite's share/tabset/Makefile copies them; the files are those of the root of ZEUS 3.21 (std, vt100: of WEGA too).
#
#   make install PREFIX=dir    install below dir/ (the modes of the WEGA root)
SHELL = /bin/sh

PREFIX = /

all:

install:
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib/tabset
	rm -f $(PREFIX)/usr/lib/tabset/std ; cp std $(PREFIX)/usr/lib/tabset/std ; chmod 644 $(PREFIX)/usr/lib/tabset/std
	rm -f $(PREFIX)/usr/lib/tabset/vt100 ; cp vt100 $(PREFIX)/usr/lib/tabset/vt100 ; chmod 644 $(PREFIX)/usr/lib/tabset/vt100
	for f in beehive diablo teleray xerox1720 ; do rm -f $(PREFIX)/usr/lib/tabset/$$f ; cp $$f $(PREFIX)/usr/lib/tabset/$$f ; chmod 644 $(PREFIX)/usr/lib/tabset/$$f ; done

clean:

.PHONY: all install clean
