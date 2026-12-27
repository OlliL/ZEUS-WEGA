# yacc: the parser generator (usr/bin/yacc, segmented) and its skeleton yaccpar (/usr/lib/yaccpar, the file of the WEGA
# root). yacc: y1.c .. y4.c, dextern, files of System III with the WEGA sccsids.
#
#   make                       build ./yacc
#   make install PREFIX=dir    install below dir/ (the modes of the WEGA root)

# the make rules (.c.o) and $(CC): the cc of the system
# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = cc
SHELL = /bin/sh

SCC = scc
SCCFLAGS = -O -DSHIPPED
SLD = sld
SLDFLAGS = -i -z -e start
SLIBC = /lib/slibc.a
SCRT0 = /lib/scrt0.o
PREFIX = /
STRIP = strip
OBJS = y1.o y2.o y3.o y4.o

all: yacc

yacc: $(OBJS) $(SLIBC)
	$(SLD) $(SLDFLAGS) $(SCRT0) $(OBJS) $(SLIBC) -o $@

.c.o:
	$(SCC) $(SCCFLAGS) -c $(INC) $<

$(OBJS): dextern files

install: yacc
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin $(PREFIX)/usr/lib
	rm -f $(PREFIX)/usr/bin/yacc ; cp yacc $(PREFIX)/usr/bin/yacc ; $(STRIP) $(PREFIX)/usr/bin/yacc ; chmod 751 $(PREFIX)/usr/bin/yacc
	rm -f $(PREFIX)/usr/lib/yaccpar ; cp yaccpar $(PREFIX)/usr/lib/yaccpar ; chmod 644 $(PREFIX)/usr/lib/yaccpar

# the library of the system
/lib/slibc.a:

clean:
	rm -f y1.o y2.o y3.o y4.o yacc

.PHONY: all install clean
