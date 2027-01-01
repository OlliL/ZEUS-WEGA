# learn: the English courses C, editor, files and morefiles of ZEUS 3.21 and the English messages (messages.h) of the program, which is in
# ../../../common/cmd/learn with the other courses. WEGA has them in German: ../../../wega/cmd/learn
#
#   make install PREFIX=dir    install below dir/usr/lib/learn
SHELL = /bin/sh

# the headers of src, never those of the system that builds (increment 210)
VARIANT = zeus
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CC = cc

PREFIX = /
COURSES = C editor files morefiles

all: getline.o getnum.o

# the objects lessons of the course C link with
getline.o: lessons/C/getline.c
	$(CC) -c $(INC) lessons/C/getline.c

getnum.o: lessons/C/getnum.c
	$(CC) -c $(INC) lessons/C/getnum.c

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib/learn
	for d in $(COURSES) ; do sh ../../../mkdirs.sh $(PREFIX)/usr/lib/learn/$$d ; for n in `ls lessons/$$d` ; do cp lessons/$$d/$$n $(PREFIX)/usr/lib/learn/$$d/$$n ; chmod 644 $(PREFIX)/usr/lib/learn/$$d/$$n ; done ; done
	for f in Linfo Xinfo ; do cp lessons/$$f $(PREFIX)/usr/lib/learn/$$f ; chmod 644 $(PREFIX)/usr/lib/learn/$$f ; done
	for f in getline.o getnum.o ; do cp $$f $(PREFIX)/usr/lib/learn/C/$$f ; chmod 644 $(PREFIX)/usr/lib/learn/C/$$f ; done
	cd $(PREFIX)/usr/lib/learn ; chmod 755 . $(COURSES)

clean:
	rm -f getline.o getnum.o

.PHONY: all install clean
