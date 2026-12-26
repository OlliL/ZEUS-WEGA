# oldlibc/calloc: the modules of the libraries, made by ../Makefile (target objs)

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccvw
CCV1 = ccv1
CCV1L = ccv1l
CCV0 = ccv0
CCV0P = ccv0p
CAS = casvw

objs: 0_1.o 0_2.o 0_3.o 0_4.o

# 0_1 (mkstr): the System III calloc.c with an unused label in front of num *= size (size from its frame home)
0_1.o: 0_1.c
	$(CCV0) -O -c $(INC) 0_1.c

# 0_2 (df 04/83, lex 01/83): the System III calloc.c, ccv1 (ccv1l gives the same bytes)
0_2.o: 0_2.c
	$(CCV1) -O -c $(INC) 0_2.c

0_3.o: 0_1.c
	-@mkdir 0_3.d 2>/dev/null
	cd 0_3.d ; $(CCV0P) -O -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head ../0_1.c ; mv 0_1.o ../0_3.o

0_4.o: 0_4.s
	$(CAS) -u -o 0_4.o 0_4.s

.PHONY: objs
