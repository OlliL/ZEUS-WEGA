# lex: the lexical analyzer generator of WEGA built for the host (a cross tool: it writes the same lex.yy.c as /usr/bin/lex
# of WEGA). Sources: lmain.c, sub1.c, sub2.c, header.c, ldefs.c, once.c, parser.y of ../../src/common/cmd/lex (port rules:
# ../HANDOFF_wega_disasm.md; the prototypes in proto.h). The tree of lex holds pointers in int (WEGA): intptr_t here.
# The driver /usr/lib/lex/ncform (nrform) is read below $WEGA_ROOT. parser.y is made into y.tab.c by the yacc of
# ../yacc with the skeleton of ../../src/common/cmd/yacc/yaccpar (the same y.tab.c as on WEGA); y.tab.c is compiled
# without the warnings of that skeleton (K&R: yyparse without a type, the label yyerrlab, a case that falls through; &yys[-1], clang).
#
#   make                 build ./lex
#   test                 ../tools/corpus.sh --host lex

HOSTCC = cc
# the skeleton sets its stack pointers to &yys[-1] (the first push increments them): no bounds check of the sanitizers
# for that file (clang's -fsanitize=undefined stops there)
NOBOUNDS = -fno-sanitize=bounds
CFLAGS = -O2 -Wall -Wextra -std=gnu99 -fsigned-char
YACC = ../yacc/yacc
YACCPAR = ../../src/common/cmd/yacc/yaccpar

all: lex

LIB = ../tools/lib
OBJS = lmain.o y.tab.o sub1.o sub2.o header.o

lex: $(OBJS) $(LIB)/exedir.c $(LIB)/exedir.h
	$(HOSTCC) $(CFLAGS) -o $@ $(OBJS) $(LIB)/exedir.c

y.tab.c: parser.y $(YACCPAR)
	rm -rf yroot ; mkdir -p yroot/usr/lib ; cp $(YACCPAR) yroot/usr/lib/yaccpar
	WEGA_ROOT=`pwd`/yroot $(YACC) parser.y
	rm -rf yroot

y.tab.o: y.tab.c ldefs.c proto.h
	$(HOSTCC) $(CFLAGS) -Wno-implicit-int -Wno-unused-label -Wno-implicit-fallthrough -Wno-array-bounds -I$(LIB) $(NOBOUNDS) -c y.tab.c

lmain.o: lmain.c once.c ldefs.c proto.h
	$(HOSTCC) $(CFLAGS) -I$(LIB) -c lmain.c
sub1.o: sub1.c ldefs.c proto.h
	$(HOSTCC) $(CFLAGS) -I$(LIB) -c sub1.c
sub2.o: sub2.c ldefs.c proto.h
	$(HOSTCC) $(CFLAGS) -I$(LIB) -c sub2.c
header.o: header.c ldefs.c proto.h
	$(HOSTCC) $(CFLAGS) -I$(LIB) -c header.c

clean:
	rm -f lex $(OBJS) y.tab.c

.PHONY: all clean
