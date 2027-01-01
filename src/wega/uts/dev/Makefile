# uts/dev: the device drivers, library LIB2 (usr/sys/dev/LIB2), and the sources shipped beside it.
# The modules of Zilog have a version string, those of WEGA none. The drivers of the optional devices (mt, rd, udev1 ... udev6) are dummy objects from *.d.s,
# as in the shipped LIB2. koppel.s, disk.s, the dummies: original assembler (as -u); clist.s: assembler for cas (cas -u).
#
#   make                       build LIB2
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects and LIB2

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

AS = as
AR = ar
CAS = cas
SCC = scc
CC = scc
CFLAGS = -O
PREFIX = /
IDIR = $(PREFIX)/usr/sys/dev

# the order of the members is the order of the shipped LIB2
OBJ = bio.o siok.o koppel.o ud.o fd.o mem.o sys.o tty.o tt0.o partab.o md.o \
	disk.o lp.o rd.o mt.o cpu2.o udev1.o udev2.o udev3.o udev4.o udev5.o \
	udev6.o clist.o dump.o gettime.o u130.o rtc72421.o \
	hwprobe.o

IFILES = blockdev.c chardev.c lp.c ttydev.c udev1.c udev2.c udev3.c udev4.c \
	udev5.c udev6.c LIB2

all: LIB2

LIB2: $(OBJ)
	rm -f LIB2
	$(AR) rc LIB2 $(OBJ)

.c.o:
	$(SCC) $(CFLAGS) -c $(INC) $<

# the modules of WEGA (no version string)
bio.o: bio.c
	$(CC) $(CFLAGS) -c $(INC) bio.c

cpu2.o: cpu2.c
	$(CC) $(CFLAGS) -c $(INC) cpu2.c

dump.o: dump.c
	$(CC) $(CFLAGS) -c $(INC) dump.c

fd.o: fd.c
	$(CC) $(CFLAGS) -c $(INC) fd.c

lp.o: lp.c
	$(CC) $(CFLAGS) -c $(INC) lp.c

md.o: md.c
	$(CC) $(CFLAGS) -c $(INC) md.c

siok.o: siok.c
	$(CC) $(CFLAGS) -c $(INC) siok.c

ud.o: ud.c
	$(CC) $(CFLAGS) -c $(INC) ud.c

# the clock modules, and what hardware is there: called by main.c of ../../../common/uts/sys
gettime.o: clock/gettime.c clock/clock.h
	$(CC) $(CFLAGS) -c $(INC) clock/gettime.c

u130.o: clock/u130.c clock/clock.h
	$(CC) $(CFLAGS) -c $(INC) clock/u130.c

rtc72421.o: clock/rtc72421.c clock/clock.h
	$(CC) $(CFLAGS) -c $(INC) clock/rtc72421.c

hwprobe.o: hwprobe.c
	$(CC) $(CFLAGS) -c $(INC) hwprobe.c

koppel.o: koppel.s
	$(AS) -u -o $@ koppel.s

disk.o: disk.s
	$(AS) -u -o $@ disk.s

# dummy objects
mt.o: mt.d.s
	$(AS) -u -o $@ mt.d.s
rd.o: rd.d.s
	$(AS) -u -o $@ rd.d.s
udev1.o: udev1.d.s
	$(AS) -u -o $@ udev1.d.s
udev2.o: udev2.d.s
	$(AS) -u -o $@ udev2.d.s
udev3.o: udev3.d.s
	$(AS) -u -o $@ udev3.d.s
udev4.o: udev4.d.s
	$(AS) -u -o $@ udev4.d.s
udev5.o: udev5.d.s
	$(AS) -u -o $@ udev5.d.s
udev6.o: udev6.d.s
	$(AS) -u -o $@ udev6.d.s

# C-ASM
clist.o: clist.s
	$(CAS) -u -o $@ clist.s

install: LIB2
	sh ../../../mkdirs.sh $(IDIR)
	for f in $(IFILES); do cp $$f $(IDIR)/$$f; done

clean:
	rm -f $(OBJ) LIB2

.PHONY: all install clean
