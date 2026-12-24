# zeus/uts/sys: the kernel proper of ZEUS 3.21, library LIB1 (usr/sys/sys/LIB1); increment 250, in work: OBJ holds the
# modules that are byte-identical, the others are still missing. Start: src/wega/uts/sys (the diff against it is kept small).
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

# the order of the members is the order of the shipped LIB1. Not yet identical, their sources are here: trap (a scratch
# register in the profile block, twice), slp sys1 sig iget (unused words of the frames; slp: a scratch register in swtch too); srdwr (waits for the narrowed OLD_D24)
OBJ = main.o prf.o subr.o rdwri.o fio.o malloc.o alloc.o machdep.o nami.o pipe.o sysent.o sys3.o sys4.o sys2.o \
	acct.o text.o ureg.o lock.o break.o mkseg.o debug.o

all: $(OBJ)

.c.o:
	$(SCCVL) $(CFLAGS) -S $(INC) $<
	sed -f inline.sed $*.s > $*.i.s
	mv $*.i.s $*.s
	$(SCCVL) -c $*.s
	rm -f $*.s

clean:
	rm -f $(OBJ) *.s
