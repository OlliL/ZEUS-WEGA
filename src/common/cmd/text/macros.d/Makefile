# macros.d: the nroff macro packages of ZEUS 3.21. /usr/lib/tmac (tmac.an, tmac.e, ...): copied; tmac.m, tmac.v, tmac.org, tmac.osd and
# tmac.ptx are those of System V too, tmac.an has the name of the system (../../../etc/sys.sh); tmac.e, tmac.s and the tmac.s* files have no
# System III source; tmac.z (Zilog Systems Publications, on top of tmac.e) is only in ZEUS.
# /usr/lib/macros (mmn, mmt, vmca, osdd, ptx, ucmp.n.m, ucmp.t.m): made from NAME.src by macrunch and ntar.c, all of System V, with the calls
# of its macros.mk (-n m mmn, -t m mmt, NAME). cmp.[nt].[dt].m, what nroff and troff -k write for their option -cm, are made by
# ../roff.d: they belong to the nroff and troff of ZEUS 3.21. WEGA does not install them and ucmp.* (../roff.d/Makefile).
#
#   make                       make the packages
#   make install PREFIX=dir    copy the files to dir/usr/lib/tmac (mode 644) and dir/usr/lib/macros

VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccvw
CFLAGS = -O
PREFIX = /
MACROS = mmn mmt vmca
MACROS4 = osdd ptx
UCMP = ucmp.n.m ucmp.t.m
TMAC = tmac.e tmac.m tmac.org tmac.osd tmac.ptx tmac.s tmac.scover tmac.sdisp tmac.skeep tmac.srefs tmac.v tmac.z

all: mmn mmt vmca osdd ptx

ntar: ntar.c
	$(CC) $(CFLAGS) $(INC) -o ntar ntar.c

mmn: mmn.src macrunch ntar
	RUN="$(RUN)" sh ./macrunch -n m mmn
mmt: mmt.src macrunch ntar
	RUN="$(RUN)" sh ./macrunch -t m mmt
vmca: vmca.src macrunch ntar
	RUN="$(RUN)" sh ./macrunch vmca
osdd: osdd.src macrunch ntar
	RUN="$(RUN)" sh ./macrunch osdd
ptx: ptx.src macrunch ntar
	RUN="$(RUN)" sh ./macrunch ptx

install: all
	sh ../../../../mkdirs.sh $(PREFIX)/usr/lib/tmac $(PREFIX)/usr/lib/macros
	for f in $(TMAC) ; do cp $$f $(PREFIX)/usr/lib/tmac/$$f ; chmod 644 $(PREFIX)/usr/lib/tmac/$$f ; done
	sh ../../../etc/sys.sh $(VARIANT) < tmac.an > $(PREFIX)/usr/lib/tmac/tmac.an ; chmod 644 $(PREFIX)/usr/lib/tmac/tmac.an
	for f in $(MACROS) ; do cp $$f $(PREFIX)/usr/lib/macros/$$f ; chmod 664 $(PREFIX)/usr/lib/macros/$$f ; done
	for f in $(MACROS4) ; do cp $$f $(PREFIX)/usr/lib/macros/$$f ; chmod 644 $(PREFIX)/usr/lib/macros/$$f ; done
	if [ $(VARIANT) != wega ]; then for f in $(UCMP) ; do cp $$f $(PREFIX)/usr/lib/macros/$$f ; chmod 644 $(PREFIX)/usr/lib/macros/$$f ; done ; fi

clean:
	rm -f $(MACROS) $(MACROS4) $(UCMP) ntar ntar.o NOCOMPACT*

.PHONY: all install clean
