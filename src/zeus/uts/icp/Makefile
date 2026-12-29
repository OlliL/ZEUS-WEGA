# zeus/uts/icp: the drivers of the intelligent communication processor of ZEUS 3.21 (usr/sys/icp/zpd), increment 250:
# the driver icp.o and the dummies (NAME.d.o, linked by sysgen when the ICP or its protocol is not configured).
#
#   make                       build the objects
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects
#
# sccvl as ../sys; here evi is called, not in line.

VARIANT = zeus
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head

SHELL = /bin/sh

SCCVL = sccvl
CFLAGS = -O
PREFIX = /
IDIR = $(PREFIX)/usr/sys/icp/zpd

# each in a directory of its name
SUB = acu apt bs3 bsc ilp itty oly sna x25
OBJ = icp.o icp.d.o acu.d.o apt.d.o bs3.d.o bsc.d.o ilp.d.o itty.d.o oly.d.o sna.d.o x25.d.o

all: $(OBJ)

.c.o:
	$(SCCVL) $(CFLAGS) -c $(INC) $<

install: all
	sh ../../../mkdirs.sh $(IDIR)
	cp icp.o $(IDIR)/icp.o
	cp icp.d.o $(IDIR)/icp.d.o
	for d in $(SUB); do sh ../../../mkdirs.sh $(IDIR)/$$d ; cp $$d.d.o $(IDIR)/$$d/$$d.d.o || exit 1; done

clean:
	rm -f $(OBJ)

.PHONY: all install clean
