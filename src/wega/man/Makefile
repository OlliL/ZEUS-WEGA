# man: the manual pages of the WEGA root (usr/man/man0 ... manM), as they are, and usr/lib/whatis.
#
# whatis is the file of the WEGA 3.1 root with a line for each page that is new since (253); it is kept by hand: makewhatis over the pages
# gives broken lines for pages with a font change or a .br in their NAME section.
# The target whatis-new makes it from the pages here, the way the system does, into the file whatis.new (it is not installed and not part
# of all or install): makewhatis (../../common/cmd/makewhatis.sh) is run by the csh of the WEGA system (RUN is "wrun" under the emulator) in a layer
# over the root that holds copies of the pages.
#
#   make install PREFIX=dir    install below dir/usr/man and dir/usr/lib/whatis
#   make whatis-new            make whatis.new from the pages here

SHELL = /bin/sh

PREFIX = /
DIRS = man0 man1 man2 man3 man4 man5 man6 man7 manM

all:

install:
	for d in $(DIRS) ; do sh ../../mkdirs.sh $(PREFIX)/usr/man/$$d ; for n in `ls $$d` ; do f=$$d/$$n ; if [ -f $$f ] ; then cp $$f $(PREFIX)/usr/man/$$f ; chmod 644 $(PREFIX)/usr/man/$$f ; fi ; done ; done
	sh ../../mkdirs.sh $(PREFIX)/usr/lib
	cp whatis $(PREFIX)/usr/lib/whatis ; chmod 644 $(PREFIX)/usr/lib/whatis

whatis-new:
	rm -rf whatis.d
	for d in $(DIRS) ; do sh ../../mkdirs.sh whatis.d/usr/man/$$d ; for n in `ls $$d` ; do f=$$d/$$n ; if [ -f $$f ] ; then cp $$f whatis.d/usr/man/$$f ; fi ; done ; done
	sh ../../mkdirs.sh whatis.d/usr/lib whatis.d/tmp
	: > whatis.d/usr/lib/whatis
	Z8K_OVERLAY=`pwd`/whatis.d $(RUN) /bin/csh ../../common/cmd/makewhatis.sh
	cp whatis.d/usr/lib/whatis whatis.new
	rm -rf whatis.d

clean:
	rm -rf whatis.d whatis.new

.PHONY: all install whatis-new clean
