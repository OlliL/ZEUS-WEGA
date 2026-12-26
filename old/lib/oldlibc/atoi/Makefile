# oldlibc/atoi: the modules of the libraries, made by ../Makefile (target objs)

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

0_1.o: ../../../../old/lib/libc/common/gen/atoi.c
	$(CCV0P) -O -I../../../../old/lib/libc/common/gen -c $(INC) ../../../../old/lib/libc/common/gen/atoi.c ; mv atoi.o 0_1.o

0_2.o: ../../../../old/lib/libc/common/gen/atoi.c
	$(CCV1) -O -I../../../../old/lib/libc/common/gen -c $(INC) ../../../../old/lib/libc/common/gen/atoi.c ; mv atoi.o 0_2.o

# lex (01/83): ccv1l, the return through a temporary
0_3.o: ../../../../old/lib/libc/common/gen/atoi.c
	if [ -d v1l ] ; then : ; else mkdir v1l ; fi ; cd v1l ; $(CCV1L) -O -I../../../../../old/lib/libc/common/gen -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head ../../../../../old/lib/libc/common/gen/atoi.c ; mv atoi.o ../0_3.o

0_4.o: 0_4.s
	$(CAS) -u -o 0_4.o 0_4.s

.PHONY: objs
