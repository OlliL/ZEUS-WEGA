# lex: the lexical analyzer generator, System III lex (cmd/lex, main.c as lmain.c) (01/14/83).
# See compare/lex/findings.json.
#
#   make              build ./lex
#   make install PREFIX=dir
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = cc
LD = ld
YACC = yacc
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBY = /lib/liby.a
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
OBJS = lmain.o y.tab.o sub1.o sub2.o header.o

all: lex

lex: $(OBJS)
	$(LD) -i -e start -o $@ $(CRT0) $(OBJS) $(LIBY) $(LIBC)

y.tab.c: parser.y
	$(YACC) parser.y

lmain.o: lmain.c once.c ldefs.c
	$(CC) $(CFLAGS) -c $(INC) lmain.c
y.tab.o: y.tab.c ldefs.c
	$(CC) $(CFLAGS) -c $(INC) y.tab.c
sub1.o: sub1.c ldefs.c
	$(CC) $(CFLAGS) -c $(INC) sub1.c
sub2.o: sub2.c ldefs.c
	$(CC) $(CFLAGS) -c $(INC) sub2.c
header.o: header.c ldefs.c
	$(CC) $(CFLAGS) -c $(INC) header.c

install: lex
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin
	cp lex $(PREFIX)/usr/bin/lex ; $(STRIP) $(PREFIX)/usr/bin/lex

clean:
	rm -f lex header.o lmain.o sub1.o sub2.o y.tab.o y.tab.c

.PHONY: all install clean
