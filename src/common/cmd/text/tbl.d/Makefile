# tbl: the program /usr/bin/tbl: System III text/tbl.d (t..c and 22 files) with the WEGA sccsids of 11/18/83;
# text and data separate (ld -i, as tbl.mk). See compare/tbl/findings.json.
#
#   make                       build ./tbl
#   make install PREFIX=dir    install dir/usr/bin/tbl (751, stripped)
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
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
# the libc of the system
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
OBJS = t0.o t1.o t2.o t3.o t4.o t5.o t6.o t7.o t8.o t9.o tb.o tc.o te.o tf.o tg.o ti.o tm.o tr.o ts.o tt.o tu.o tv.o

all: tbl

tbl: $(OBJS)
	$(LD) -i -e start -o $@ $(CRT0) $(OBJS) $(LIBC)

$(OBJS): t..c

.c.o:
	$(CC) $(CFLAGS) -c $(INC) $<

install: tbl
	sh ../../../../mkdirs.sh $(PREFIX)/usr/bin
	cp tbl $(PREFIX)/usr/bin/tbl ; $(STRIP) $(PREFIX)/usr/bin/tbl ; chmod 751 $(PREFIX)/usr/bin/tbl

clean:
	rm -f tbl t0.o t1.o t2.o t3.o t4.o t5.o t6.o t7.o t8.o t9.o tb.o tc.o te.o tf.o tg.o ti.o tm.o tr.o ts.o tt.o tu.o tv.o

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a:
