# lex: the lexical analyzer generator, System III lex (cmd/lex, main.c as lmain.c), built by ccv1l, the compiler of lex (01/14/83; old/OLDCC.md, v1l).
# See compare/lex/findings.json.
#
#   make              build ./lex
#   make install PREFIX=dir
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccv1l
CAS = casvw
LD = ldvw
YACC = yacc
CFLAGS = -O -I../../../../old/head/oldv7
PREFIX = /
STRIP = strip
LIBY = ../../lib/liby/build/nonseg/liby.a
LIBC = ../../../../old/lib/libc-v3.a
CRT = ../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =
OBJS = lmain.o y.tab.o sub1.o sub2.o header.o

all: lex

lex: crt0.o $(OBJS)
	$(LD) -i -e start -o $@ crt0.o $(OBJS) $(LIBY) $(LIBC)

crt0.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh lex > $@

crt0.o: crt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0.s; fi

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
	rm -f lex crt0.o header.o lmain.o sub1.o sub2.o y.tab.o y.tab.c crt0.s

.PHONY: all install clean
