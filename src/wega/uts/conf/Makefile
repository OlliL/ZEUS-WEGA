# uts/conf: the kernel configuration: wega (the kernel, linked from the start-up objects, LIB1 and LIB2), boot (the boot loader from
# bstart.o and BOOTLIB) and the files that sysgen needs in usr/sys/conf. make.wega and make.boot are the shipped files that sysgen
# uses; this Makefile does the same steps.
# ver.c is made from ver.c+ by chkout (the rule .c+.c of the native make); its text contains the date of the checkout.
# u.o is made from u.s by as and mku.sh (the segment of _u); the boot loader is compiled with cc (non-segmented), the kernel part with scc.
#
#   make                       build wega, boot and the objects
#   make install PREFIX=dir    install below dir (default /)
#   make floppies FLOPPIES=dir put the kernel of the start disk (start/wega) into dir
#   make disk2/wega [Z2=n]     the kernel of a disk with a /z of n blocks (default 200000: disk 2 of the release, increment 180)
#   make clean                 remove the objects and the results

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

AS = as
CAS = cas
CC = cc
SCC = scc
CFLAGS = -O
CHKOUT = chkout
LD = ld
SLD = sld
PREFIX = /
IDIR = $(PREFIX)/usr/sys/conf

# the objects of the boot loader, in the order of the shipped BOOTLIB
BL_OBJ = bmch.o boot.o bsys.o bconf.o bmisc.o bmd.o bfd.o bud.o brm.o
# the objects that go to usr/sys/conf and into the link of wega
OBJ = bstart.o conf.o event.o fpe.o mch.o u.o wpar.o
WEGA_OBJ = wpar.o ../dev/wega/event.o mch.o u.o ver.o fpe.o conf.o ../sys/LIB1 ../dev/wega/LIB2W

IFILES = BOOTLIB bstart.c bstart.o conf.o event.o fpe.o make.boot make.wega \
	mch.o u.o ver.c+ wpar.c

all: wega boot event.o wpar30/wpar.o

wega: $(WEGA_OBJ)
	$(SLD) -Ns -o wega -e start -X -i -Ms62 $(WEGA_OBJ)

boot: bstart.o BOOTLIB
	$(LD) -s -e start -b 0x8000 -o boot bstart.o BOOTLIB

# the headers of the shipped archive: arhdr.s, ../mkar.sh
BOOTLIB: $(BL_OBJ) arhdr.s ../mkar.sh
	$(CAS) -u -o arhdr.o arhdr.s
	sh ../mkar.sh BOOTLIB arhdr.o $(BL_OBJ)

# the kernel of the start disk (increment 180): the line of make.wega, as sysgen links it (../dev/LIB2 and the event.o of conf,
# where wega has the LIB2W and event.o of dev/wega); its ver.c checked out at 27.06.1989 14:38:13 (CHKOUT_TIME: the clock of
# chkout under the emulator, host/tools/wbin.sh; WEGA itself takes its own clock)
START_OBJ = wpar.o event.o mch.o u.o start/ver.o fpe.o conf.o ../sys/LIB1 ../dev/LIB2

start/wega: $(START_OBJ)
	$(SLD) -Ns -o start/wega -e start -X -i -Ms62 $(START_OBJ)

start/ver.o: ver.c+
	sh ../../../mkdirs.sh start
	cd start ; CHKOUT_TIME=614975893 $(CHKOUT) ../ver.c+ ; $(SCC) -c -I../$(SRCTOP)/$(VARIANT)/head -I../$(SRCTOP)/common/head ver.c

# the kernel of disk 2 of the release (increment 180): wega with another size of /z (md4), the rest as wega; wpar.c compiled
# in disk2/c with a copy of the headers in disk2/h (../h/mdsize.h with Z2 for Z; ../h itself is installed as it is)
Z2 = 200000
DISK2_OBJ = disk2/c/wpar.o ../dev/wega/event.o mch.o u.o ver.o fpe.o conf.o ../sys/LIB1 ../dev/wega/LIB2W

disk2/wega: $(DISK2_OBJ)
	$(SLD) -Ns -o disk2/wega -e start -X -i -Ms62 $(DISK2_OBJ)

disk2/c/wpar.o: wpar.c ../h/sysparm.h ../h/mdsize.h ../h/ver.h
	sh ../../../mkdirs.sh disk2/c disk2/h
	cp wpar.c disk2/c/wpar.c
	cp ../h/sysparm.h ../h/ver.h disk2/h
	sed 's/^#define Z	.*/#define Z	$(Z2)/' ../h/mdsize.h > disk2/h/mdsize.h
	cd disk2/c ; $(SCC) $(CFLAGS) -c -I../../$(SRCTOP)/$(VARIANT)/head -I../../$(SRCTOP)/common/head wpar.c

floppies: start/wega
	cp start/wega $(FLOPPIES)/wega

../dev/LIB2:
	cd ../dev ; $(MAKE) LIB2

# ../sys/LIB1 and ../dev/LIB2 are made by "make" in uts
../sys/LIB1:
	cd ../sys ; $(MAKE) LIB1

../dev/wega/LIB2W:
	cd ../dev/wega ; $(MAKE) LIB2W

../dev/wega/event.o:
	cd ../dev/wega ; $(MAKE) event.o

.c.o:
	$(CC) $(CFLAGS) -c $(INC) $<

conf.o: conf.c
	$(SCC) $(CFLAGS) -c $(INC) conf.c

wpar.o: wpar.c ../h/sysparm.h ../h/mdsize.h ../h/ver.h
	$(SCC) $(CFLAGS) -c $(INC) wpar.c

# the wpar.o installed in usr/sys/conf is older than wpar.c and the wega linked here: its own source and configuration
wpar30/wpar.o: wpar30/wpar.c wpar30/sysparm.h wpar30/mdsize.h wpar30/ver.h
	cd wpar30 ; $(SCC) $(CFLAGS) -c -I../$(SRCTOP)/$(VARIANT)/head -I../$(SRCTOP)/common/head wpar.c

ver.c: ver.c+
	$(CHKOUT) ver.c+

ver.o: ver.c
	$(SCC) -c $(INC) ver.c

# the assembler sources (original PLZ/ASM)
bmch.o: bmch.s
	$(AS) -u -o $@ bmch.s
brm.o: brm.s
	$(AS) -u -o $@ brm.s
bud.o: bud.s
	$(AS) -u -o $@ bud.s
event.o: event.s
	$(AS) -u -o $@ event.s
fpe.o: fpe.s
	$(AS) -u -o $@ fpe.s
mch.o: mch.s
	$(AS) -u -o $@ mch.s

# as cannot give _u its segment: mku.sh sets it
u.o: u.s mku.sh
	$(AS) -u -o u1.o u.s
	sh mku.sh u1.o u.o
	rm -f u1.o

install: all
	sh ../../../mkdirs.sh $(IDIR)
	for f in $(IFILES); do cp $$f $(IDIR)/$$f; done
	cp wpar30/wpar.o $(IDIR)/wpar.o
	cp boot $(PREFIX)/boot
	cp boot $(PREFIX)/usr/boot
	cp wega $(PREFIX)/wega

clean:
	rm -f $(BL_OBJ) $(OBJ) arhdr.o ver.c ver.o BOOTLIB wega boot wpar30/wpar.o
	rm -rf start disk2

.PHONY: all install floppies clean
