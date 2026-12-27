# make: /bin/make from System III's make (usr/src/cmd/make) with WEGA's changes (zeusrules.c), separate
# I and D (-i) as make.mk.
#
#   make              build ./make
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
IFLAG = -i
PREFIX = /
STRIP = strip
# the libc of the system
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
RULES = zeusrules

OBJECTS = main.o doname.o misc.o files.o $(RULES).o dosys.o gram.o dyndep.o prtmem.o

all: make

make: $(OBJECTS)
	$(LD) $(IFLAG) -e start -o $@ $(CRT0) $(OBJECTS) $(LIBC)

gram.c: gram.y
	$(YACC) gram.y ; mv y.tab.c gram.c

$(OBJECTS): defs

.c.o:
	$(CC) $(CFLAGS) -c $(INC) $<

install: make
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp make $(PREFIX)/bin/make
	$(STRIP) $(PREFIX)/bin/make

clean:
	rm -f doname.o dosys.o dyndep.o files.o gram.o main.o misc.o prtmem.o zeusrules.o gram.c make

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a:
