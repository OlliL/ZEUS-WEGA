# adb: /bin/adb of WEGA, the adb of Zilog's ZEUS 3.2 (no source known): written from the binary on the base of Plexus'
# cmd/adb/z8000 (the System III adb for the Z8000). Segmented and nonsegmented s.out files, the user block of a segmented
# kernel (suser.h), crash dumps and /dev/mem with -k (kva.c and kpa.c of ps), the disassembler disasm(3) of libu8000 (WEGA 3.1; ZEUS 3.21: libz8000).
# The shipped cc -O, separate I and D (-i); the objects in alphabetical order, fpcvt.s last; libu8000 and kva.o, kpa.o
# behind them.
#
#   make              build ./adb
#   make install PREFIX=dir
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccvw
CAS = casvw
LD = ldvw
CFLAGS = -O
PREFIX = /
STRIP = strip
# the libc of WEGA 3.1 (libc-v21.a, slibc-v14.a: vw, increment 205)
LIBC = ../../../../old/lib/libc-v21.a
LIBU = ../../../../old/lib/libu8000-v1.a
CRT = ../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =

OBJECTS = access.o command.o expr.o findfn.o format.o init.o input.o main.o message.o opset.o output.o pcs.o \
	print.o runpcs.o setup.o sym.o version.o fpcvt.o

all: adb

adb: crt0.o $(OBJECTS) $(LIBU) kva.o kpa.o $(LIBC)
	$(LD) -i -e start -o $@ crt0.o $(OBJECTS) $(LIBU) kva.o kpa.o $(LIBC)

crt0.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh adb > $@

crt0.o: crt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0.s; fi

fpcvt.o: fpcvt.s
	$(CAS) -u -o $@ fpcvt.s

kva.o: ../ps/kva.c
	$(CC) $(CFLAGS) -c $(INC) ../ps/kva.c

kpa.o: ../ps/kpa.c
	$(CC) $(CFLAGS) -c $(INC) ../ps/kpa.c

$(OBJECTS): defs.h glob.h mac.h mode.h machine.h suser.h

.c.o:
	$(CC) $(CFLAGS) -c $(INC) $<

install: adb
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp adb $(PREFIX)/bin/adb
	$(STRIP) $(PREFIX)/bin/adb

clean:
	rm -f access.o command.o expr.o findfn.o format.o fpcvt.o init.o input.o kpa.o kva.o main.o message.o opset.o output.o pcs.o print.o runpcs.o setup.o sym.o version.o
	rm -f crt0.o crt0.s adb

.PHONY: all install clean


# the libraries are not made here (the shipped build: /lib/libc.a, /usr/lib/libz8000.a)
/lib/libc.a /usr/lib/libz8000.a:
