# liby: /lib/liby.a and /lib/sliby.a (the yacc library, nonsegmented and segmented), from the System III sources
# (tmp/sys3/usr/src/lib/liby: libmai.c is main.c, libzer.c is yyerror.c). Both libraries are made from the same sources
# (their Library.SC are equal, 02/10/83). WEGA changed main.c: return(yyparse()) (host/KNOWLEDGE.md,
# "liby.a, sliby.a").
#
#   make        liby.a sliby.a
#   make install PREFIX=dir   dir/lib/liby.a, dir/lib/sliby.a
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
LOBJS = main.o yyerror.o
SOBJS = main.s.o yyerror.s.o

all: build/nonseg/liby.a build/seg/sliby.a

build/nonseg/liby.a: FORCE
	test -d build/nonseg || mkdir build/nonseg ; cd build/nonseg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(CC) -f ../../Makefile liby.a

build/seg/sliby.a: FORCE
	test -d build/seg || mkdir build/seg ; cd build/seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(SCC) -f ../../Makefile sliby.a

install: all
	sh ../../../mkdirs.sh $(PREFIX)/lib
	cp build/nonseg/liby.a $(PREFIX)/lib/liby.a
	cp build/seg/sliby.a $(PREFIX)/lib/sliby.a

clean:
	-cd build/nonseg ; rm -f liby.a  $(LOBJS) Library.SC
	-cd build/seg    ; rm -f sliby.a $(SOBJS) Library.SC

##################
# bin targets
##################

liby.a: $(LOBJS) ../../Library.SC
	cp ../../Library.SC ./Library.SC
	rm -f liby.a
	$(AR) r liby.a $(LOBJS) Library.SC

sliby.a: $(SOBJS) ../../Library.SC
	cp ../../Library.SC ./Library.SC
	rm -f sliby.a
	$(AR) r sliby.a $(SOBJS) Library.SC

###################
# obj targets
###################

main.o: ../../main.c
	$(CC) $(CFLAGS) -c $(INC) ../../main.c
yyerror.o: ../../yyerror.c
	$(CC) $(CFLAGS) -c $(INC) ../../yyerror.c
main.s.o: ../../main.c
	$(CC) $(CFLAGS) -c $(INC) ../../main.c
	mv main.o main.s.o
yyerror.s.o: ../../yyerror.c
	$(CC) $(CFLAGS) -c $(INC) ../../yyerror.c
	mv yyerror.o yyerror.s.o

FORCE:

.PHONY: all install clean
