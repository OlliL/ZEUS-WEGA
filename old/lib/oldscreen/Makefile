# oldscreen: libscreen-v1.a in .., the libscreen of vnews and vls (vnews.c, vls.c 1.2 07/26/82): the sources of ../../../src/common/lib/libscreen
# (Library.SC 01/30/83, written from the shipped members) by v0 (ccv0) with the curses.h of ../oldcurses and the stdio.h of
# ../../head/oldv7. The shipped /usr/lib/libscreen.a is the later build by v1 (../../../src/common/lib/libscreen). The order of the archive is
# the order of the members in vnews. Open (6 bytes): wsavescrn takes r4 for scrn->_y[i] in the copy of the window, the
# original r6 (no source form found).
#
#   make        ../libscreen-v1.a
#   make clean
SHELL = /bin/sh

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CCV0 = ccv0
# the symbol order of the PLZ assembler (the old cas, -:a-H)
PLZ = -:a-H
AR = ar
SRC = ../../../src/common/lib/libscreen
CFLAGS = -O -I../oldcurses -I../../head/oldv7 -I../../../src/common/head
# io.c: the one before the update of ZEUS 3.21 (getkey: h is LEFT)
OBJS = io.o mesg.o mvcursor.o scrn.o

all: ../libscreen-v1.a

../libscreen-v1.a: $(OBJS)
	rm -f $@
	$(AR) r $@ $(OBJS)

$(OBJS): ../oldcurses/curses.h ../../../src/common/head/screen.h

io.o: io.c
	$(CCV0) $(PLZ) $(CFLAGS) -c $(INC) io.c
mesg.o: $(SRC)/mesg.c
	$(CCV0) $(PLZ) $(CFLAGS) -c $(INC) $(SRC)/mesg.c
mvcursor.o: $(SRC)/mvcursor.c
	$(CCV0) $(PLZ) $(CFLAGS) -c $(INC) $(SRC)/mvcursor.c
scrn.o: $(SRC)/scrn.c
	$(CCV0) $(PLZ) $(CFLAGS) -c $(INC) $(SRC)/scrn.c

clean:
	rm -f ../libscreen-v1.a $(OBJS)

.PHONY: all clean
