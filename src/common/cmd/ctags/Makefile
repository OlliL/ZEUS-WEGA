# ctags: the program /usr/bin/ctags of Zilog (ZEUS 3.21 has the same binary): ctags.c 1.2 (3BSD ctags.c with the Fortran
# part of ftags.lex), ftags.lex 1.1 (a lex scanner; no source known, written from the tables), yywrap.c 1.1, all of
# 03/06/83; compare/ctags/findings.json.
#
#   make                       build ./ctags
#   make install PREFIX=dir    install dir/usr/bin/ctags (751, stripped)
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
LEX = lex
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o

all: ctags

ctags: ctags.o ftags.o yywrap.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) ctags.o ftags.o yywrap.o $(LIBC)

ctags.o: ctags.c
	$(CC) $(CFLAGS) -c $(INC) ctags.c
ftags.c: ftags.lex
	$(LEX) ftags.lex
	mv lex.yy.c ftags.c
ftags.o: ftags.c
	$(CC) $(CFLAGS) -c $(INC) ftags.c
yywrap.o: yywrap.c
	$(CC) $(CFLAGS) -c $(INC) yywrap.c

/lib/libc.a:

install: ctags
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin
	cp ctags $(PREFIX)/usr/bin/ctags ; $(STRIP) $(PREFIX)/usr/bin/ctags ; chmod 751 $(PREFIX)/usr/bin/ctags

clean:
	rm -f ctags ftags.c ctags.o ftags.o yywrap.o
