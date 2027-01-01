# cas: the Z8000 assembler built for Linux (a cross tool: it behaves like /bin/cas of ZEUS 3.21
# and writes the same object files). Source: derived from src/common/cmd/cas (the decompilation of
# /bin/cas); table1.c, table2.c, pstab.c and pstdata.h are the generated tables of that directory.
#
#   make                 build ./cas
#   make parser          make parser.c and parser.h from parser.y with the original yacc
#                        (run by z8k-emu, WEGA=...). Both files are in the repository: the
#                        tables of another yacc handle syntax errors differently.

HOSTCC = cc
CFLAGS = -O2 -g -Wall -Wextra -funsigned-char
# macOS: the binary holds the debug map with the mtimes of the objects: every build differs, the corpora (cache key: the
# binary) then never hit; -Wl,-S leaves the debug map out
ifeq ($(shell uname -s),Darwin)
LDFLAGS += -Wl,-S
endif
# the WEGA 3.1 tree: WEGA_ROOT of ../tools/paths.sh
WEGA := $(shell PATHS_MODE=print sh ../tools/paths.sh | sed -n 's/^WEGA_ROOT=//p')
EMU  = $(abspath ../z8k-emu/z8k-emu)

OBJS = main.o error.o ifile.o getops.o instr.o scanner.o nodes.o parser.o pst.o subr.o symbols.o \
	ssymtab.o table1.o table2.o locntr.o expr.o p2loop.o ofile.o gen.o assemble.o pstab.o \
	jpr.o jpr2.o optim.o listing.o

all: cas

cas: $(OBJS)
	$(HOSTCC) $(CFLAGS) $(LDFLAGS) -o $@ $(OBJS)

%.o: %.c cas.h
	$(HOSTCC) $(CFLAGS) -c -o $@ $<

# parser.c is kept in the repository (mkparser.sh): no rule of make may overwrite it with bison
%.c: %.y

# the skeleton of yacc sets its stack pointers to &yys[-1] (the first push increments them): no bounds check of the sanitizers
# there (clang's -fsanitize=undefined of macOS stops at it)
NOBOUNDS = -fno-sanitize=bounds
parser.o: parser.c cas.h	# the text of yaccpar: a label, a case without break
	$(HOSTCC) $(CFLAGS) -Wno-unused-label -Wno-implicit-fallthrough $(NOBOUNDS) -c -o $@ parser.c

parser:
	WEGA=$(abspath $(WEGA)) EMU=$(EMU) sh mkparser.sh

scanner.o: parser.h

clean:
	rm -f *.o cas

.PHONY: all clean parser
