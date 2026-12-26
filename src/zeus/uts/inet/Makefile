# zeus/uts/inet: the kernel of ZEUS with the network (increment 400): what sysgen links when the network is wanted (usr/sys/inet),
# and zeus.net, the kernel as in .. with it. The common part: ../../../common/uts/net/Makefile, which also tells about the segments.
#
#   make                       build the objects and zeus.net
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects and zeus.net

VARIANT = zeus
VDEF = -DZEUS
SRCTOP = ../../..
NET = $(SRCTOP)/common/uts/net
HEAD = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
INC = -DINET $(HEAD)

SHELL = /bin/sh

SCCVL = sccvl
SCCVK = sccvk
CAS = cas
AR = ar
SLD = sld
CFLAGS = -O
PREFIX = /
IDIR = $(PREFIX)/z/net

DEV = bio.o sio.o cio.o mem.o sys.o tty.o tt0.o clist.o partab.o udev1.o udev2.o udev3.o udev4.o udev5.o udev6.o ctdump.o
CONF = conf1.o mch.o event.o
NETO = LIB1 netinet.o netmbuf.o netsock.o
IFILES = $(CONF) $(NETO) LIB2

# the rest is the same object as without the network: made by .. before
CONFD = ../conf
DEVD = ../dev
ICPD = ../icp/icp.d.o ../icp/itty.d.o ../icp/ilp.d.o ../icp/x25.d.o ../icp/bsc.d.o ../icp/sna.d.o ../icp/oly.d.o ../icp/acu.d.o \
	../icp/apt.d.o ../icp/bs3.d.o

all: common LIB2 $(CONF)
	$(MAKE) $(MAKEARGS) zeus.net

common:
	$(MAKE) $(MAKEARGS) -f $(NET)/Makefile all VARIANT=$(VARIANT) VDEF=$(VDEF)

# the line of sysgen
zeus.net: z.o $(CONF) LIB1 LIB2 netinet.o netmbuf.o netsock.o
	$(SLD) -Ns -o zeus.net -e start -X -i -Ms62 -Mt16 + netinet.o + -Mt17 + netmbuf.o netsock.o + \
		-Md18 + netinet.o netmbuf.o netsock.o + -Mb19 + netmbuf.o + \
		event.o conf1.o $(CONFD)/conf2.nicp.o z.o mch.o $(CONFD)/ver.o ../fpe/fpe.o $(DEVD)/mt.o $(DEVD)/lpr.o \
		$(DEVD)/ct.o $(ICPD) $(DEVD)/md.o $(DEVD)/zd.o $(DEVD)/smd.o LIB1 LIB2 netinet.o netmbuf.o netsock.o

LIB2: $(DEV)
	rm -f LIB2
	$(AR) rc LIB2 $(DEV)

tty.o:
	sh $(NET)/kcc.sh $(SCCVK) $(DEVD)/tty.c "$(CFLAGS) $(INC)" $(DEVD)/inline.sed

clist.o:
	$(CAS) -u -o clist.o $(DEVD)/clist.s

bio.o sio.o cio.o mem.o sys.o tt0.o partab.o udev1.o udev2.o udev3.o udev4.o udev5.o udev6.o ctdump.o:
	sh $(NET)/kcc.sh $(SCCVL) $(DEVD)/`basename $@ .o`.c "$(CFLAGS) $(INC)" $(DEVD)/inline.sed

conf1.o:
	sh $(NET)/kcc.sh $(SCCVL) $(CONFD)/`basename $@ .o`.c "$(CFLAGS) $(INC)"

z.o:
	sh $(NET)/kcc.sh $(SCCVL) $(CONFD)/z.c "$(INC)"

# the user structure has 14 clicks and begins at F200 (sys/param.h: USIZE, UBASE)
mch.o:
	sed -e 's/^\(_u	::= <<62>>\)%F400/\1%F200/' -e 's/add	r3,#%000C/add	r3,#%000E/' -e 's/ldb	rh1,#%F3/ldb	rh1,#%F1/' \
		-e 's/add	r7,#%FF0C/add	r7,#%FF0E/' $(CONFD)/mch.s > mchk.s
	$(CAS) -u -o mch.o mchk.s
	rm -f mchk.s

# as event.nicp.o; receiver and transmitter of the SIOs go to slfast.s first, whose ways back are _siorin1 and _sioxin1
event.o:
	sed -e 's/ICPSIO\([A-Z]INT\)/SIO\1/g' -e 's/SIOXINT, SIOEINT, SIORINT/_slxint, SIOEINT, _slrint/' \
		-e 's/^SIORINT:/_siorin1::/' -e 's/^SIOXINT:/_sioxin1::/' \
		-e 's/^\.extern _sioxint/.extern _sioxint, _slrint, _slxint/' $(CONFD)/event.s > eventk.s
	$(CAS) -u -o event.o eventk.s
	rm -f eventk.s

install: all
	sh ../../../mkdirs.sh $(IDIR)
	for f in $(IFILES); do cp $$f $(IDIR)/$$f || exit 1; done

clean:
	rm -f zeus.net LIB2 mchk.s eventk.s
	$(MAKE) -f $(NET)/Makefile clean

.PHONY: all common install clean
