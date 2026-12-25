# uts: the kernel of ZEUS 3.21 (increment 250, in work): sys (LIB1), dev (drivers, LIB2), icp, conf, fpe.
#
#   make                       build the libraries
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects and the results

SHELL = /bin/sh

PREFIX = /
SUBDIRS = sys dev icp conf fpe

all:
	for d in $(SUBDIRS); do cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all || exit 1 ; cd .. ; done

install:
	for d in $(SUBDIRS); do cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX) || exit 1 ; cd .. ; done

clean:
	for d in $(SUBDIRS); do cd $$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) clean ; cd .. ; done

.PHONY: all install clean
