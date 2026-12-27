# sh: /bin/sh (and its link /bin/rsh) from the Bourne shell of System III (usr/src/cmd/sh) as ZEUS 3.21 has it (SCCS lines
# 05/27/84): the builtins unset (a name leaves the tree of names) and ESC B (empty), a script is run by the
# shell its first line names (#!), a login flag of argv[0], setret/longret for setjmp; profile.c (monitor) of Zilog.
# Separate I and D (-i), the files in alphabetical order with test.c last (sh.mk).
#
#   make              build ./sh
#   make install PREFIX=dir    (bin/sh and its link bin/rsh)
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
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o

OBJECTS = args.o blok.o builtin.o cmd.o ctype.o error.o expand.o fault.o io.o macro.o main.o msg.o name.o print.o \
	profile.o service.o setbrk.o stak.o string.o word.o xec.o test.o

all: sh

sh: $(OBJECTS) $(LIBC)
	$(LD) -i -e start -o $@ $(CRT0) $(OBJECTS) $(LIBC)

$(OBJECTS): defs.h mac.h mode.h name.h stak.h brkincr.h ctype.h

.c.o:
	$(CC) $(CFLAGS) -c $(INC) $<

install: sh
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp sh $(PREFIX)/bin/sh
	$(STRIP) $(PREFIX)/bin/sh
	rm -f $(PREFIX)/bin/rsh
	ln $(PREFIX)/bin/sh $(PREFIX)/bin/rsh

clean:
	rm -f args.o blok.o builtin.o cmd.o ctype.o error.o expand.o fault.o io.o macro.o main.o msg.o name.o print.o profile.o service.o setbrk.o stak.o string.o test.o word.o xec.o sh

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a:
