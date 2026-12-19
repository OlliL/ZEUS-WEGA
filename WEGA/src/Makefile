# WEGA src: the libraries and the commands, each with the compiler and the libc of its time.
#
#   make                  everything, in this order:
#   make stage1           the old compilers (but for the scparse of sccvk) including their cas, with the shipped tools and the shipped /lib/libc.a; installed below OLDROOT.
#                         printf, fprintf, sprintf and _doprnt come from the old libc (OLDPRINTF): popt uses the value of sprintf, the
#                         buffer (the shipped one returns a count); the shipped _doprnt reads base and val of the last conversion
#                         for a %s (uninitialised: "r2" came out as "-2" behind the old printf, libl reject.c). With the old
#                         _doprnt the dummy _fegcvt of ffltioc.o (from /lib/libc.a) is linked in front of libc.a, otherwise the
#                         first _fegcvt of libc.a, the real fltioc.o with the floating point output, comes in (text overflow of
#                         the vc scodgen); the shipped _doprnt.o stands behind fltioc.o in libc.a and gets them from ffltioc.o.
#   make lib              lib/libc/libc.a and lib/libc-vN.a, with the shipped tools and the old compilers
#   make stage2           what of the old compilers needs the libraries of make lib: the scparse of sccvk (its malloc counts, cmd/cc/cparse/Makefile)
#                         and sldo; installed below OLDROOT. The others are those of stage1: built with the libc of their time they give the same code
#   make cmds             cmd/
#   make uts              the kernel (uts/)
#   make install          the shipped programs and libc.a of cmd/ and lib/, stripped as the originals, and the kernel (uts/), below PREFIX
#   make floppies         what the installation floppies need besides the install tree (boot0.fd), below FLOPPIES (host/floppies)
#   make clean
#
# OLDROOT: where the old compilers go (bin/ccvN, lib/vN/, lib/old/cas); with OLDROOT=dir dir/bin must be in PATH, the drivers find
# their passes relative to their own directory. PREFIX: the root of make install.

CC = cc
CAS = cas
PREFIX = /
FLOPPIES = /floppies
OLDROOT = /
OLDPRINTF  = ../../../../lib/stage1lib.a
# the same seen from the passes (cmd/cc/PASS/build/X, one level deeper than the driver cmd/cc/build/X)
OLDPRINTF5 = ../../../../../lib/stage1lib.a
MAKEARGS =

all: stage1 lib stage2 cmds uts

lib/stage1lib.a:
	cd lib/oldlibc/printf ; cp 0_5.c s1p.c ; $(CC) -O -c s1p.c ; rm -f s1p.c
	cd lib/oldlibc/doprnt ; cp 0_5.s s1d.s ; $(CAS) -u -o s1d.o s1d.s ; rm -f s1d.s
	cd lib/oldlibc/doprnt ; ar x /lib/libc.a ffltioc.o ; mv ffltioc.o s1f.o
	ar cr lib/stage1lib.a lib/oldlibc/printf/s1p.o lib/oldlibc/doprnt/s1d.o lib/oldlibc/doprnt/s1f.o

stage1: lib/stage1lib.a
	cd cmd/cas    ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT)

	cd cmd/cc/cparse ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT) LIBC='$(OLDPRINTF5) /lib/libc.a'
	cd cmd/cc/codgen ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT) LIBC='$(OLDPRINTF5) /lib/libc.a'
	cd cmd/cc/popt   ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT) LIBC='$(OLDPRINTF5) /lib/libc.a'
	cd cmd/cc        ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT) LIBC='$(OLDPRINTF)  /lib/libc.a'

# lib and uts are directories here: make of WEGA takes such a target for done (it has no .PHONY; behind FORCE it is done only when the
# clock stands after the time of the directory). With two colons and nothing behind them the commands run always.

# not everything in lib/ is threadsafe
lib::
	cd lib ; $(MAKE) MAKEARGS=$(MAKEARGS)

stage2:
	cd cmd/cc/cparse ; rm -f build/segvk/scparse ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vkinstall PREFIX=$(OLDROOT)
	cd cmd/sld       ; $(MAKE) oldinstall PREFIX=$(OLDROOT)

cmds:
	cd cmd ; $(MAKE) all

uts::
	cd uts ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all

install:
	cd lib  ; $(MAKE) install PREFIX=$(PREFIX)
	cd cmd  ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX)
	cd etc  ; $(MAKE) install PREFIX=$(PREFIX)
	cd man  ; $(MAKE) install PREFIX=$(PREFIX)
	cd head ; $(MAKE) install PREFIX=$(PREFIX)
	cd uts  ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX)
	cd etc  ; $(MAKE) dirs PREFIX=$(PREFIX)

floppies:
	sh mkdirs.sh $(PREFIX)$(FLOPPIES)
	cd cmd/BOOT0 ; $(MAKE) floppies FLOPPIES=$(PREFIX)$(FLOPPIES)

clean:
	rm -f lib/stage1lib.a
	cd lib ; $(MAKE) clean
	cd cmd ; $(MAKE) clean
	cd uts ; $(MAKE) clean

.PHONY: all stage1 lib stage2 cmds uts install floppies clean
