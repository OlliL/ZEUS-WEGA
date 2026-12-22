# cparse, scparse: pass 1 of cc and scc (the PCC front end) built for Linux (cross tools: they behave like /lib/cparse and /lib/scparse of ZEUS 3.21).
# Sources: taken over from ../../../src/common/cmd/cc/cparse by the port rules in ../../HANDOFF_wega_disasm.md; scparse is the same source with -DSEG.
# cgram1.c is kept in the repository: made from cgram1.y by the yacc of WEGA (make parser, mkparser.sh); the tables of bison
# have other default reductions, so a syntax error was found at another place.
#
#   make                 build ./cparse and ./scparse
#   test                 ../../tools/corpus.sh --host cparse scparse   (the corpora of ../../../compare/cparse and scparse, no make target)
#   make parser WEGA=dir cgram1.c again from cgram1.y
#   make clean

HOSTCC = cc
CFLAGS = -O2 -Wall -Wextra -std=gnu99 -fsigned-char
OBJS = xdefs1 scan1 pftn1 trees1 optim1 code1 local1 comm1 vinit1 sym1 sym2 zalloc
SRCS = cgram1.c $(OBJS:=.c)
HDRS = mfile1 ../mip/manifest ../z8000/macdefs cpproto.h ../mip/common.2.5 ../mip/optim.2.5

all: cparse scparse

parser:
	WEGA=$(abspath $(WEGA)) EMU=$(EMU) sh mkparser.sh

# cgram1.c an object of its own: the skeleton of yacc sets its stack pointers to &yys[-1] (the first push increments them), no
# bounds check of the sanitizers there (clang's -fsanitize=undefined of macOS stops at it)
NOBOUNDS = -fno-sanitize=bounds

cgram1.o: cgram1.c $(HDRS)
	$(HOSTCC) $(CFLAGS) $(NOBOUNDS) -I. -c -o $@ cgram1.c

scgram1.o: cgram1.c $(HDRS)
	$(HOSTCC) $(CFLAGS) $(NOBOUNDS) -I. -DSEG -c -o $@ cgram1.c

cparse: cgram1.o $(SRCS) $(HDRS)
	$(HOSTCC) $(CFLAGS) -I. -o $@ cgram1.o $(OBJS:=.c)

scparse: scgram1.o $(SRCS) $(HDRS)
	$(HOSTCC) $(CFLAGS) -I. -DSEG -o $@ scgram1.o $(OBJS:=.c)

clean:
	rm -f cparse scparse cgram1.o scgram1.o

# no rule of make may overwrite cgram1.c with a yacc of the host
%.c: %.y

.PHONY: all clean parser
