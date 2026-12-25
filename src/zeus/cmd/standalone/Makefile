# zeus/cmd/standalone: the stand-alone programs of the installation tape of ZEUS 3.21 (files 2 to 4 of the tape); increment 272.
# They run without the system, loaded by the boot program. WEGA's: src/wega/cmd/standalone.
#
#   make                       build the programs
#   make tape TAPE=dir         put them into dir (host/tapes/mktape.py takes them from there)
#   make install               nothing: they are on the tape only
#   make clean                 remove the objects and the programs
#
# Nonsegmented, not stripped, without a library. The system calls and the devices are the modules of the boot program, compiled
# here from ../../uts/boot; srt0.s is the start.

VARIANT = zeus
SRCTOP = ../../..
BOOT = $(SRCTOP)/zeus/uts/boot
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head

SHELL = /bin/sh

CCVQ = ccvq
CAS = cas
LD = ld
CFLAGS = -O
TAPE = .

PROGS = samkfs
IO = sio.o zd.o ct.o smd.o mt.o md.o

all: $(PROGS)

samkfs: srt0.o samkfs.o SYS.o conf.o misc.o $(IO)
	$(LD) -o samkfs srt0.o samkfs.o SYS.o conf.o misc.o $(IO)

srt0.o: srt0.s
	$(CAS) -u -o srt0.o srt0.s
samkfs.o: samkfs.c $(BOOT)/saio.h
	$(CCVQ) $(CFLAGS) -c -I$(BOOT) $(INC) samkfs.c

SYS.o: $(BOOT)/SYS.c $(BOOT)/saio.h
	$(CCVQ) $(CFLAGS) -c -I$(BOOT) $(INC) $(BOOT)/SYS.c
conf.o: $(BOOT)/conf.c $(BOOT)/saio.h
	$(CCVQ) $(CFLAGS) -c -I$(BOOT) $(INC) $(BOOT)/conf.c
misc.o: $(BOOT)/misc.c
	$(CCVQ) $(CFLAGS) -c $(INC) $(BOOT)/misc.c
sio.o: $(BOOT)/sio.c
	$(CCVQ) $(CFLAGS) -c $(INC) $(BOOT)/sio.c
zd.o: $(BOOT)/zd.c $(BOOT)/saio.h
	$(CCVQ) $(CFLAGS) -c -I$(BOOT) $(INC) $(BOOT)/zd.c
ct.o: $(BOOT)/ct.c $(BOOT)/saio.h
	$(CCVQ) $(CFLAGS) -c -I$(BOOT) $(INC) $(BOOT)/ct.c
smd.o: $(BOOT)/smd.c $(BOOT)/saio.h
	$(CCVQ) $(CFLAGS) -c -I$(BOOT) $(INC) $(BOOT)/smd.c
mt.o: $(BOOT)/mt.c $(BOOT)/saio.h
	$(CCVQ) $(CFLAGS) -c -I$(BOOT) $(INC) $(BOOT)/mt.c
md.o: $(BOOT)/md.c $(BOOT)/saio.h
	$(CCVQ) $(CFLAGS) -c -I$(BOOT) $(INC) $(BOOT)/md.c

tape: $(PROGS)
	for p in $(PROGS) ; do cp $$p $(TAPE)/$$p || exit 1 ; done

install:

clean:
	rm -f $(PROGS) *.o

.PHONY: all tape install clean
