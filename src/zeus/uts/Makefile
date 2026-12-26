# uts: the kernel of ZEUS 3.21 (increment 250): ../../common/uts/sys (LIB1, one source with WEGA), dev (drivers, LIB2), icp, conf, fpe,
# and from them the kernel zeus, as sysgen links it: no ICP, all disks, mag tape, printer, cartridge tape; boot: the boot program;
# inet: the modules of a kernel with the network (ZEUS 4.0), for sysgen (last: it takes objects of the others).
#
#   make                       build the objects, the libraries and zeus
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects and the results

SHELL = /bin/sh

PREFIX = /
SUBDIRS = dev icp conf fpe boot inet
SLD = sld

# the common part
SYS = ../../common/uts/sys
SYSV = VARIANT=zeus VDEF=-DZEUS

# the order of sysgen
ICPD = icp/icp.d.o icp/itty.d.o icp/ilp.d.o icp/x25.d.o icp/bsc.d.o icp/sna.d.o icp/oly.d.o icp/acu.d.o icp/apt.d.o icp/bs3.d.o
KOBJ = conf/event.nicp.o conf/conf1.o conf/conf2.nicp.o conf/z.o conf/mch.o conf/ver.o fpe/fpe.o dev/mt.o dev/lpr.o dev/ct.o \
	$(ICPD) dev/md.o dev/zd.o dev/smd.o $(SYS)/LIB1 dev/LIB2

all:
	cd $(SYS) ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all $(SYSV)
	for d in $(SUBDIRS); do cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all || exit 1 ; cd .. ; done
	$(MAKE) $(MAKEARGS) zeus

zeus: $(KOBJ)
	$(SLD) -Ns -o zeus -e start -X -i -Ms62 $(KOBJ)

install:
	cd $(SYS) ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX) $(SYSV)
	for d in $(SUBDIRS); do cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX) || exit 1 ; cd .. ; done
	$(MAKE) $(MAKEARGS) zeus
	rm -f $(PREFIX)/zeus $(PREFIX)/zeus2_3.21
	cp zeus $(PREFIX)/zeus
	chmod 755 $(PREFIX)/zeus
	ln $(PREFIX)/zeus $(PREFIX)/zeus2_3.21

clean:
	cd $(SYS) ; $(MAKE) clean
	for d in $(SUBDIRS); do cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) clean ; cd .. ; done
	rm -f zeus

.PHONY: all install clean
