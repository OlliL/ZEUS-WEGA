# crash: /etc/crash of ZEUS 3.21 (modules 1.1 and 1.4 of 05/27/84), segmented; base: crash of the Plexus (System III). sccvw, the segmented
# libc of the system, sld -z; the start-up file from crt0.list with the common _environ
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
SLIBC_SYS = ../../../common/lib/libc/build/seg/slibc.a
SCCVW = sccvw
CRT = ../../../common/lib/libc/nonseg/crt

OBJS = buf.o callout.o file.o inode.o main.o misc.o mount.o proc.o search.o stat.o text.o tty.o u.o seek.o

all: crash

.SUFFIXES:
.SUFFIXES: .c .o

.c.o:
	$(SCCVW) $(CFLAGS) -c $(INC) $<

crash: scrt0.o $(OBJS) $(SLIBC_SYS)
	$(SLD) -z -e start -o $@ scrt0.o $(OBJS) $(SLIBC_SYS)

$(OBJS): crash.h

main.o: cmd.h

scrt0.s: $(CRT)/scrt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh crash | sed -e 's/^	ldl	<<[0-9]>>%0000,rr2$$/	ldl	_environ,rr2/' | awk '{ print } /^	.extern	__callex$$/ { print "	.comm	4,_environ" }' > $@

scrt0.o: scrt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/scrt0.o $@; else $(CAS) -u -o $@ scrt0.s; fi

/lib/slibc.a:

install: crash
	sh ../../../mkdirs.sh $(PREFIX)/etc
	cp crash $(PREFIX)/etc/crash ; $(STRIP) $(PREFIX)/etc/crash ; chmod 700 $(PREFIX)/etc/crash

clean:
	rm -f crash $(OBJS) scrt0.o scrt0.s

.PHONY: all install clean
