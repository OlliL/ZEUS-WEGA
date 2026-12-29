# cas: the cas assembler (U8000 assembler), reconstructed from the binary /bin/cas of ZEUS 3.21.
#
#   make		 build/cas
#   make install PREFIX=dir
#   make clean
#
# The modules are linked in the order of MODULES. As in /bin/cas, text goes to segment 4, data
# and bss to segment 5 and the three tables of the symbol table (stable, itable, ntable) to
# the segments 7, 8 and 9.

# the make rules (.c.o) and $(CC): the shipped cc of WEGA 3.1 (vw, increment 205)
# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = ccvw
SHELL = /bin/sh

# the scc of ZEUS 3.21 (sccvz, old/OLDCC.md; the cas of the old compilers is in ../../../../old/cas)
SCC = sccvz
SCCFLAGS = -O
# the flags of parser.c and assemble.c, compiled without -O (make shipped: -DSHIPPED)
NOOPT =
YACC = yacc
SLD = sldvw
SLDFLAGS = -i -e start -z -Mt4 -Md5 -Mb5
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/scrt0.o), copied by the cp of the guest
# ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =
# the scrt0.o of the libc; empty in make shipped, which does not build the libc in its place
LIBCRT0 = ../../../lib/libc/build/seg/scrt0.o
SLIBC = ../../../lib/libc/build/seg/slibc.a
PREFIX = /
STRIP = strip
ALL_OBJS = ifile.o instr.o scanner.o main.o nodes.o parser.o pst.o subr.o symbols.o ssymtab.o table1.o table2.o locntr.o expr.o p2loop.o ofile.o gen.o assemble.o getops.o error.o pstab.o jpr.o jpr2.o optim.o listing.o

all: build/cas

build/cas: FORCE
	cd build ; $(MAKE) SRCTOP=../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../Makefile cas

install: build/cas
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp build/cas $(PREFIX)/bin/cas
	$(STRIP) $(PREFIX)/bin/cas

clean:
	for dir in build ; do\
		FILES="$$dir/cas $$dir/scrt0.o $$dir/parser.c $$dir/y.tab.c $$dir/y.tab.h";\
		for f in $(ALL_OBJS) stable.o itable.o ntable.o; do FILES="$$FILES $$dir/$$f"; done;\
		rm -f $$FILES;\
	done

##################
# bin targets
##################

cas: scrt0.o $(ALL_OBJS) stable.o itable.o ntable.o
	$(SLD) $(SLDFLAGS) scrt0.o $(ALL_OBJS) -Md7 stable.o -Md8 itable.o -Md9 ntable.o -Md5 $(SLIBC) -o cas

###################
# obj targets
###################

# the scrt0.o of the libc (ZEUS's /lib/scrt0.o)
scrt0.o: $(LIBCRT0)
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/scrt0.o $@; else cp $(LIBCRT0) $@; fi

$(ALL_OBJS) stable.o itable.o ntable.o: ../cas.h
pst.o: ../pstdata.h

y.tab.h: parser.c

parser.c: ../parser.y
	$(YACC) -d ../parser.y
	mv y.tab.c parser.c

scanner.o: y.tab.h

parser.o: parser.c
	$(SCC) -c -I../ $(NOOPT) $(INC) parser.c
# without -O, as in /bin/cas
assemble.o: ../assemble.c
	$(SCC) -c $(NOOPT) $(INC) ../assemble.c

stable.o: ../stable.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../stable.c
itable.o: ../itable.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../itable.c
ntable.o: ../ntable.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../ntable.c

ifile.o: ../ifile.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../ifile.c
instr.o: ../instr.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../instr.c
scanner.o: ../scanner.c
	$(SCC) $(SCCFLAGS) -I. -c $(INC) ../scanner.c
main.o: ../main.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../main.c
nodes.o: ../nodes.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../nodes.c
pst.o: ../pst.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../pst.c
subr.o: ../subr.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../subr.c
symbols.o: ../symbols.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../symbols.c
ssymtab.o: ../ssymtab.c ../plzperm.h
	$(SCC) $(SCCFLAGS) -c $(INC) ../ssymtab.c
table1.o: ../table1.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../table1.c
table2.o: ../table2.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../table2.c
locntr.o: ../locntr.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../locntr.c
expr.o: ../expr.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../expr.c
p2loop.o: ../p2loop.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../p2loop.c
ofile.o: ../ofile.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../ofile.c
gen.o: ../gen.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../gen.c
getops.o: ../getops.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../getops.c
error.o: ../error.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../error.c
pstab.o: ../pstab.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../pstab.c
jpr.o: ../jpr.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../jpr.c
jpr2.o: ../jpr2.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../jpr2.c
optim.o: ../optim.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../optim.c
listing.o: ../listing.c
	$(SCC) $(SCCFLAGS) -c $(INC) ../listing.c

FORCE:

.PHONY: all install clean
