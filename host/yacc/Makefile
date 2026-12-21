# yacc: the parser generator of WEGA built for the host (a cross tool: it writes the same y.tab.c, y.tab.h and y.output as
# /usr/bin/yacc of WEGA; another yacc, bison -y or byacc, gives other tables). Sources: y1.c .. y4.c, dextern, files of
# ../../src/common/cmd/yacc (port rules: ../HANDOFF_wega_disasm.md; the prototypes in proto.h). The skeleton
# /usr/lib/yaccpar is read below $WEGA_ROOT.
#
#   make                 build ./yacc
#   test                 ../tools/corpus.sh --host yacc

HOSTCC = cc
CFLAGS = -O2 -Wall -Wextra -std=gnu99 -fsigned-char

all: yacc

LIB = ../tools/lib
SRCS = y1.c y2.c y3.c y4.c

yacc: $(SRCS) dextern files proto.h $(LIB)/exedir.c $(LIB)/exedir.h
	$(HOSTCC) $(CFLAGS) -I$(LIB) -o $@ $(SRCS) $(LIB)/exedir.c

clean:
	rm -f yacc

.PHONY: all clean
