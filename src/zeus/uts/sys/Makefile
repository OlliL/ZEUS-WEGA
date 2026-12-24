# zeus/uts/sys: the kernel proper of ZEUS 3.21, library LIB1 (usr/sys/sys/LIB1); increment 250, in work: OBJ holds the
# modules that are byte-identical, the others are still missing. Start: src/wega/uts/sys (the diff against it is kept small).
#
#   make            the modules
#   make clean      remove the objects
#
# sccvl, the compiler of the libraries of 08/83 (old/OLDCC.md). ZEUS puts the interrupt and port functions of mch.s in line
# (inline.sed on the assembler text): dvi, evi, rvi, in, inb, out, outb.

VARIANT = zeus
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head

SHELL = /bin/sh

SCCVL = sccvl
CFLAGS = -O

# the order of the members is the order of the shipped LIB1. Not yet identical, their sources are here: slp sys2 sys4 sig iget lock
# (unused words of the frames; slp: a scratch register in swtch too), srdwr (one instruction, twice); still missing: main trap prf subr rdwri machdep sys1 debug
OBJ = fio.o malloc.o alloc.o nami.o pipe.o sysent.o sys3.o acct.o text.o ureg.o break.o mkseg.o

all: $(OBJ)

.c.o:
	$(SCCVL) $(CFLAGS) -S $(INC) $<
	sed -f inline.sed $*.s > $*.i.s
	mv $*.i.s $*.s
	$(SCCVL) -c $*.s
	rm -f $*.s

clean:
	rm -f $(OBJ) *.s
