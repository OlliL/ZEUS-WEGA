# src: the libraries and the commands of the system VARIANT, each with the compiler and the libc of its time. The tree
# (increment 178): common/ the sources of both systems, VARIANT/ (wega, zeus) what only that system has; a build uses common/
# and exactly one system directory, a path is in common/ or in a system directory, never in both (make check, chksys.sh).
# VDEF goes down to the Makefiles of the commands: -DWEGA for the WEGA build (a source that differs by system says #ifdef WEGA).
#
#   make VARIANT=wega     the system (default wega)
#   make check            the rule of the tree: no path both in common/ and in VARIANT/
#
#   make                  everything, in this order:
#   make stage1           the old compilers (but for the scparse of sccvk) including their cas, with the tools and the /lib/libc.a of the system; installed below OLDROOT; also a first vw.
#                         printf, fprintf, sprintf and _doprnt come from the old libc (OLDPRINTF): popt uses the value of sprintf, the
#                         buffer (the shipped one returns a count); the shipped _doprnt reads base and val of the last conversion
#                         for a %s (uninitialised: "r2" came out as "-2" behind the old printf, libl reject.c). With the old
#                         _doprnt the dummy _fegcvt of ffltioc.o (from /lib/libc.a) is linked in front of libc.a, otherwise the
#                         first _fegcvt of libc.a, the real fltioc.o with the floating point output, comes in (text overflow of
#                         the vc scodgen); the shipped _doprnt.o stands behind fltioc.o in libc.a and gets them from ffltioc.o.
#   make lib              the libc of WEGA 3.1 and the old libc versions (old: make libc), the tool chain of WEGA 3.1 as the old
#                         version vw below OLDROOT (old: make vw; common/ builds with ccvw, sccvw, casvw, ldvw, sldvw, increment 205),
#                         common/lib, the other old libraries (old: make librest)
#   make stage2           what of the old compilers needs the libraries of make lib: the scparse of sccvk (its malloc counts, cmd/cc/cparse/Makefile)
#                         and sldo; installed below OLDROOT. The others are those of stage1: built with the libc of their time they give the same code
#   make cmds             cmd/
#   make uts              the kernel (uts/)
#   make install          the shipped programs and libc.a of cmd/ and lib/, stripped as the originals, and the kernel (uts/), below PREFIX
#   make shipinstall      the whole system by the shipped tools below PREFIX
#   make packman          packs the manual pages below PREFIX (after make install)
#   make floppies         what the installation floppies and the start disk need besides the install tree (boot0.*, the kernel of the start disk, the text variants), below FLOPPIES (host/floppies)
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
MAKEARGS =

all: check stage1 lib stage2 cmds uts

check:
	sh chksys.sh common $(VARIANT)

stage1:
	cd ../old ; $(MAKE) MAKEARGS=$(MAKEARGS) CC=$(CC) CAS=$(CAS) OLDROOT=$(OLDROOT) stage1

# With two colons and nothing behind them the commands run always (make of WEGA has no .PHONY; a target that is also the name of a
# directory would be taken for done).

# not everything in lib/ is threadsafe
lib::
	cd ../old ; $(MAKE) MAKEARGS=$(MAKEARGS) libc
	cd ../old ; $(MAKE) MAKEARGS=$(MAKEARGS) OLDROOT=$(OLDROOT) vw
	cd common/lib ; $(MAKE) MAKEARGS=$(MAKEARGS) VDEF=$(VDEF) VARIANT=$(VARIANT)
	cd ../old ; $(MAKE) MAKEARGS=$(MAKEARGS) librest

stage2:
	cd ../old ; $(MAKE) MAKEARGS=$(MAKEARGS) OLDROOT=$(OLDROOT) stage2

cmds::
	cd common/cmd ; $(MAKE) all VDEF=$(VDEF) VARIANT=$(VARIANT)
	cd $(VARIANT)/cmd ; $(MAKE) all VDEF=$(VDEF) VARIANT=$(VARIANT)

uts::
	cd $(VARIANT)/uts ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all

install::
	cd common/lib  ; $(MAKE) install PREFIX=$(PREFIX) VDEF=$(VDEF) VARIANT=$(VARIANT)
	cd ../old ; $(MAKE) MAKEARGS=$(MAKEARGS) libc84
	cd common/cmd  ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX) VDEF=$(VDEF) VARIANT=$(VARIANT)
	cd $(VARIANT)/cmd  ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX) VDEF=$(VDEF) VARIANT=$(VARIANT)
	cd common/etc  ; $(MAKE) install PREFIX=$(PREFIX) VARIANT=$(VARIANT)
	cd $(VARIANT)/etc  ; $(MAKE) install PREFIX=$(PREFIX)
	cd $(VARIANT)/man  ; $(MAKE) install PREFIX=$(PREFIX)
	cd common/head ; $(MAKE) install PREFIX=$(PREFIX)
	cd $(VARIANT)/head ; $(MAKE) install PREFIX=$(PREFIX)
	cd $(VARIANT)/uts  ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX)
	cd common/etc  ; $(MAKE) dirs PREFIX=$(PREFIX) VARIANT=$(VARIANT)

# the manual pages packed (pack), as 4.0 is delivered: about a third of /usr/man; after make install
packman::
	sh packman.sh $(PREFIX)/usr/man

# The whole tree of the system by the shipped tools (cc, scc, cas, ld of the system, -DSHIPPED): what the corpora test
# (increment 235). The new libraries must be those of /lib and /usr/lib while the commands
# are built (under the emulator: Z8K_OVERLAY, a layer with them); a source tree serves one system only.
shipinstall::
	cd common/lib ; $(MAKE) shipinstall PREFIX=$(PREFIX) VDEF=$(VDEF) MAKEARGS=$(MAKEARGS)
	cd common/cmd ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) shipped VDEF=$(VDEF)
	cd common/cmd ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) shipinstall PREFIX=$(PREFIX) VDEF=$(VDEF)
	cd $(VARIANT)/cmd ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) shipinstall PREFIX=$(PREFIX) VDEF=$(VDEF)
	cd $(VARIANT)/uts  ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all
	cd common/etc  ; $(MAKE) install PREFIX=$(PREFIX) VARIANT=$(VARIANT)
	cd $(VARIANT)/etc  ; $(MAKE) install PREFIX=$(PREFIX)
	cd $(VARIANT)/man  ; $(MAKE) install PREFIX=$(PREFIX)
	cd common/head ; $(MAKE) install PREFIX=$(PREFIX)
	cd $(VARIANT)/head ; $(MAKE) install PREFIX=$(PREFIX)
	cd $(VARIANT)/uts  ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX)
	cd common/etc  ; $(MAKE) dirs PREFIX=$(PREFIX) VARIANT=$(VARIANT)

floppies:
	sh mkdirs.sh $(PREFIX)$(FLOPPIES)
	cd $(VARIANT)/cmd/BOOT0 ; $(MAKE) floppies FLOPPIES=$(PREFIX)$(FLOPPIES)
	cd $(VARIANT)/uts/conf ; $(MAKE) floppies FLOPPIES=$(PREFIX)$(FLOPPIES)
	cd $(VARIANT)/etc ; $(MAKE) floppies FLOPPIES=$(PREFIX)$(FLOPPIES)

clean::
	cd ../old ; $(MAKE) clean
	cd common/lib ; $(MAKE) clean
	cd common/cmd ; $(MAKE) clean
	cd $(VARIANT)/cmd ; $(MAKE) clean
	cd $(VARIANT)/uts ; $(MAKE) clean

.PHONY: all check stage1 lib stage2 cmds uts install shipinstall floppies clean
