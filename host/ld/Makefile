# ld, sld, gld: the WEGA loaders built for Linux (cross tools). They write the same files as /bin/ld
# (non-segmented), /bin/sld and /bin/gld (segmented) of WEGA. Sources: ld.c, sld.c, gld.c, written from the original
# binaries (see ../KNOWLEDGE.md).
#
#   make                 build ./ld, ./sld and ./gld

HOSTCC = cc
CFLAGS = -O2 -Wall -Wextra -std=gnu99 -I../tools/lib
# the WEGA 3.1 tree: WEGA_ROOT of ../tools/paths.sh
WEGA := $(shell PATHS_MODE=print sh ../tools/paths.sh | sed -n 's/^WEGA_ROOT=//p')
EMU  = $(abspath ../z8k-emu/z8k-emu)

all: ld sld gld

LDSRC = nonseg/ld.c nonseg/symbols.c nonseg/copyname.c nonseg/printname.c

ld: $(LDSRC) nonseg/ld.h nonseg/proto.h
	$(HOSTCC) $(CFLAGS) -fsigned-char -Inonseg -I. -o $@ $(LDSRC)

SLDSRC = seg/ld.c seg/ldm.c seg/symbols.c seg/copyname.c seg/printname.c seg/swap.c seg/ext.c seg/dump.c

sld: $(SLDSRC) seg/ld.h seg/proto.h
	$(HOSTCC) $(CFLAGS) -fsigned-char -Iseg -I. -o $@ $(SLDSRC)

gld: gld.c
	$(HOSTCC) $(CFLAGS) -o $@ gld.c

clean:
	rm -f ld sld gld

.PHONY: all clean
