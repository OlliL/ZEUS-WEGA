# old: the old tool chain of WEGA 3.1 (increment 178): the compilers of their time (cc/ with all OLD_ switches: the drivers
# ccvN, sccvN and their passes), the old cas (cas/, -DOLD_CAS) and the old sld (sld/, sldo), the libraries of the old programs
# (lib/: libc-vN.a, slibc-vN.a, libtermlib-v1.a, libcurses-v1.a, libscreen-v1.a, libPW-v1.a) and the headers of their time
# (head/oldv7, oldcptr, oldnfile40). It goes after v3.21. Called by ../src/Makefile:
#
#   make stage1           the old compilers (but for the scparse of sccvk) including their cas, with the shipped tools and the shipped
#                         /lib/libc.a; installed below OLDROOT. printf, fprintf, sprintf and _doprnt come from the old libc
#                         (lib/stage1lib.a, OLDPRINTF; ../src/Makefile says why)
#   make lib              lib/*.a, with the old compilers (after the libraries of ../src/common/lib)
#   make stage2           what of the old compilers needs the libraries: the scparse of sccvk and sldo; installed below OLDROOT
#   make clean

CC = cc
CAS = cas
OLDROOT = /
OLDPRINTF  = ../../../lib/stage1lib.a
# the same seen from the passes (cc/PASS/build/X, one level deeper than the driver cc/build/X)
OLDPRINTF5 = ../../../../lib/stage1lib.a
MAKEARGS =

all: stage1 lib stage2

lib/stage1lib.a:
	cd lib/oldlibc/printf ; cp 0_5.c s1p.c ; $(CC) -O -c s1p.c ; rm -f s1p.c
	cd lib/oldlibc/doprnt ; cp 0_5.s s1d.s ; $(CAS) -u -o s1d.o s1d.s ; rm -f s1d.s
	cd lib/oldlibc/doprnt ; ar x /lib/libc.a ffltioc.o ; mv ffltioc.o s1f.o
	ar cr lib/stage1lib.a lib/oldlibc/printf/s1p.o lib/oldlibc/doprnt/s1d.o lib/oldlibc/doprnt/s1f.o

stage1: lib/stage1lib.a
	cd cas       ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT)
	cd cc/cparse ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT) LIBC='$(OLDPRINTF5) /lib/libc.a'
	cd cc/codgen ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT) LIBC='$(OLDPRINTF5) /lib/libc.a'
	cd cc/popt   ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT) LIBC='$(OLDPRINTF5) /lib/libc.a'
	cd cc        ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT) LIBC='$(OLDPRINTF)  /lib/libc.a'

# with two colons and nothing behind them the commands run always (lib is also the name of a directory)
lib::
	cd lib/oldlibc ; $(MAKE)
	cd lib/oldtermlib ; $(MAKE)
	cd lib/oldcurses ; $(MAKE)
	cd lib/oldscreen ; $(MAKE)
	cd lib/oldlibPW ; $(MAKE)
	cd lib/oldslibc ; $(MAKE)

stage2:
	cd cc/cparse ; rm -f build/segvk/scparse ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vkinstall PREFIX=$(OLDROOT)
	cd sld       ; $(MAKE) oldinstall PREFIX=$(OLDROOT)

clean::
	rm -f lib/stage1lib.a
	cd lib/oldlibPW ; $(MAKE) clean
	cd lib/oldlibc ; $(MAKE) clean
	cd lib/oldtermlib ; $(MAKE) clean
	cd lib/oldcurses ; $(MAKE) clean
	cd lib/oldscreen ; $(MAKE) clean
	cd lib/oldslibc ; $(MAKE) clean

.PHONY: all stage1 lib stage2 clean
