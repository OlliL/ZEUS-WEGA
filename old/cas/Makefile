# cas: the cas assembler (U8000 assembler), reconstructed from the binary /bin/cas.
#
#   make		 build/cas
#   make install PREFIX=dir
#   make clean
#   make oldcas	  old/cas: the cas of the old compilers v0, v0p and sccvc, -DOLD_CAS (the early jump optimization) and -DOLD_D13 (segmented code only)
#   make oldinstall PREFIX=dir  dir/lib/old/cas, dir/lib/v0y/cas
#
# The modules are linked in the order of MODULES. As in /bin/cas, text goes to segment 4, data
# and bss to segment 5 and the three tables of the symbol table (stable, itable, ntable) to
# the segments 7, 8 and 9.

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

# the compiler nearest to /bin/cas (sccvc, old/OLDCC.md); old/cas, built before sccvc exists, by the shipped scc
SCC = sccvc
SCCFLAGS = -O -I../../head/oldv7
# the flags of parser.c and assemble.c, compiled without -O (make shipped: -DSHIPPED)
NOOPT = -I../../head/oldv7
YACC = yacc
SLD = sld
SLDFLAGS = -i -e start -z -Mt4 -Md5 -Mb5
SCRT0 = /lib/scrt0.o
SLIBC = ../../lib/slibc-v11.a
PREFIX = /
STRIP = strip
ALL_OBJS = ifile.o instr.o scanner.o main.o nodes.o parser.o pst.o subr.o symbols.o ssymtab.o table1.o table2.o locntr.o expr.o p2loop.o ofile.o gen.o assemble.o getops.o error.o pstab.o jpr.o jpr2.o optim.o listing.o

all: build/cas

oldcas: old/cas oldy/cas oldvw/cas

build/cas: FORCE
	cd build ; $(MAKE) SRCTOP=../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../Makefile cas

old/cas: FORCE
	cd old ; $(MAKE) SRCTOP=../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../Makefile SCC=scc SLIBC=/lib/slibc.a SCCFLAGS="-O -I../../head/oldv7 -DOLD_CAS" ASMDEFS=-DOLD_D13 cas

# the cas of ccv0y (arithmetic, 08/81)
oldy/cas: FORCE
	cd oldy ; $(MAKE) SRCTOP=../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../Makefile SCC=scc SLIBC=/lib/slibc.a SCCFLAGS="-O -I../../head/oldv7 -DOLD_CAS -DOLD_CASY" ASMDEFS=-DOLD_D13 cas

# vw, the first one: built by the tools of the system as the other old versions, as the old drivers need it for the old libraries; make vw (vwinstall)
# puts the final one over it, built by old compilers with old libraries (increment 265)
oldvw/cas: FORCE
	cd oldvw ; $(MAKE) SRCTOP=../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../Makefile SCC=scc SLIBC=/lib/slibc.a SCCFLAGS="-O -I../../head/oldv7" cas

install: build/cas
	sh ../../src/mkdirs.sh $(PREFIX)/bin
	cp build/cas $(PREFIX)/bin/cas
	$(STRIP) $(PREFIX)/bin/cas

# vw: the shipped cas of WEGA 3.1, the old version vw (increment 205), dir/lib/vw; after make lib (its compiler and libc are old ones)
vwinstall: build/cas
	sh ../../src/mkdirs.sh $(PREFIX)/lib/vw
	cp build/cas $(PREFIX)/lib/vw/cas

oldinstall: old/cas oldy/cas oldvw/cas
	sh ../../src/mkdirs.sh $(PREFIX)/lib/old
	cp old/cas $(PREFIX)/lib/old/cas
	[ -d $(PREFIX)/lib/v0y ] || mkdir $(PREFIX)/lib/v0y
	cp oldy/cas $(PREFIX)/lib/v0y/cas
	[ -d $(PREFIX)/lib/vw ] || mkdir $(PREFIX)/lib/vw
	cp oldvw/cas $(PREFIX)/lib/vw/cas
	sh ../../src/mkdirs.sh $(PREFIX)/bin
	cp oldvw/cas $(PREFIX)/bin/casvw

clean:
	for dir in build old oldy oldvw ; do\
		FILES="$$dir/cas $$dir/parser.c $$dir/y.tab.c $$dir/y.tab.h";\
		for f in $(ALL_OBJS) stable.o itable.o ntable.o; do FILES="$$FILES $$dir/$$f"; done;\
		rm -f $$FILES;\
	done

##################
# bin targets
##################

cas: $(ALL_OBJS) stable.o itable.o ntable.o
	$(SLD) $(SLDFLAGS) $(SCRT0) $(ALL_OBJS) -Md7 stable.o -Md8 itable.o -Md9 ntable.o -Md5 $(SLIBC) -o cas

###################
# obj targets
###################

$(ALL_OBJS) stable.o itable.o ntable.o: ../cas.h
pst.o: ../pstdata.h

y.tab.h: parser.c

parser.c: ../parser.y
	$(YACC) -d ../parser.y
	mv y.tab.c parser.c

scanner.o: y.tab.h

parser.o: parser.c
	$(SCC) $(ASMDEFS) -c -I../ $(NOOPT) $(INC) parser.c
# without -O, as in /bin/cas; ASMDEFS: the switch of old/cas (also in parser.c and p2loop.c)
assemble.o: ../assemble.c
	$(SCC) $(ASMDEFS) -c $(NOOPT) $(INC) ../assemble.c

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
	$(SCC) $(SCCFLAGS) $(ASMDEFS) -c $(INC) ../p2loop.c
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

.PHONY: all oldcas install oldinstall clean
