# oldtermlib: libtermlib-v1.a in .., the termcap library of the time of the old programs (ex 10/82), by v0 (ccv0).
#
# The sources are those of ../../../src/common/lib/libtermlib (2.11BSD, the forms of WEGA's libtermlib.a) in an older state, which the shipped
# libtermlib.a (v1, 01/83) no longer has: termcap.c tnchktc computes tbuf + (strlen(tbuf) - 2); tgoto.c sets its locals
# behind a label (start:) so that ccv0 reads CM and destline from their frame homes, as the original does (a form of the
# compiler, not of the authors: old/OLDCC_PARAMREGS.md). tputs.c is that of ../libtermlib.
#
#   make        ../libtermlib-v1.a
#   make clean
SHELL = /bin/sh

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CCV0 = ccv0
# the symbol order of the PLZ assembler (-H of the old cas): zmenu keeps its symbol table (2026-12-09)
PLZ = -:a-H
AR = ar
CFLAGS = -O -DCM_N -DCM_GT -DCM_B -DCM_D
OBJS = termcap.o tgoto.o tputs.o

all: ../libtermlib-v1.a

../libtermlib-v1.a: $(OBJS)
	rm -f $@
	$(AR) r $@ $(OBJS)

termcap.o: termcap.c
	$(CCV0) $(PLZ) $(CFLAGS) -c $(INC) termcap.c
tgoto.o: tgoto.c
	$(CCV0) $(PLZ) $(CFLAGS) -c $(INC) tgoto.c
tputs.o: tputs.c
	$(CCV0) $(PLZ) $(CFLAGS) -c $(INC) tputs.c

clean:
	rm -f ../libtermlib-v1.a $(OBJS)

.PHONY: all clean
