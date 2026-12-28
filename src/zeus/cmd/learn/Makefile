# learn: the English courses C, editor, files and morefiles of ZEUS 3.21 and the English messages (messages.h) of the program, which is in
# ../../../common/cmd/learn with the other courses. WEGA has them in German: ../../../wega/cmd/learn
#
#   make install PREFIX=dir    install below dir/usr/lib/learn
SHELL = /bin/sh

PREFIX = /
COURSES = C editor files morefiles

all: getline.o getnum.o

# the objects of the course C are those of a PDP-11 in ZEUS 3.21 (issue #681)
getline.o: pdp11/getline
	cp pdp11/getline $@

getnum.o: pdp11/getnum
	cp pdp11/getnum $@

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib/learn
	for d in $(COURSES) ; do sh ../../../mkdirs.sh $(PREFIX)/usr/lib/learn/$$d ; for n in `ls lessons/$$d` ; do cp lessons/$$d/$$n $(PREFIX)/usr/lib/learn/$$d/$$n ; chmod 644 $(PREFIX)/usr/lib/learn/$$d/$$n ; done ; done
	for f in Linfo Xinfo ; do cp lessons/$$f $(PREFIX)/usr/lib/learn/$$f ; chmod 644 $(PREFIX)/usr/lib/learn/$$f ; done
	for f in getline.o getnum.o ; do cp $$f $(PREFIX)/usr/lib/learn/C/$$f ; chmod 644 $(PREFIX)/usr/lib/learn/C/$$f ; done
	cd $(PREFIX)/usr/lib/learn ; chmod 755 . $(COURSES)

clean:
	rm -f getline.o getnum.o

.PHONY: all install clean
