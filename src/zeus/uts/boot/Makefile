# zeus/uts/boot: the boot program of ZEUS 3.21 (/usr/boot and /usr/stand/boot, one file); increment 250.
#
#   make                       build boot
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects and the program
#
# fpp.u.code: the microcode of the floating point processor, which boot loads from the root: data, no source of it is known (owner 2026-12-25).
#
# Nonsegmented, stripped, without a library. It has a header <saio.h> of its own: 8 files and an ioctl of the devices.

VARIANT = zeus
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head

SHELL = /bin/sh

CC = ccvq
CAS = casvx
LD = ldvx
STRIP = strip
CFLAGS = -O
PREFIX = /

# the order of the link
OBJ = M.o event.o boot.o trap.o fppboot.o fpp.o SYS.o cvt.o conf.o misc.o str.o sio.o zd.o ct.o smd.o mt.o md.o

all: boot

boot: $(OBJ)
	$(LD) -o boot $(OBJ)

M.o: M.s
	$(CAS) -u -o M.o M.s
event.o: event.s
	$(CAS) -u -o event.o event.s
fpp.o: fpp.s
	$(CAS) -u -o fpp.o fpp.s

boot.o: boot.c saio.h
	$(CC) $(CFLAGS) -c $(INC) boot.c
trap.o: trap.c
	$(CC) $(CFLAGS) -c $(INC) trap.c
fppboot.o: fppboot.c
	$(CC) $(CFLAGS) -c $(INC) fppboot.c
SYS.o: SYS.c saio.h
	$(CC) $(CFLAGS) -c $(INC) SYS.c
cvt.o: cvt.c
	$(CC) $(CFLAGS) -c $(INC) cvt.c
conf.o: conf.c saio.h
	$(CC) $(CFLAGS) -c $(INC) conf.c
misc.o: misc.c
	$(CC) $(CFLAGS) -c $(INC) misc.c
str.o: str.c
	$(CC) $(CFLAGS) -c $(INC) str.c
sio.o: sio.c
	$(CC) $(CFLAGS) -c $(INC) sio.c
zd.o: zd.c saio.h
	$(CC) $(CFLAGS) -c $(INC) zd.c
ct.o: ct.c saio.h
	$(CC) $(CFLAGS) -c $(INC) ct.c
smd.o: smd.c saio.h
	$(CC) $(CFLAGS) -c $(INC) smd.c
mt.o: mt.c saio.h
	$(CC) $(CFLAGS) -c $(INC) mt.c
md.o: md.c saio.h
	$(CC) $(CFLAGS) -c $(INC) md.c

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/stand
	rm -f $(PREFIX)/usr/boot $(PREFIX)/usr/stand/boot
	cp boot $(PREFIX)/usr/boot
	$(STRIP) $(PREFIX)/usr/boot
	chmod 444 $(PREFIX)/usr/boot
	ln $(PREFIX)/usr/boot $(PREFIX)/usr/stand/boot
	rm -f $(PREFIX)/fpp.u.code
	cp fpp.u.code $(PREFIX)/fpp.u.code
	chmod 400 $(PREFIX)/fpp.u.code

clean:
	rm -f boot $(OBJ)

.PHONY: all install clean
