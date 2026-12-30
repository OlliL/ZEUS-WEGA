# wega/uts/inet: the kernel of WEGA with the network (increment 400): what sysgen links when the network is wanted (usr/sys/inet),
# and wega.net. The common part: ../../../common/uts/net/Makefile, which also tells about the segments.
# Like a kernel of sysgen (and the one of the start disk), it has the siok.c and event.s of dev and conf (changed for slfast.s).
#
#   make                       build the objects and wega.net
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects and wega.net

VARIANT = wega
VDEF = -DWEGA
SRCTOP = ../../..
NET = $(SRCTOP)/common/uts/net
HEAD = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
INC = -DINET $(HEAD)

SHELL = /bin/sh

AS = as
CAS = cas
SCC = scc
AR = ar
SLD = sld
CFLAGS = -O
PREFIX = /
IDIR = $(PREFIX)/z/net

# compiled again: they know the terminal, the user structure or a process
DEVZ = mem.o sys.o tty.o tt0.o partab.o
DEVW = bio.o siok.o cpu2.o dump.o fd.o lp.o md.o ud.o hwprobe.o
# the clock modules, sources in ../dev/clock
DEVC = gettime.o u130.o rtc72421.o
# assembler: the objects of ../dev
DEVO = koppel.o ../dev/disk.o ../dev/rd.o ../dev/mt.o ../dev/udev1.o ../dev/udev2.o ../dev/udev3.o ../dev/udev4.o \
	../dev/udev5.o ../dev/udev6.o ../dev/clist.o
CONF = conf.o mch.o u.o event.o
NETO = LIB1 netinet.o netmbuf.o netsock.o
IFILES = $(CONF) $(NETO) LIB2 make.net

all: common LIB2 $(CONF)
	$(MAKE) $(MAKEARGS) wega.net

common:
	$(MAKE) $(MAKEARGS) -f $(NET)/Makefile all VARIANT=$(VARIANT) VDEF=$(VDEF)

# the line of make.net
wega.net: wpar.o $(CONF) LIB1 LIB2 netinet.o netmbuf.o netsock.o
	$(SLD) -o wega.net -e start -X -i -Ms62 -Mt16 + netinet.o + -Mt17 + netmbuf.o netsock.o + \
		-Md18 + netinet.o netmbuf.o netsock.o + -Mb19 + netmbuf.o + \
		wpar.o event.o mch.o u.o ../conf/ver.o ../conf/fpe.o conf.o LIB1 LIB2 netinet.o netmbuf.o netsock.o

LIB2: $(DEVZ) $(DEVW) $(DEVC) koppel.o
	rm -f LIB2
	$(AR) rc LIB2 $(DEVZ) $(DEVW) $(DEVC) $(DEVO)

$(DEVZ):
	sh $(NET)/kcc.sh $(SCC) ../dev/`basename $@ .o`.c "$(CFLAGS) $(INC)"

$(DEVW):
	sh $(NET)/kcc.sh $(SCC) ../dev/`basename $@ .o`.c "$(CFLAGS) $(INC)"

$(DEVC):
	sh $(NET)/kcc.sh $(SCC) ../dev/clock/`basename $@ .o`.c "$(CFLAGS) $(INC) -I../dev/clock"

conf.o:
	sh $(NET)/kcc.sh $(SCC) ../conf/conf.c "$(CFLAGS) $(INC)"

wpar.o:
	sed 's:"\.\./h/:"../../h/:' ../conf/wpar.c > wparn.c
	mkdir tmp.wpar
	mv wparn.c tmp.wpar/wpar.c
	c=$(SCC) ; cd tmp.wpar ; $$c $(CFLAGS) -c -DINET -I../$(SRCTOP)/$(VARIANT)/head -I../$(SRCTOP)/common/head wpar.c
	mv tmp.wpar/wpar.o wpar.o
	rm -rf tmp.wpar

# the user structure has 14 clicks and begins at F200 (sys/param.h: USIZE, UBASE)
mch.o:
	sed -e 's/add	r3, #%000c/add	r3, #%000e/' -e 's/ldb	rh1, #%f3/ldb	rh1, #%f1/' -e 's/add	r7, #-%00F4/add	r7, #-%00F2/' \
		../conf/mch.s > mchk.s
	$(AS) -u -o mch.o mchk.s
	rm -f mchk.s

u.o:
	sed 's/%F400/%F200/' ../conf/u.s > uk.s
	$(CAS) -u -o u.o uk.s
	rm -f uk.s

# receiver and transmitter of the SIOs go to slfast.s first, whose ways back are _siorin1 and _sioxin1
event.o:
	sed -e 's/SIOXINT SIOEINT SIORINT/_slxint SIOEINT _slrint/' -e 's/^event procedure/global _siorin1 _sioxin1 label event procedure/' \
		-e 's/^SIORINT:/_siorin1: SIORINT:/' -e 's/^SIOXINT:/_sioxin1: SIOXINT:/' ../conf/event.s > eventk.s
	$(AS) -u -o event.o eventk.s
	rm -f eventk.s

# the same for the lines of the 8 bit board
koppel.o:
	sed 's/\[_rint, _xint,/[_slrin8, _slxin8,/' ../dev/koppel.s > koppelk.s
	$(AS) -u -o koppel.o koppelk.s
	rm -f koppelk.s

install: all
	sh ../../../mkdirs.sh $(IDIR)
	for f in $(IFILES); do cp $$f $(IDIR)/$$f || exit 1; done

clean:
	rm -f wega.net LIB2 mchk.s uk.s wparn.c eventk.s koppelk.s
	$(MAKE) -f $(NET)/Makefile clean

.PHONY: all common install clean
