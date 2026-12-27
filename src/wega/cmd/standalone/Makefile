# standalone: the stand-alone programs sa.* with their library libb.a.
# Compiled with the WEGA cc and cas, archived with ar, linked with ld
# (no crt0, no libc: these run without the operating system).
# sa.diags has its own Makefile (sa.diags/Makefile), "all" and "install" call it.
#
#   make                       build the sa.* programs
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects, libb.a and the programs

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh
SHIP = -DSHIPPED

AS = as   # the original standalone build assembles with as
CC = cc
CFLAGS = -O -DSHIPPED
LD = ld
AR = ar
PREFIX = /
STRIP = strip

FILES = sa.cat sa.format sa.verify sa.mkfs sa.install sa.timer sa.shipdisk
STRIPPED = sa.cat sa.mkfs sa.install sa.timer
BMISC_C = ../../uts/conf/bmisc.c

SUBDIRS=	sa.diags

all: $(FILES) subdirs

subdirs:
	for d in $(SUBDIRS); do cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all ; cd .. ; done

wdc.o: wdc.s
	$(AS) -o $@ $<

sa.function.o: sa.function.s
	$(AS) -o $@ $<

bmisc.o: $(BMISC_C)
	$(CC) $(CFLAGS) -c -o bmisc.o $(INC) $(BMISC_C)

libb.a: sa.function.o bmisc.o
	rm -f libb.a
	$(AR) qc libb.a sa.function.o bmisc.o
	chmod 644 libb.a

sa.mkfs.o: sa.mkfs.c
	$(CC) $(CFLAGS) -c $(INC) $<

sa.mkfs: sa.mkfs.o libb.a
	$(LD) -o $@ sa.mkfs.o libb.a

sa.cat.o: sa.cat.c
	$(CC) $(CFLAGS) -c $(INC) $<

sa.cat: sa.cat.o libb.a
	$(LD) -o $@ sa.cat.o libb.a

sa.inout.o: sa.inout.s
	$(AS) -o $@ $<

sa.timer.o: sa.timer.c
	$(CC) $(CFLAGS) -c $(INC) $<

sa.timer: sa.timer.o sa.function.o sa.inout.o bmisc.o
	$(LD) -o $@ sa.timer.o sa.function.o sa.inout.o bmisc.o

sa.install.o: sa.install.c
	$(CC) $(CFLAGS) -c $(INC) $<

sa.install: sa.install.o libb.a
	$(LD) -o $@ sa.install.o libb.a

ft41.o: sa.format.c
	cp sa.format.c ft41.c
	$(CC) $(SHIP) -c -o ft41.o $(INC) ft41.c

sa.format: ft41.o wdc.o libb.a
	$(LD) -o $@ ft41.o wdc.o libb.a

vf41.o: sa.verify.c
	cp sa.verify.c vf41.c
	$(CC) $(SHIP) -c -o vf41.o $(INC) vf41.c

sa.verify: vf41.o wdc.o libb.a
	$(LD) -o $@ vf41.o wdc.o libb.a

sd41.o: sa.shipdisk.c
	cp sa.shipdisk.c sd41.c
	$(CC) $(SHIP) -c -o sd41.o $(INC) sd41.c

sa.shipdisk: sd41.o wdc.o libb.a
	$(LD) -o $@ sd41.o wdc.o libb.a

install: $(FILES)
	sh ../../../mkdirs.sh $(PREFIX)
	for p in $(FILES); do cp $$p $(PREFIX)/$$p; done
	for p in $(STRIPPED); do $(STRIP) $(PREFIX)/$$p; done
	for p in $(FILES); do chmod 400 $(PREFIX)/$$p; done
	for d in $(SUBDIRS); do cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX) ; cd .. ; done

clean:
	rm -f $(FILES) sd41.c ft41.c vf41.c libb.a bmisc.o  ft41.o  sa.cat.o  sa.function.o  sa.inout.o  sa.install.o  sa.mkfs.o  sa.timer.o  sd41.o  vf41.o  wdc.o
	for d in $(SUBDIRS); do cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) clean ; cd .. ; done

.PHONY: all subdirs install clean
