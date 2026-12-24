# learn: the German courses C, editor, files and morefiles and the German messages (messages.h) of the program, which is in
# ../../../common/cmd/learn with the other courses (eqn, ftuser, macros: English). The courses are those of the German learn of 1988/89, with the
# numbers of the English ones; "VMX" there is "WEGA" here. They need two more programs: lcount (counts lines) and newpage (called
# before each text: does nothing, a place for a command that clears the screen).
#
#   make install PREFIX=dir    install below dir/usr/lib/learn

# the headers of src, never those of the system that builds (increment 210)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head

PREFIX = /
CC = ccvw
CFLAGS = -O
STRIP = strip
COURSES = C editor files morefiles

all: lcount getline.o getnum.o

lcount: lcount.o
	$(CC) -o lcount $(INC) lcount.o

lcount.o: lcount.c
	$(CC) $(CFLAGS) -c $(INC) lcount.c

# the objects lessons of the course C link with (ZEUS has those of a PDP-11 there, issue #681)
getline.o: lessons/C/getline.c
	$(CC) -c $(INC) lessons/C/getline.c

getnum.o: lessons/C/getnum.c
	$(CC) -c $(INC) lessons/C/getnum.c

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib/learn
	for d in $(COURSES) ; do sh ../../../mkdirs.sh $(PREFIX)/usr/lib/learn/$$d ; cp lessons/$$d/* $(PREFIX)/usr/lib/learn/$$d ; chmod 644 $(PREFIX)/usr/lib/learn/$$d/* ; done
	for f in Linfo Xinfo ; do cp lessons/$$f $(PREFIX)/usr/lib/learn/$$f ; chmod 644 $(PREFIX)/usr/lib/learn/$$f ; done
	for f in getline.o getnum.o ; do cp $$f $(PREFIX)/usr/lib/learn/C/$$f ; chmod 644 $(PREFIX)/usr/lib/learn/C/$$f ; done
	cp lcount $(PREFIX)/usr/lib/learn/lcount ; $(STRIP) $(PREFIX)/usr/lib/learn/lcount ; chmod 755 $(PREFIX)/usr/lib/learn/lcount
	cp newpage $(PREFIX)/usr/lib/learn/newpage ; chmod 755 $(PREFIX)/usr/lib/learn/newpage
	cd $(PREFIX)/usr/lib/learn ; chmod 755 . $(COURSES)

clean:
	rm -f lcount lcount.o getline.o getnum.o

.PHONY: all install clean
