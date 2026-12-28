# cparse, scparse: pass 1 of cc and scc (PCC front end) of ZEUS 3.21 UPDATE (increments 210, 286; WEGA 3.1's: tag v3.1-wega), reconstructed
# from /lib/cparse and /lib/scparse. scparse is the same source with -DSEG, the objects in seg. Both are segmented programs (E611, separate I and D).
# The code is more than one segment holds (310): segment 0, the modules of OBJS1 and the library in segment 1; the data and the .bss in segment 2
# (the .bss named, too: sld would put it into segment 1, where the kernel gives a code segment of -i no memory for it).
# The commons (large tables) stand in segment 3, where sld puts them.
#
#   make             build/nonseg/cparse, build/seg/scparse
#   make install PREFIX=dir
#   make clean
#
# The parser cgram1.y is made into cgram1.c by yacc.

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh
SCC = scc
SLD = sld
SLDFLAGS = -X -i -e start -z -Mt0 -Md2 -Mb2
YACC = yacc
CFLAGS = -O
PREFIX = /
STRIP = strip
LIBC = /lib/slibc.a
SCRT0 = /lib/scrt0.o

OBJS0 = cgram1.o xdefs1.o scan1.o pftn1.o trees1.o optim1.o code1.o local1.o
OBJS1 = comm1.o vinit1.o sym1.o sym2.o
NONSEG_OBJS = $(OBJS0) $(OBJS1)
SEG_OBJS = $(NONSEG_OBJS)
ALL_TARGETS = build/nonseg/cparse build/seg/scparse

all: $(ALL_TARGETS)

build/nonseg/cparse: FORCE
	cd build/nonseg    ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile cparse

build/seg/scparse: FORCE
	cd build/seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scparse CFLAGS="$(CFLAGS) -DSEG"

clean:
	for d in $(ALL_TARGETS) ; do\
		dir=`expr $$d : '\(.*\)/[^/]*'`;\
		FILES="$$dir/cparse $$dir/scparse $$dir/cgram1.c";\
		for f in $(NONSEG_OBJS) $(SEG_OBJS); do FILES="$$FILES $$dir/$$f"; done;\
		rm -f $$FILES;\
	done

install: $(ALL_TARGETS)
	sh ../../../../mkdirs.sh $(PREFIX)/lib
	cp build/nonseg/cparse $(PREFIX)/lib/cparse
	$(STRIP) $(PREFIX)/lib/cparse
	cp build/seg/scparse   $(PREFIX)/lib/scparse
	$(STRIP) $(PREFIX)/lib/scparse

##################
# bin targets
##################

cparse: $(NONSEG_OBJS)
	$(SLD) $(SLDFLAGS) -o $@ $(SCRT0) $(OBJS0) -Mt1 $(OBJS1) $(LIBC)

scparse: $(SEG_OBJS)
	$(SLD) $(SLDFLAGS) -o $@ $(SCRT0) $(OBJS0) -Mt1 $(OBJS1) $(LIBC)

###################
# obj targets
###################

$(NONSEG_OBJS): ../../mfile1 ../../../mip/manifest ../../../z8000/macdefs

cgram1.c: ../../cgram1.y
	$(YACC) ../../cgram1.y
	mv y.tab.c cgram1.c
cgram1.o: cgram1.c
	$(SCC) $(CFLAGS) -I../../ -c $(INC) cgram1.c
xdefs1.o: ../../xdefs1.c
	$(SCC) $(CFLAGS) -c $(INC) ../../xdefs1.c
scan1.o: ../../scan1.c
	$(SCC) $(CFLAGS) -c $(INC) ../../scan1.c
pftn1.o: ../../pftn1.c
	$(SCC) $(CFLAGS) -c $(INC) ../../pftn1.c
trees1.o: ../../trees1.c
	$(SCC) $(CFLAGS) -c $(INC) ../../trees1.c
optim1.o: ../../optim1.c ../../../mip/optim.2.5
	$(SCC) $(CFLAGS) -c $(INC) ../../optim1.c
code1.o: ../../code1.c
	$(SCC) $(CFLAGS) -c $(INC) ../../code1.c
local1.o: ../../local1.c
	$(SCC) $(CFLAGS) -c $(INC) ../../local1.c
comm1.o: ../../comm1.c ../../../mip/common.2.5
	$(SCC) $(CFLAGS) -c $(INC) ../../comm1.c
vinit1.o: ../../vinit1.c
	$(SCC) $(CFLAGS) -c $(INC) ../../vinit1.c
sym1.o: ../../sym1.c
	$(SCC) $(CFLAGS) -c $(INC) ../../sym1.c
sym2.o: ../../sym2.c
	$(SCC) $(CFLAGS) -c $(INC) ../../sym2.c

FORCE:

.PHONY: all install clean
