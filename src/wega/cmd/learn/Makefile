# learn: the German courses C, editor, files and morefiles and the German messages (messages.h) of the program, which is in
# ../../../common/cmd/learn with the other courses (eqn, ftuser, macros: English). The courses are those of the German learn of 1988/89, with the
# numbers of the English ones; "VMX" there is "WEGA" here. They need two more programs: lcount (counts lines) and newpage (called
# before each text: does nothing, a place for a command that clears the screen).
#
#   make install PREFIX=dir    install below dir/z/learn
SHELL = /bin/sh

# the headers of src, never those of the system that builds (increment 210)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head

PREFIX = /
CC = cc
CFLAGS = -O -DSHIPPED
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
	sh ../../../mkdirs.sh $(PREFIX)/z/learn
	for d in $(COURSES) ; do sh ../../../mkdirs.sh $(PREFIX)/z/learn/$$d ; for n in `ls lessons/$$d` ; do cp lessons/$$d/$$n $(PREFIX)/z/learn/$$d/$$n ; chmod 644 $(PREFIX)/z/learn/$$d/$$n ; done ; done
	for f in Linfo Xinfo ; do cp lessons/$$f $(PREFIX)/z/learn/$$f ; chmod 644 $(PREFIX)/z/learn/$$f ; done
	for f in getline.o getnum.o ; do cp $$f $(PREFIX)/z/learn/C/$$f ; chmod 644 $(PREFIX)/z/learn/C/$$f ; done
	cp lcount $(PREFIX)/z/learn/lcount ; $(STRIP) $(PREFIX)/z/learn/lcount ; chmod 755 $(PREFIX)/z/learn/lcount
	cp newpage $(PREFIX)/z/learn/newpage ; chmod 755 $(PREFIX)/z/learn/newpage
	cd $(PREFIX)/z/learn ; chmod 755 . $(COURSES)

clean:
	rm -f lcount lcount.o getline.o getnum.o

.PHONY: all install clean
