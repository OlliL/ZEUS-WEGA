# mmchek: /usr/bin/mmchek, the mm and eqn checker of the text subsystem (System III usr/src/cmd/text/mmchek: chekl.l,
# chekmain.c; mmchek.src 1.1, chekmain.c 1.1 08/19/83); lex, libl; compare/mmchek/findings.json.
#
#   make                       build ./mmchek
#   make install PREFIX=dir    install dir/usr/bin/mmchek (751, stripped)
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = cc
LD = ld
LEX = lex
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
LIBL = /lib/libl.a
OBJS = chekl.o chekmain.o

all: mmchek

mmchek: $(OBJS) $(LIBL) $(LIBC)
	$(LD) -i -e start -o $@ $(CRT0) $(OBJS) $(LIBL) $(LIBC)

chekl.c: chekl.l
	$(LEX) chekl.l
	mv lex.yy.c chekl.c

.c.o:
	$(CC) $(CFLAGS) -c $(INC) $<

/lib/libc.a /lib/libl.a:

install: mmchek
	sh ../../../../mkdirs.sh $(PREFIX)/usr/bin
	rm -f $(PREFIX)/usr/bin/mmchek
	cp mmchek $(PREFIX)/usr/bin/mmchek
	$(STRIP) $(PREFIX)/usr/bin/mmchek
	chmod 751 $(PREFIX)/usr/bin/mmchek

clean:
	rm -f mmchek chekl.c $(OBJS)

.PHONY: all install clean
