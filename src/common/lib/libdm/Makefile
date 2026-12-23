# libdm: /usr/lib/libdm.a (03/29/83) and /usr/lib/slibdm.a (01/23/83) of ZEUS 3.21, nonsegmented and segmented: the library of the
# programs on a development module (dm(3)), whose files are on the S8000 (SYS, load(1)). New with ZEUS 3.21; no source known: written
# from the binary (doprnt.c from ../../cmd/csh/printf.c). By v1 (ccv1, sccv1). The assembler members of slibdm.a are other
# sources (sstartup, sexit, segio, io, decimal). Headers: arhdr.s, sarhdr.s, mkar.sh.
#
#   make        libdm.a slibdm.a
#   make install PREFIX=dir   dir/usr/lib/libdm.a, dir/usr/lib/slibdm.a
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccv1
SCC = sccv1
AS = as
CAS = casvw
PREFIX = /
SEGDEF =
CFLAGS = -O $(SEGDEF) $(SHIP)
# make shipped (../Makefile): BUILDDIR=shipped-, SHIP=-DSHIPPED, MKAR: ../../../shipar.sh (ar)
BUILDDIR =
SHIP =
MKAR = sh ../../mkar.sh
OBJS = abs.o close.o getc.o getchar.o goodmagic.o lseek.o opencreat.o printf.o atoi.o cnvt.o length.o putc.o \
	putchar.o read.o startup.o swab.o swap.o symscan.o readsym.o write.o defs.o drivers.o proto.o exit.o \
	tabs.o chario.o
SOBJS = abs.o close.o getc.o getchar.o goodmagic.o lseek.o opencreat.o printf.o doprnt.o atoi.o cnvt.o \
	length.o putc.o putchar.o read.o sstartup.o swab.o swap.o symscan.o readsym.o write.o defs.o drivers.o \
	proto.o sexit.o tabs.o segio.o io.o decimal.o

all: build/nonseg/libdm.a build/seg/slibdm.a

build/nonseg/libdm.a: FORCE
	test -d build/$(BUILDDIR)nonseg || mkdir build/$(BUILDDIR)nonseg ; cd build/$(BUILDDIR)nonseg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(CC) -f ../../Makefile libdm.a

build/seg/slibdm.a: FORCE
	test -d build/$(BUILDDIR)seg || mkdir build/$(BUILDDIR)seg ; cd build/$(BUILDDIR)seg ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) CC=$(SCC) SEGDEF=-DSEG -f ../../Makefile slibdm.a

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib
	cp build/$(BUILDDIR)nonseg/libdm.a $(PREFIX)/usr/lib/libdm.a
	cp build/$(BUILDDIR)seg/slibdm.a $(PREFIX)/usr/lib/slibdm.a

clean:
	cd build/nonseg ; rm -f libdm.a  arhdr.o $(OBJS) Library.SC
	cd build/seg    ; rm -f slibdm.a arhdr.o $(SOBJS) Library.SC

##################
# bin targets
##################

libdm.a: $(OBJS) ../../arhdr.s ../../mkar.sh ../../Library_n.SC
	cp ../../Library_n.SC ./Library.SC
	$(CAS) -u -o arhdr.o ../../arhdr.s
	$(MKAR) libdm.a arhdr.o $(OBJS) Library.SC

slibdm.a: $(SOBJS) ../../sarhdr.s ../../mkar.sh ../../Library_s.SC
	cp ../../Library_s.SC ./Library.SC
	$(CAS) -u -o arhdr.o ../../sarhdr.s
	$(MKAR) slibdm.a arhdr.o $(SOBJS) Library.SC

###################
# obj targets
###################

abs.o: ../../abs.c
	$(CC) $(CFLAGS) -c $(INC) ../../abs.c
close.o: ../../close.c ../../dm.h
	$(CC) $(CFLAGS) -c $(INC) ../../close.c
getc.o: ../../getc.c
	$(CC) $(CFLAGS) -c $(INC) ../../getc.c
getchar.o: ../../getchar.c
	$(CC) $(CFLAGS) -c $(INC) ../../getchar.c
goodmagic.o: ../../goodmagic.c
	$(CC) $(CFLAGS) -c $(INC) ../../goodmagic.c
lseek.o: ../../lseek.c ../../dm.h
	$(CC) $(CFLAGS) -c $(INC) ../../lseek.c
opencreat.o: ../../opencreat.c ../../dm.h
	$(CC) $(CFLAGS) -c $(INC) ../../opencreat.c
printf.o: ../../printf.c
	$(CC) $(CFLAGS) -c $(INC) ../../printf.c
doprnt.o: ../../doprnt.c
	$(CC) $(CFLAGS) -c $(INC) ../../doprnt.c
atoi.o: ../../atoi.c
	$(CC) $(CFLAGS) -c $(INC) ../../atoi.c
cnvt.o: ../../cnvt.c
	$(CC) $(CFLAGS) -c $(INC) ../../cnvt.c
length.o: ../../length.c
	$(CC) $(CFLAGS) -c $(INC) ../../length.c
putc.o: ../../putc.c
	$(CC) $(CFLAGS) -c $(INC) ../../putc.c
putchar.o: ../../putchar.c
	$(CC) $(CFLAGS) -c $(INC) ../../putchar.c
read.o: ../../read.c ../../dm.h
	$(CC) $(CFLAGS) -c $(INC) ../../read.c
swab.o: ../../swab.c
	$(CC) $(CFLAGS) -c $(INC) ../../swab.c
swap.o: ../../swap.c
	$(CC) $(CFLAGS) -c $(INC) ../../swap.c
symscan.o: ../../symscan.c
	$(CC) $(CFLAGS) -c $(INC) ../../symscan.c
readsym.o: ../../readsym.c
	$(CC) $(CFLAGS) -c $(INC) ../../readsym.c
write.o: ../../write.c ../../dm.h
	$(CC) $(CFLAGS) -c $(INC) ../../write.c
defs.o: ../../defs.c ../../dm.h
	$(CC) $(CFLAGS) -c $(INC) ../../defs.c
drivers.o: ../../drivers.c ../../dm.h
	$(CC) $(CFLAGS) -c $(INC) ../../drivers.c
proto.o: ../../proto.c ../../dm.h
	$(CC) $(CFLAGS) -c $(INC) ../../proto.c
tabs.o: ../../tabs.c ../../dm.h
	$(CC) $(CFLAGS) -c $(INC) ../../tabs.c
startup.o: ../../startup.s
	$(AS) -u -o startup.o ../../startup.s
exit.o: ../../exit.s
	$(AS) -u -o exit.o ../../exit.s
chario.o: ../../chario.s
	$(AS) -u -o chario.o ../../chario.s
sstartup.o: ../../sstartup.s
	$(AS) -u -o sstartup.o ../../sstartup.s
sexit.o: ../../sexit.s
	$(AS) -u -o sexit.o ../../sexit.s
segio.o: ../../segio.s
	$(AS) -u -o segio.o ../../segio.s
io.o: ../../io.s
	$(AS) -u -o io.o ../../io.s
decimal.o: ../../decimal.s
	$(AS) -u -o decimal.o ../../decimal.s

FORCE:

.PHONY: all install clean
