# uts: the WEGA kernel: conf (wega, boot, BOOTLIB, the start-up objects), ../../common/uts/sys (LIB1, one source with ZEUS), dev (LIB2), h (the headers).
# Compiled with the WEGA scc (the kernel is segmented; the boot loader in conf with cc), assembled with as/cas, archived with ar,
# linked with sld (wega) and ld (boot). ver.c is made from ver.c+ by chkout (the rule .c+.c of make).
#
#   make                       build wega, boot and the libraries
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects and the results
#
# Order: sys and dev first (LIB1, LIB2), then conf links wega with them; inet (the modules of a kernel with the network, for sysgen; WEGA 4.0)
# takes objects of both.

SHELL = /bin/sh

PREFIX = /
SUBDIRS = dev conf h inet

# the common part
SYS = ../../common/uts/sys
SYSV = VARIANT=wega VDEF=-DWEGA

all:
	cd $(SYS) ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all $(SYSV)
	for d in $(SUBDIRS); do cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all || exit 1 ; cd .. ; done

install:
	cd $(SYS) ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX) $(SYSV)
	for d in $(SUBDIRS); do cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX) || exit 1 ; cd .. ; done

clean:
	cd $(SYS) ; $(MAKE) clean
	for d in $(SUBDIRS); do cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) clean ; cd .. ; done

.PHONY: all install clean
