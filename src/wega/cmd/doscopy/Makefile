# 1.3 is the version built, with the corrections of ZEUS/WEGA 3.3; WEGA 3.1 had 1.1
SHELL = /bin/sh

DOSCOPY_VERSION = 1.3
PREFIX = /

all:
	cd $(DOSCOPY_VERSION) ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) $@

clean:
	cd $(DOSCOPY_VERSION) ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) $@

install:
	cd $(DOSCOPY_VERSION) ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) install PREFIX=$(PREFIX)
