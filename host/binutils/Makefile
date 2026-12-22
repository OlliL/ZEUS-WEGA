# binutils: ranlib, strip and size of WEGA built for Linux (cross tools). They
# behave like the WEGA programs and write the same files. Sources: derived from
# ../../src/common/cmd/{ranlib,strip,size}.c; helpers in ../tools/lib (sobj, exedir).
#
#   make                 build ranlib, strip, size
#   test                 ../tools/corpus.sh --host ranlib strip size   (the corpora of ../../compare/NAME, no make target)

HOSTCC = cc
CFLAGS = -O2 -Wall -Wextra
LIB  = ../tools/lib

all: ranlib strip size

ranlib: ranlib.c $(LIB)/sobj.c $(LIB)/sobj.h $(LIB)/exedir.c $(LIB)/exedir.h
	$(HOSTCC) $(CFLAGS) -I$(LIB) -o $@ ranlib.c $(LIB)/sobj.c $(LIB)/exedir.c

strip size: $(LIB)/sobj.c $(LIB)/sobj.h
strip: strip.c
	$(HOSTCC) $(CFLAGS) -I$(LIB) -o $@ strip.c $(LIB)/sobj.c
size: size.c
	$(HOSTCC) $(CFLAGS) -I$(LIB) -o $@ size.c $(LIB)/sobj.c

clean:
	rm -f ranlib strip size

.PHONY: all clean
