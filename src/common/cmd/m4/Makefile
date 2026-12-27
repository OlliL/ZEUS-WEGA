# m4: /usr/bin/m4 from m4.c and m4y.y of V7 (System III has the later m4 of four files; WEGA's has the SCCS lines of
# m4.c and m4y.y only), the WEGA sccsids, the predefined name wega for unix; yacc m4y.y, y.tab.c -> m4y.c (07/82).
#
#   make              build ./m4
#   make install PREFIX=dir    install below dir/ (the modes of the WEGA root)
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

# the system (-DWEGA, -DZEUS; ../Makefile) for a source that differs by it: its object depends on vdef (vdef.sh)
VDEF = -DWEGA
SHELL = /bin/sh

CC = cc
LD = ld
YACC = yacc
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o

all: m4

m4: m4.o m4y.o $(LIBC)
	$(LD) -e start -o $@ $(CRT0) m4.o m4y.o $(LIBC)

m4.o: m4.c vdef
	$(CC) $(CFLAGS) $(VDEF) -c $(INC) m4.c

m4y.c: m4y.y
	$(YACC) m4y.y ; mv y.tab.c m4y.c

m4y.o: m4y.c
	$(CC) $(CFLAGS) -c $(INC) m4y.c

install: m4
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin
	rm -f $(PREFIX)/usr/bin/m4 ; cp m4 $(PREFIX)/usr/bin/m4 ; $(STRIP) $(PREFIX)/usr/bin/m4 ; chmod 751 $(PREFIX)/usr/bin/m4

clean:
	rm -f m4 m4.o m4y.c m4y.o y.tab.c

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a /lib/slibc.a:

vdef: FORCE
	sh ../../../vdef.sh '$(VDEF)'

FORCE:
