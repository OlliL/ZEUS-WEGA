# zeus/uts/fpe: the floating point emulator of the kernel of ZEUS 3.21 (usr/sys/fpe/fpe.o); increment 250.
#
#   make                       build fpe.o
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects
#
# The names of the two objects stand in the symbol table of fpe.o.

SHELL = /bin/sh

AS = as
SLD = sldvx
PREFIX = /
IDIR = $(PREFIX)/usr/sys/fpe

all: fpe.o

fpe.o: zsysdep.o zall.o
	$(SLD) -r -o fpe.o zsysdep.o zall.o

zsysdep.o: zsysdep.s
	$(AS) -u -o zsysdep.o zsysdep.s

zall.o: zall.s
	$(AS) -u -o zall.o zall.s

install: all
	sh ../../../mkdirs.sh $(IDIR)
	cp fpe.o $(IDIR)/fpe.o

clean:
	rm -f fpe.o zsysdep.o zall.o

.PHONY: all install clean
