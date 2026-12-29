# zeus/man: the manual pages of ZEUS 3.21 (usr/man/man1 ... manM), as they are, in English, and usr/lib/whatis (increment 253).
# whatis is the file of the ZEUS root: the output of makewhatis over these pages, edited by hand (requests of nroff and \s-1 taken out, 71 lines).
# WEGA has pages of its own, in German (../../wega/man).
#
#   make install PREFIX=dir    install below dir/usr/man and dir/usr/lib/whatis
#   make whatis-new            make whatis.new from the pages here (makewhatis.sh in a layer over the root, see ../../wega/man/Makefile)

SHELL = /bin/sh

PREFIX = /
DIRS = man1 man2 man3 man4 man5 man6 man7 manM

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
