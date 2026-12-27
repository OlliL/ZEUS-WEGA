# old: the old tool chain of WEGA 3.1 (increment 178): the compilers of their time (cc/ with all OLD_ switches: the drivers
# ccvN, sccvN and their passes), the old cas (cas/, -DOLD_CAS) and the old sld (sld/, sldo), the libraries of the old programs
# (lib/: libc-vN.a, slibc-vN.a, libtermlib-v1.a, libcurses-v1.a, libscreen-v1.a, libPW-v1.a, libPW-v2.a, libPW-v3.a, libu8000-v1.a; lib/libc: the libc of WEGA 3.1,
# libc-v21.a and slibc-v14.a, the base of the others) and the headers of their time (head/oldv7, oldcptr, oldnfile40, wega31: the stdio.h
# of WEGA 3.1, _NFILE 20, where the bytes need it; the other headers come from ../src, increment 210). It goes after v3.21. Called by ../src/Makefile:
#
#   make stage1           the old compilers (but for the scparse of sccvk) including their cas, and a first vw, with the tools of the system and its
#                         /lib/libc.a; installed below OLDROOT. printf, fprintf, sprintf and _doprnt come from the old libc
#                         (lib/stage1lib.a, OLDPRINTF; ../src/Makefile says why)
#   make lib              lib/*.a, with the old compilers (after the libraries of ../src/common/lib)
#   make libc, make vw, make librest   the parts of lib as ../src/Makefile runs them: the libc of WEGA 3.1 and the old libc
#                         versions; vw (the cpp, passes, cas, ld, sld, libc of WEGA 3.1, increment 205) below OLDROOT; the other
#                         old libraries (after ../src/common/lib)
#   make vx               the cpp, passes, cas, ld, sld and libc of ZEUS 3.21 without its update (increment 282) below OLDROOT, after make vw
#   make stage2           what of the old compilers needs the libraries: the scparse of sccvk and sldo; installed below OLDROOT
#   make clean
SHELL = /bin/sh

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = cc
CAS = cas
OLDROOT = /
OLDPRINTF  = ../../../lib/stage1lib.a
# the same seen from the passes (cc/PASS/build/X, one level deeper than the driver cc/build/X)
OLDPRINTF5 = ../../../../lib/stage1lib.a
MAKEARGS =

all: stage1 lib stage2

lib/stage1lib.a:
	cd lib/oldlibc/printf ; cp 0_5.c s1p.c ; $(CC) -O -c -I../../../$(SRCTOP)/wega/head -I../../../$(SRCTOP)/common/head s1p.c ; rm -f s1p.c
	cd lib/oldlibc/doprnt ; cp 0_5.s s1d.s ; $(CAS) -u -o s1d.o s1d.s ; rm -f s1d.s
	cd lib/oldlibc/doprnt ; ar x /lib/libc.a ffltioc.o ; mv ffltioc.o s1f.o
	ar cr lib/stage1lib.a lib/oldlibc/printf/s1p.o lib/oldlibc/doprnt/s1d.o lib/oldlibc/doprnt/s1f.o

stage1: lib/stage1lib.a
	cd cas       ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT)
	cd cc/cpp    ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT) LIBC='$(OLDPRINTF)  /lib/libc.a'
	cd cc/cparse ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT) LIBC='$(OLDPRINTF5) /lib/libc.a'
	cd cc/codgen ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT) LIBC='$(OLDPRINTF5) /lib/libc.a'
	cd cc/popt   ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT) LIBC='$(OLDPRINTF5) /lib/libc.a'
	cd cc        ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT) LIBC='$(OLDPRINTF)  /lib/libc.a'

# the names in OLDROOT/bin under which ../src/common calls cas, ld, sld of vw
vwnames:
	cp $(OLDROOT)/lib/vw/cas $(OLDROOT)/bin/casvw
	cp $(OLDROOT)/lib/vw/ld $(OLDROOT)/bin/ldvw
	cp $(OLDROOT)/lib/vw/sld $(OLDROOT)/bin/sldvw

# with two colons and nothing behind them the commands run always (lib is also the name of a directory)
lib::
	$(MAKE) libc
	$(MAKE) librest

# libc: the libc of WEGA 3.1 (lib/libc: libc-v21.a, slibc-v14.a) and the old libc versions made of it (oldlibc, oldslibc); they
# need nothing of ../src (make vw can follow at once)
libc::
	cd lib/libc ; $(MAKE)
	cp lib/libc/build/nonseg/libc.a lib/libc-v21.a
	cp lib/libc/build/seg/slibc.a lib/slibc-v14.a
	cd lib/oldlibc ; $(MAKE)
	cd lib/oldslibc ; $(MAKE)

# librest: the other old libraries; oldlibPW and oldscreen take members and sources of ../src/common/lib (after it)
librest::
	cd lib/oldtermlib ; $(MAKE)
	cd lib/oldcurses ; $(MAKE)
	cd lib/oldscreen ; $(MAKE)
	cd lib/oldlibPW ; $(MAKE)
	cd lib/oldlibu8000 ; $(MAKE)
	cd lib/oldcomobj ; $(MAKE)
	$(MAKE) libc84

# libc84: libc-v22.a, libc-v27.a, the libc of the system with the gets of 05/84 (behind ../src/common/lib, again when the system changes)
libc84::
	cd lib/oldlibc84 ; $(MAKE)

stage2:
	cd cc/cparse ; rm -f build/segvk/scparse ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vkinstall PREFIX=$(OLDROOT)
	cd sld       ; $(MAKE) oldinstall PREFIX=$(OLDROOT)
	cd cc/gopt   ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vwinstall PREFIX=$(OLDROOT)

# vw: the tool chain of WEGA 3.1 as an old version (increment 205): its cpp, passes, cas, ld, sld in OLDROOT/lib/vw, cas, ld, sld
# also as OLDROOT/bin/casvw, ldvw, sldvw, its libc as lib/vw/libc.a, slibc.a (the drivers ccvw, sccvw are made by stage1); built by
# old compilers and the old libc, so after make libc; before ../src/common/lib, which builds with casvw (../src/Makefile, lib)
vw:
	cd cc/cpp    ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vwinstall PREFIX=$(OLDROOT)
	cd cc/cparse ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vwinstall PREFIX=$(OLDROOT)
	cd cc/codgen ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vwinstall PREFIX=$(OLDROOT)
	cd cc/popt   ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vwinstall PREFIX=$(OLDROOT)
	cd cas       ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vwinstall PREFIX=$(OLDROOT)
	cd ld        ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vwinstall PREFIX=$(OLDROOT)
	cd sld       ; $(MAKE) vwinstall PREFIX=$(OLDROOT)
	cp lib/libc-v21.a $(OLDROOT)/lib/vw/libc.a
	cp lib/slibc-v14.a $(OLDROOT)/lib/vw/slibc.a
	$(MAKE) vwnames OLDROOT=$(OLDROOT)

# vx: the tool chain of ZEUS 3.21 without its update as an old version (increment 282; the switch OLD_VX): its libc as lib/libc-v26.a, slibc-v16.a,
# its cpp, passes, cas, ld, sld and libc in OLDROOT/lib/vx, cas, ld, sld also as OLDROOT/bin/casvx, ldvx, sldvx (the drivers ccvx, sccvx are made
# by stage1; gopt: that of vw); built by vw, vz, vl, vm and the old libc, so after make vw; needs nothing of ../src/common/lib
vx:
	cd lib/oldlibcvx ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS)
	cd cc/cpp    ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vxinstall PREFIX=$(OLDROOT)
	cd cc/cparse ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vxinstall PREFIX=$(OLDROOT)
	cd cc/codgen ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vxinstall PREFIX=$(OLDROOT)
	cd cc/popt   ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vxinstall PREFIX=$(OLDROOT)
	cd cas       ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vxinstall PREFIX=$(OLDROOT)
	cd ld        ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vxinstall PREFIX=$(OLDROOT)
	cd sld       ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vxinstall PREFIX=$(OLDROOT)
	cp lib/libc-v26.a $(OLDROOT)/lib/vx/libc.a
	cp lib/slibc-v16.a $(OLDROOT)/lib/vx/slibc.a
	cp $(OLDROOT)/lib/vx/cas $(OLDROOT)/bin/casvx
	cp $(OLDROOT)/lib/vx/ld $(OLDROOT)/bin/ldvx
	cp $(OLDROOT)/lib/vx/sld $(OLDROOT)/bin/sldvx

clean::
	rm -f lib/stage1lib.a
	cd lib/oldlibcvx ; $(MAKE) clean
	cd lib/libc ; $(MAKE) clean
	cd ld ; $(MAKE) clean
	cd lib/oldlibPW ; $(MAKE) clean
	cd lib/oldlibu8000 ; $(MAKE) clean
	cd lib/oldcomobj ; $(MAKE) clean
	cd lib/oldlibc84 ; $(MAKE) clean
	cd lib/oldlibc ; $(MAKE) clean
	cd lib/oldtermlib ; $(MAKE) clean
	cd lib/oldcurses ; $(MAKE) clean
	cd lib/oldscreen ; $(MAKE) clean
	cd lib/oldslibc ; $(MAKE) clean

.PHONY: all stage1 lib libc librest stage2 vw vwnames vx clean
