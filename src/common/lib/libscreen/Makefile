# libscreen: /usr/lib/libscreen.a and /usr/lib/slibscreen.a (the "screen-oriented" interface over curses of vls and vnews,
# nonsegmented and segmented). No source is known (System III, BSD, the web, the local backups): io.c, mesg.c, mvcursor.c
# and scrn.c are written from the original members. Both libraries are made from the same sources (the update of ZEUS 3.21, Library.SC 01/22/85) with -O. compare/libscreen/SYSIII.md.
#
#
#   make        libscreen.a slibscreen.a
#   make install PREFIX=dir   dir/usr/lib/libscreen.a, dir/usr/lib/slibscreen.a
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
SCC = scc
PREFIX = /
CFLAGS = -O $(SHIP)
SHIP = -DSHIPPED
AR = ar
OBJS = io.o mesg.o mvcursor.o scrn.o

all: build/nonseg/libscreen.a build/seg/slibscreen.a

build/nonseg/libscreen.a: FORCE
	test -d build/nonseg || mkdir build/nonseg ; cd build/nonseg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(CC) -f ../../Makefile libscreen.a

build/seg/slibscreen.a: FORCE
	test -d build/seg || mkdir build/seg ; cd build/seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(SCC) -f ../../Makefile slibscreen.a

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib
	cp build/nonseg/libscreen.a $(PREFIX)/usr/lib/libscreen.a
	cp build/seg/slibscreen.a $(PREFIX)/usr/lib/slibscreen.a

clean:
	cd build/nonseg ; rm -f libscreen.a  $(OBJS) Library.SC
	cd build/seg    ; rm -f slibscreen.a $(OBJS) Library.SC

##################
# bin targets
##################

libscreen.a: $(OBJS) ../../Library.SC
	cp ../../Library.SC ./Library.SC
	rm -f libscreen.a
	$(AR) r libscreen.a $(OBJS) Library.SC

slibscreen.a: $(OBJS) ../../Library.SC
	cp ../../Library.SC ./Library.SC
	rm -f slibscreen.a
	$(AR) r slibscreen.a $(OBJS) Library.SC

###################
# obj targets
###################

io.o: ../../io.c
	$(CC) $(CFLAGS) -c $(INC) ../../io.c
mesg.o: ../../mesg.c
	$(CC) $(CFLAGS) -c $(INC) ../../mesg.c
mvcursor.o: ../../mvcursor.c
	$(CC) $(CFLAGS) -c $(INC) ../../mvcursor.c
scrn.o: ../../scrn.c
	$(CC) $(CFLAGS) -c $(INC) ../../scrn.c

FORCE:

.PHONY: all install clean
