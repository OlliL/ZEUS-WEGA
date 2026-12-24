# zeus/uts/sys: the kernel proper of ZEUS 3.21, library LIB1 (usr/sys/sys/LIB1); increment 250. Start: src/wega/uts/sys (the
# diff against it is kept small). 26 of 27 modules are byte-identical, srdwr waits for the narrowed OLD_D24.
#
#   make            the modules
#   make clean      remove the objects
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

# the order of the members is the order of the shipped LIB1
OBJ = main.o trap.o sig.o iget.o prf.o slp.o subr.o rdwri.o fio.o malloc.o alloc.o machdep.o nami.o pipe.o sysent.o sys3.o \
	sys1.o sys4.o sys2.o acct.o text.o ureg.o lock.o break.o mkseg.o debug.o

all: $(OBJ)

.c.o:
	$(SCCVL) $(CFLAGS) -S $(INC) $<
	sed -f inline.sed $*.s > $*.i.s
	mv $*.i.s $*.s
	$(SCCVL) -c $*.s
	rm -f $*.s

clean:
	rm -f $(OBJ) *.s
