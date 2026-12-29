# oldlibc/qsort: the modules of the libraries, made by ../Makefile (target objs)
SHELL = /bin/sh

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = ccvw
CCV1 = ccv1
CAS = casvw

objs: 0_1.o 0_2.o 0_3.o 0_4.o

# 0_1 (ls 02/83): V7's qsort.c (0_1.c), ccv1
0_1.o: 0_1.c
	$(CCV1) -O -c $(INC) 0_1.c

0_2.o: ../../../../old/lib/libc/common/gen/qsort.c
	$(CCV0P) -O -c $(INC) ../../../../old/lib/libc/common/gen/qsort.c ; mv qsort.o 0_2.o

# 0_3 (upkeep 11/83): the same text as 0_2 since the unused local of qs1 is gone (the word comes from OLD_D1S), ccv0p
0_3.o: 0_3.c
	$(CCV0P) -O -c $(INC) 0_3.c

# 0_4 (ex2.13recover 10/82): 0_1.c by ccv0 (ccv0p and ccv1 give other registers/frames), -O
0_4.o: 0_1.c
	cp 0_1.c q4.c ; $(CCV0) -O -c $(INC) q4.c ; mv q4.o 0_4.o ; rm -f q4.c

.PHONY: objs
