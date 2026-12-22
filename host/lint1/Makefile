# lint1: the first pass of lint of WEGA built for the host (it writes the same .ln files as /usr/lib/lint1 of WEGA: the
# libraries llib-lc.ln and llib-port.ln). Sources: System III's mip (trees.c, pftn.c, scan.c, comm1.c, optim.c, xdefs.c,
# messages.c, cgram.y), lerror.c, msgbuf.c, lint.c of ../../src/common/cmd/lint (port rules: ../HANDOFF_wega_disasm.md;
# the prototypes in proto.h, lproto.h). cgram.y is made into cgram.c by the yacc of ../yacc with the skeleton of
# ../../src/common/cmd/yacc/yaccpar; cgram.c is compiled without the warnings of that skeleton (K&R: yyparse without
# a type, the label yyerrlab, a case that falls through; &yys[-1], clang). The .ln records and the header message buffer file (-H, read by
# lint2 of WEGA) are written as WEGA writes them (lint.c putlrec, lerror.c puthdrs, puthrec); the sizes of the types are
# those of the Z8000.
#
#   make                 build ./lint1
#   test                 ../tools/corpus.sh --host lint1

HOSTCC = cc
# the skeleton sets its stack pointers to &yys[-1] (the first push increments them): no bounds check of the sanitizers
# for that file (clang's -fsanitize=undefined stops there)
NOBOUNDS = -fno-sanitize=bounds
CFLAGS = -O2 -Wall -Wextra -std=gnu99 -fsigned-char
DEFS = -DLINT -DBUG4 -Dunix=1 -Dz8000=1 -Imip -I.
YACC = ../yacc/yacc
YACCPAR = ../../src/common/cmd/yacc/yaccpar
H = mip/manifest mip/mfile1 mip/messages.h macdefs proto.h lproto.h lerror.h lmanifest

OBJS = trees.o pftn.o scan.o comm1.o messages.o optim.o xdefs.o cgram.o lerror.o msgbuf.o lint.o

all: lint1

lint1: $(OBJS)
	$(HOSTCC) $(CFLAGS) -o $@ $(OBJS)

cgram.c: mip/cgram.y $(YACCPAR)
	rm -rf yroot ; mkdir -p yroot/usr/lib ; cp $(YACCPAR) yroot/usr/lib/yaccpar
	WEGA_ROOT=`pwd`/yroot $(YACC) mip/cgram.y && mv y.tab.c cgram.c
	rm -rf yroot

cgram.o: cgram.c $(H)
	$(HOSTCC) $(CFLAGS) $(DEFS) -Wno-implicit-int -Wno-unused-label -Wno-implicit-fallthrough -Wno-array-bounds $(NOBOUNDS) -c cgram.c

trees.o: mip/trees.c $(H)
	$(HOSTCC) $(CFLAGS) $(DEFS) -c mip/trees.c
pftn.o: mip/pftn.c $(H)
	$(HOSTCC) $(CFLAGS) $(DEFS) -c mip/pftn.c
scan.o: mip/scan.c $(H)
	$(HOSTCC) $(CFLAGS) $(DEFS) -c mip/scan.c
comm1.o: mip/comm1.c $(H) mip/common
	$(HOSTCC) $(CFLAGS) $(DEFS) -c mip/comm1.c
messages.o: mip/messages.c $(H)
	$(HOSTCC) $(CFLAGS) $(DEFS) -c mip/messages.c
optim.o: mip/optim.c $(H)
	$(HOSTCC) $(CFLAGS) $(DEFS) -c mip/optim.c
xdefs.o: mip/xdefs.c $(H)
	$(HOSTCC) $(CFLAGS) $(DEFS) -c mip/xdefs.c
lerror.o: lerror.c $(H)
	$(HOSTCC) $(CFLAGS) $(DEFS) -c lerror.c
msgbuf.o: msgbuf.c $(H)
	$(HOSTCC) $(CFLAGS) $(DEFS) -c msgbuf.c
lint.o: lint.c $(H)
	$(HOSTCC) $(CFLAGS) $(DEFS) -c lint.c

test: lint1
	sh ../tools/corpus.sh --host lint1

clean:
	rm -f lint1 $(OBJS) cgram.c y.tab.c

.PHONY: all test clean
