# src: the libraries and the commands of the system VARIANT, each with the compiler and the libc of its time. The tree
# (increment 178): common/ the sources of both systems, VARIANT/ (wega, zeus) what only that system has; a build uses common/
# and exactly one system directory, a path is in common/ or in a system directory, never in both (make check, chksys.sh).
# VDEF goes down to the Makefiles of the commands: -DWEGA for the WEGA build (a source that differs by system says #ifdef WEGA).
#
#   make VARIANT=wega     the system (default wega)
#   make check            the rule of the tree: no path both in common/ and in VARIANT/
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

VARIANT = wega
VDEF = -DWEGA
CC = cc
CAS = cas
PREFIX = /
FLOPPIES = /floppies
OLDROOT = /
OLDPRINTF  = ../../../../lib/stage1lib.a
# the same seen from the passes (cmd/cc/PASS/build/X, one level deeper than the driver cmd/cc/build/X)
OLDPRINTF5 = ../../../../../lib/stage1lib.a
MAKEARGS =

all: check stage1 lib stage2 cmds uts

check:
	sh chksys.sh common $(VARIANT)

common/lib/stage1lib.a:
	cd common/lib/oldlibc/printf ; cp 0_5.c s1p.c ; $(CC) -O -c s1p.c ; rm -f s1p.c
	cd common/lib/oldlibc/doprnt ; cp 0_5.s s1d.s ; $(CAS) -u -o s1d.o s1d.s ; rm -f s1d.s
	cd common/lib/oldlibc/doprnt ; ar x /lib/libc.a ffltioc.o ; mv ffltioc.o s1f.o
	ar cr common/lib/stage1lib.a common/lib/oldlibc/printf/s1p.o common/lib/oldlibc/doprnt/s1d.o common/lib/oldlibc/doprnt/s1f.o

stage1: common/lib/stage1lib.a
	cd common/cmd/cas    ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT)

	cd common/cmd/cc/cparse ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT) LIBC='$(OLDPRINTF5) /lib/libc.a'
	cd common/cmd/cc/codgen ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT) LIBC='$(OLDPRINTF5) /lib/libc.a'
	cd common/cmd/cc/popt   ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT) LIBC='$(OLDPRINTF5) /lib/libc.a'
	cd common/cmd/cc        ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) oldinstall PREFIX=$(OLDROOT) LIBC='$(OLDPRINTF)  /lib/libc.a'

# With two colons and nothing behind them the commands run always (make of WEGA has no .PHONY; a target that is also the name of a
# directory would be taken for done).

# not everything in lib/ is threadsafe
lib::
	cd common/lib ; $(MAKE) MAKEARGS=$(MAKEARGS)

stage2:
	cd common/cmd/cc/cparse ; rm -f build/segvk/scparse ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) vkinstall PREFIX=$(OLDROOT)
	cd common/cmd/sld       ; $(MAKE) oldinstall PREFIX=$(OLDROOT)

cmds::
	cd common/cmd ; $(MAKE) all VDEF=$(VDEF)
	cd $(VARIANT)/cmd ; $(MAKE) all VDEF=$(VDEF)

uts::
	cd $(VARIANT)/uts ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all

install::
	cd common/lib  ; $(MAKE) install PREFIX=$(PREFIX)
	cd common/cmd  ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX) VDEF=$(VDEF)
	cd $(VARIANT)/cmd  ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX) VDEF=$(VDEF)
	cd common/etc  ; $(MAKE) install PREFIX=$(PREFIX) VARIANT=$(VARIANT)
	cd $(VARIANT)/etc  ; $(MAKE) install PREFIX=$(PREFIX)
	cd $(VARIANT)/man  ; $(MAKE) install PREFIX=$(PREFIX)
	cd common/head ; $(MAKE) install PREFIX=$(PREFIX)
	cd $(VARIANT)/head ; $(MAKE) install PREFIX=$(PREFIX)
	cd $(VARIANT)/uts  ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX)
	cd common/etc  ; $(MAKE) dirs PREFIX=$(PREFIX)

floppies:
	sh mkdirs.sh $(PREFIX)$(FLOPPIES)
	cd $(VARIANT)/cmd/BOOT0 ; $(MAKE) floppies FLOPPIES=$(PREFIX)$(FLOPPIES)

clean::
	rm -f common/lib/stage1lib.a
	cd common/lib ; $(MAKE) clean
	cd common/cmd ; $(MAKE) clean
	cd $(VARIANT)/cmd ; $(MAKE) clean
	cd $(VARIANT)/uts ; $(MAKE) clean

.PHONY: all check stage1 lib stage2 cmds uts install floppies clean
