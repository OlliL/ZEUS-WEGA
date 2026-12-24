# zeus/uts/sys: the kernel proper of ZEUS 3.21, library LIB1 (usr/sys/sys/LIB1); increment 250. Start: src/wega/uts/sys (the
# diff against it is kept small). All 27 modules are byte-identical.
#
#   make                       build LIB1 (the member headers of the original: arhdr.s, ../mkar.sh)
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects and LIB1
#
# sccvl, the compiler of the libraries of 08/83 (old/OLDCC.md). ZEUS puts the interrupt and port functions of mch.s in line
# (inline.sed on the assembler text): dvi, evi, rvi, in, inb, out, outb,
# otirb, sotirb.

VARIANT = zeus
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head

SHELL = /bin/sh

SCCVL = sccvl
CFLAGS = -O
CAS = casvw
PREFIX = /
IDIR = $(PREFIX)/usr/sys/sys

# the order of the members is the order of the shipped LIB1
OBJ = main.o trap.o sig.o iget.o prf.o slp.o subr.o rdwri.o fio.o malloc.o alloc.o machdep.o nami.o pipe.o sysent.o sys3.o \
	sys1.o sys4.o sys2.o acct.o text.o ureg.o lock.o break.o mkseg.o debug.o srdwr.o

all: LIB1

LIB1: $(OBJ) arhdr.s ../mkar.sh
	$(CAS) -u -o arhdr.o arhdr.s
	sh ../mkar.sh LIB1 arhdr.o $(OBJ)

.c.o:
	$(SCCVL) $(CFLAGS) -S $(INC) $<
	sed -f inline.sed $*.s > $*.i.s
	mv $*.i.s $*.s
	$(SCCVL) -c $*.s
	rm -f $*.s

install: LIB1
	sh ../../../mkdirs.sh $(IDIR)
	cp LIB1 $(IDIR)/LIB1

clean:
	for f in $(OBJ); do rm -f $$f `basename $$f .o`.s `basename $$f .o`.i.s; done
	rm -f arhdr.o LIB1

.PHONY: all install clean
