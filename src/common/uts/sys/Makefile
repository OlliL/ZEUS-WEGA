# uts/sys: the kernel proper, library LIB1 (usr/sys/sys/LIB1), one source for ZEUS and WEGA (increment 262). What differs by system stands under #ifdef ZEUS, #ifdef WEGA. Made and installed by the
# Makefile of the uts of the system (src/zeus/uts, src/wega/uts), which links the kernel with it.
# sys1.o alone is installed for ZEUS too: the update of 3.21 leaves it beside LIB1 (increment 290).
#
#   make VARIANT=zeus VDEF=-DZEUS     build LIB1; default: WEGA
#   make install PREFIX=dir           install below dir (default /)
#   make clean                        remove the objects and LIB1
#
# ZEUS puts the interrupt and port functions of mch.s in line
# (inl.zeus.sed on the assembler text): dvi, evi, rvi, in, inb, out, outb, otirb, sotirb. inl.wega.sed: the same, dvi and evi
# also switch the nonvectored interrupt, as those of WEGA's mch.s do (the second CPU).

# the system: its headers, #ifdef; every object depends on it (vdef, ../../../vdef.sh)
VARIANT = wega
VDEF = -DWEGA
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head

SHELL = /bin/sh

SCC = scc
CFLAGS = -O
CAS = cas
AR = ar
PREFIX = /
IDIR = $(PREFIX)/usr/sys/sys

# the order of the members is the order of the shipped LIB1
OBJ = main.o trap.o sig.o iget.o prf.o slp.o subr.o rdwri.o fio.o malloc.o alloc.o machdep.o nami.o pipe.o sysent.o sys3.o \
	sys1.o sys4.o sys2.o acct.o text.o ureg.o lock.o break.o mkseg.o debug.o srdwr.o

all: LIB1

$(OBJ): vdef

vdef: FORCE
	sh $(SRCTOP)/vdef.sh '$(VDEF)'

FORCE:

LIB1: $(OBJ)
	rm -f LIB1
	$(AR) rc LIB1 $(OBJ)

.c.o:
	$(SCC) $(CFLAGS) -S $(VDEF) $(INC) $<
	sed -f inl.$(VARIANT).sed $*.s > $*.i.s
	mv $*.i.s $*.s
	$(SCC) -c $*.s
	rm -f $*.s

install: LIB1
	sh ../../../mkdirs.sh $(IDIR)
	cp LIB1 $(IDIR)/LIB1
	if [ $(VARIANT) = zeus ] ; then cp sys1.o $(IDIR)/sys1.o ; fi

clean:
	for f in $(OBJ); do rm -f $$f `basename $$f .o`.s `basename $$f .o`.i.s; done
	rm -f LIB1 vdef

.PHONY: all install clean
