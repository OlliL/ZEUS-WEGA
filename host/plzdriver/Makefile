# plz, uimage: the driver of PLZ/SYS and the converter of zobj modules to s.out objects of WEGA, built for the host (cross
# tools: they behave like /usr/bin/plz and /usr/bin/uimage). Sources: plz.c and uimage.c, from src/common/cmd/plz/nplz.c and
# src/common/cmd/plz/uimage/ztoc.1.c (port rules: ../HANDOFF_wega_disasm.md). plz runs the passes of host/ next to it
# (../cc/cpp/cpp, ../PLZ/sys/plzsys, ../PLZ/z8000/plzasm/plzasmz8000, ../PLZ/z8000/plzcg/plzcgz8000, uimage, ../ld/ld):
# make -C .. plzdriver builds them.
#
#   make                 build ./plz and ./uimage
#   test                 ../tools/corpus.sh --host plz uimage

HOSTCC = cc
CFLAGS = -O2 -Wall -Wextra -std=gnu99 -fsigned-char

all: plz uimage

LIB = ../tools/lib

plz: plz.c $(LIB)/exedir.c $(LIB)/exedir.h
	$(HOSTCC) $(CFLAGS) -I$(LIB) -o $@ plz.c $(LIB)/exedir.c

uimage: uimage.c
	$(HOSTCC) $(CFLAGS) -o $@ uimage.c

clean:
	rm -f plz uimage

.PHONY: all clean
