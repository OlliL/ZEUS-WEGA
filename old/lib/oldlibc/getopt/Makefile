# oldlibc/getopt: the modules of the libraries, made by ../Makefile (target objs)
SHELL = /bin/sh

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = ccvw
CCV1 = ccv1
CCV1L = ccv1l
CCV0 = ccv0
CCV0P = ccv0p
CAS = casvw

objs: 0_1.o 0_2.o

0_1.o: ../../../../old/lib/libc/common/gen/getopt.c
	$(CCV1) -O -I../../../head/oldv7 -c $(INC) ../../../../old/lib/libc/common/gen/getopt.c ; mv getopt.o 0_1.o

# 0_2 (getopt, mesg, deroff 07/82): 0_2.c, ccv0 -O with the oldv7 stdio.h; -:a-H: the commons in the order of the old
# cas -H (optarg in front of optopt, as mesg has them; old/OLDCC.md D17)
0_2.o: 0_2.c
	$(CCV0) -:a-H -O -I../../../head/oldv7 -c $(INC) 0_2.c

.PHONY: objs
