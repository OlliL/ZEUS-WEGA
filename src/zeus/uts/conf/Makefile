# zeus/uts/conf: the configuration directory of ZEUS 3.21 (usr/sys/conf) and usr/sys/h; increment 250.
#
#   make                       build the objects
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects
#
# NAME.icp.o and NAME.nicp.o: the kernel with and without an Intelligent Communication Processor, from one source. z.c and ver.c+
# are shipped as sources: sysgen compiles them with h/sysparm.h.

VARIANT = zeus
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head

SHELL = /bin/sh

SCCVL = sccvl
CAS = cas
CFLAGS = -O
PREFIX = /
IDIR = $(PREFIX)/usr/sys/conf
HDIR = $(PREFIX)/usr/sys/h

OBJ = conf1.o conf2.icp.o conf2.nicp.o event.icp.o event.nicp.o mch.o
SRCS = z.c ver.c+

all: $(OBJ)

conf1.o: conf1.c
	$(SCCVL) $(CFLAGS) -c $(INC) conf1.c

conf2.icp.o: conf2.c
	cp conf2.c conf2i.c
	$(SCCVL) $(CFLAGS) -c -DICP $(INC) conf2i.c
	mv conf2i.o conf2.icp.o
	rm -f conf2i.c

conf2.nicp.o: conf2.c
	cp conf2.c conf2n.c
	$(SCCVL) $(CFLAGS) -c $(INC) conf2n.c
	mv conf2n.o conf2.nicp.o
	rm -f conf2n.c

event.icp.o: event.s
	sed 's/ICPSIO[A-Z]INT/ICPINT/g' event.s > event.i.s
	$(CAS) -u -o event.icp.o event.i.s
	rm -f event.i.s

event.nicp.o: event.s
	sed 's/ICPSIO\([A-Z]INT\)/SIO\1/g' event.s > event.n.s
	$(CAS) -u -o event.nicp.o event.n.s
	rm -f event.n.s

mch.o: mch.s
	$(CAS) -u -o mch.o mch.s

install: all
	sh ../../../mkdirs.sh $(IDIR) $(HDIR)
	for f in $(OBJ) $(SRCS); do cp $$f $(IDIR)/$$f || exit 1; done
	cp $(SRCTOP)/$(VARIANT)/head/sys/sysparm.h $(HDIR)/sysparm.h

clean:
	rm -f $(OBJ) conf2i.* conf2n.* event.i.s event.n.s

.PHONY: all install clean
