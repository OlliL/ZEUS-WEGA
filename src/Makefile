# src: the libraries, the commands and the kernel of the system VARIANT, all by the tools of the system itself (cc, scc, cas, ld, sld, as)
# and with the libraries of /lib and /usr/lib. The tree (increment 178): common/ the sources of both systems, VARIANT/ (wega, zeus) what
# only that system has; a build uses common/ and exactly one system directory, a path is in common/ or in a system directory, never in both
# (make check, chksys.sh). VDEF goes down to the Makefiles of the commands: -DWEGA for the WEGA build (a source that differs by system says
# #ifdef WEGA). A source tree serves one system only.
#
#   make VARIANT=wega     the system (default wega)
#   make check            the rule of the tree: no path both in common/ and in VARIANT/
#
#   make                  everything, in this order:
#   make lib              the libraries (common/lib)
#   make cmds             the commands (common/cmd, VARIANT/cmd)
#   make uts              the kernel (VARIANT/uts)
#   make libinstall       the libraries alone below PREFIX. The commands are linked with the libraries of /lib and /usr/lib: to have the
#                         new ones in them, install them between make lib and make cmds (under the emulator: Z8K_OVERLAY, a layer with them)
#   make install          the whole system below PREFIX
#   make packman          packs the manual pages below PREFIX (after make install)
#   make floppies         what the installation floppies and the start disk need besides the install tree (boot0.*, the kernel of the start disk, the text variants), below FLOPPIES (host/floppies)
#   make clean
#
# PREFIX: the root of make install.
SHELL = /bin/sh

VARIANT = wega
VDEF = -DWEGA
PREFIX = /
FLOPPIES = /floppies
MAKEARGS =

all: check lib cmds uts

check:
	sh chksys.sh common $(VARIANT)

# With two colons and nothing behind them the commands run always (make of WEGA has no .PHONY; a target that is also the name of a
# directory would be taken for done).

# not everything in lib/ is threadsafe
lib::
	cd common/lib ; $(MAKE) MAKEARGS=$(MAKEARGS) VDEF=$(VDEF) VARIANT=$(VARIANT)

cmds::
	cd common/cmd ; $(MAKE) MAKEARGS=$(MAKEARGS) all VDEF=$(VDEF) VARIANT=$(VARIANT)
	cd $(VARIANT)/cmd ; $(MAKE) MAKEARGS=$(MAKEARGS) all VDEF=$(VDEF) VARIANT=$(VARIANT)

uts::
	cd $(VARIANT)/uts ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all

libinstall::
	cd common/lib ; $(MAKE) install PREFIX=$(PREFIX) VDEF=$(VDEF) VARIANT=$(VARIANT)

install::
	cd common/lib  ; $(MAKE) install PREFIX=$(PREFIX) VDEF=$(VDEF) VARIANT=$(VARIANT)
	cd common/cmd  ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX) VDEF=$(VDEF) VARIANT=$(VARIANT)
	cd $(VARIANT)/cmd  ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX) VDEF=$(VDEF) VARIANT=$(VARIANT)
	cd common/etc  ; $(MAKE) install PREFIX=$(PREFIX) VARIANT=$(VARIANT)
	cd $(VARIANT)/etc  ; $(MAKE) install PREFIX=$(PREFIX)
	cd $(VARIANT)/man  ; $(MAKE) install PREFIX=$(PREFIX)
	cd common/head ; $(MAKE) install PREFIX=$(PREFIX)
	cd $(VARIANT)/head ; $(MAKE) install PREFIX=$(PREFIX)
	cd $(VARIANT)/uts  ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX)
	cd common/etc  ; $(MAKE) dirs PREFIX=$(PREFIX) VARIANT=$(VARIANT)

# the manual pages packed (pack), about a third of /usr/man less; not part of install: the release packs them for the floppies of WEGA and the tape of ZEUS
packman::
	sh packman.sh $(PREFIX)/usr/man

floppies:
	sh mkdirs.sh $(PREFIX)$(FLOPPIES)
	cd $(VARIANT)/cmd/BOOT0 ; $(MAKE) floppies FLOPPIES=$(PREFIX)$(FLOPPIES)
	cd $(VARIANT)/uts/conf ; $(MAKE) floppies FLOPPIES=$(PREFIX)$(FLOPPIES)
	cd $(VARIANT)/etc ; $(MAKE) floppies FLOPPIES=$(PREFIX)$(FLOPPIES)

clean::
	cd common/lib ; $(MAKE) clean
	cd common/cmd ; $(MAKE) clean
	cd $(VARIANT)/cmd ; $(MAKE) clean
	cd $(VARIANT)/uts ; $(MAKE) clean

.PHONY: all check lib cmds uts libinstall install floppies clean
