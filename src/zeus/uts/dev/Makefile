# zeus/uts/dev: the device drivers of ZEUS 3.21, library LIB2 (usr/sys/dev/LIB2) and the drivers sysgen links beside it (NAME.o
# the driver, NAME.d.o its dummy); increment 250. Start: src/wega/uts/dev.
#
#   make                       build LIB2 (the member headers of the original: arhdr.s, ../../../common/uts/mkar.sh) and the drivers
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects and LIB2
#
# sccvl as sys; tty by sccvk (the compiler of WEGA's tty: OLD_D29, the switch of TCXONC). inline.sed as in ../../../common/uts/sys.
# udev?.c and lpr.c are shipped sources and unchanged: they name the headers "../h/..." (here <sys/...>), and the shipped
# objects of udev?.c carry a later SCCS date than the sources.

VARIANT = zeus
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head

SHELL = /bin/sh

SCCVL = sccvl
SCCVK = sccvk
CAS = casvx
CFLAGS = -O
PREFIX = /
IDIR = $(PREFIX)/usr/sys/dev

# the members of LIB2, in its order
OBJ = bio.o sio.o cio.o mem.o sys.o tty.o tt0.o clist.o partab.o udev1.o udev2.o udev3.o udev4.o udev5.o udev6.o ctdump.o
# beside it
DRV = ct.o ct.d.o lpr.o lpr.d.o md.o md.d.o mt.o mt.d.o smd.o smd.d.o zd.o zd.d.o
SRCS = lpr.c udev1.c udev2.c udev3.c udev4.c udev5.c udev6.c

HSED = s:"\.\./h/\([a-z.]*\)":<sys/\1>:

all: LIB2 $(DRV)

LIB2: $(OBJ) arhdr.s ../../../common/uts/mkar.sh
	$(CAS) -u -o arhdr.o arhdr.s
	sh ../../../common/uts/mkar.sh LIB2 arhdr.o $(OBJ)

.c.o:
	$(SCCVL) $(CFLAGS) -S $(INC) $<
	sed -f inline.sed $*.s > $*.i.s
	mv $*.i.s $*.s
	$(SCCVL) -c $*.s
	rm -f $*.s

tty.o: tty.c
	$(SCCVK) $(CFLAGS) -S $(INC) tty.c
	sed -f inline.sed tty.s > tty.i.s
	mv tty.i.s tty.s
	$(SCCVK) -c tty.s
	rm -f tty.s

clist.o: clist.s
	$(CAS) -u -o clist.o clist.s

lpr.o: lpr.c
	sed '$(HSED)' lpr.c > lpr.t.c
	$(SCCVL) $(CFLAGS) -S $(INC) lpr.t.c
	sed -f inline.sed lpr.t.s > lpr.s
	$(SCCVL) -c lpr.s
	rm -f lpr.t.c lpr.t.s lpr.s

udev1.o: udev1.c
	sed -e '$(HSED)' -e '1s,05/27/84 [0-9:]*,06/14/84 19:27:00,' udev1.c > udev1.t.c
	$(SCCVL) $(CFLAGS) -S $(INC) udev1.t.c
	sed -f inline.sed udev1.t.s > udev1.s
	$(SCCVL) -c udev1.s
	rm -f udev1.t.c udev1.t.s udev1.s

udev2.o: udev2.c
	sed -e '$(HSED)' -e '1s,05/27/84 [0-9:]*,06/14/84 19:28:07,' udev2.c > udev2.t.c
	$(SCCVL) $(CFLAGS) -S $(INC) udev2.t.c
	sed -f inline.sed udev2.t.s > udev2.s
	$(SCCVL) -c udev2.s
	rm -f udev2.t.c udev2.t.s udev2.s

udev3.o: udev3.c
	sed -e '$(HSED)' -e '1s,05/27/84 [0-9:]*,06/14/84 19:29:13,' udev3.c > udev3.t.c
	$(SCCVL) $(CFLAGS) -S $(INC) udev3.t.c
	sed -f inline.sed udev3.t.s > udev3.s
	$(SCCVL) -c udev3.s
	rm -f udev3.t.c udev3.t.s udev3.s

udev4.o: udev4.c
	sed -e '$(HSED)' -e '1s,05/27/84 [0-9:]*,06/14/84 19:30:27,' udev4.c > udev4.t.c
	$(SCCVL) $(CFLAGS) -S $(INC) udev4.t.c
	sed -f inline.sed udev4.t.s > udev4.s
	$(SCCVL) -c udev4.s
	rm -f udev4.t.c udev4.t.s udev4.s

udev5.o: udev5.c
	sed -e '$(HSED)' -e '1s,05/27/84 [0-9:]*,06/14/84 19:31:33,' udev5.c > udev5.t.c
	$(SCCVL) $(CFLAGS) -S $(INC) udev5.t.c
	sed -f inline.sed udev5.t.s > udev5.s
	$(SCCVL) -c udev5.s
	rm -f udev5.t.c udev5.t.s udev5.s

udev6.o: udev6.c
	sed -e '$(HSED)' -e '1s,05/27/84 [0-9:]*,06/14/84 19:32:42,' udev6.c > udev6.t.c
	$(SCCVL) $(CFLAGS) -S $(INC) udev6.t.c
	sed -f inline.sed udev6.t.s > udev6.s
	$(SCCVL) -c udev6.s
	rm -f udev6.t.c udev6.t.s udev6.s

install: all
	sh ../../../mkdirs.sh $(IDIR)
	cp LIB2 $(IDIR)/LIB2
	for f in $(DRV) $(SRCS); do cp $$f $(IDIR)/$$f || exit 1; done

clean:
	rm -f $(OBJ) $(DRV) arhdr.o LIB2 \
		lpr.t.c lpr.t.s udev1.t.c udev1.t.s udev2.t.c udev2.t.s udev3.t.c udev3.t.s udev4.t.c udev4.t.s udev5.t.c \
		udev5.t.s udev6.t.c udev6.t.s

.PHONY: all install clean
