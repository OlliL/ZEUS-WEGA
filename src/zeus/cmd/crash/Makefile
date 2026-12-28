# crash: /etc/crash of ZEUS 3.21 (modules 1.1 and 1.4 of 05/27/84), segmented; base: crash of the Plexus (System III). Linked by
# sld -z; the start-up file of the system with the common _environ
#
#   make
#   make install PREFIX=dir
#   make clean

SHELL = /bin/sh

include ../../../common/cmd/Make.vars

VARIANT = zeus
SRCTOP = ../../..
INC = -DNETKERN -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
VDEF = -DZEUS
SLIBC = /lib/slibc.a
SCC = scc

OBJS = buf.o callout.o file.o inode.o main.o misc.o mount.o proc.o search.o stat.o text.o tty.o u.o seek.o

all: crash

.SUFFIXES:
.SUFFIXES: .c .o

.c.o:
	$(SCC) $(CFLAGS) -c $(INC) $<

crash: $(OBJS) $(SLIBC)
	$(SLD) -z -e start -o $@ $(SCRT0) $(OBJS) $(SLIBC)

$(OBJS): crash.h

main.o: cmd.h

/lib/slibc.a:

install: crash
	sh ../../../mkdirs.sh $(PREFIX)/etc
	cp crash $(PREFIX)/etc/crash ; $(STRIP) $(PREFIX)/etc/crash ; chmod 700 $(PREFIX)/etc/crash

clean:
	rm -f crash $(OBJS)

.PHONY: all install clean
