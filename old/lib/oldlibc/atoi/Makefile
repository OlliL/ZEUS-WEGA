# oldlibc/atoi: the modules of the libraries, made by ../Makefile (target objs)

SHELL = /bin/sh

CC = cc
CCV1 = ccv1
CCV1L = ccv1l
CCV0 = ccv0
CCV0P = ccv0p
CAS = cas

objs: 0_1.o 0_2.o 0_3.o 0_4.o

0_1.o: ../../../../src/common/lib/libc/common/gen/atoi.c
	$(CCV0P) -O -I../../../../src/common/lib/libc/common/gen -c ../../../../src/common/lib/libc/common/gen/atoi.c ; mv atoi.o 0_1.o

0_2.o: ../../../../src/common/lib/libc/common/gen/atoi.c
	$(CCV1) -O -I../../../../src/common/lib/libc/common/gen -c ../../../../src/common/lib/libc/common/gen/atoi.c ; mv atoi.o 0_2.o

# lex (01/83): ccv1l, the return through a temporary
0_3.o: ../../../../src/common/lib/libc/common/gen/atoi.c
	if [ -d v1l ] ; then : ; else mkdir v1l ; fi ; cd v1l ; $(CCV1L) -O -I../../../../../src/common/lib/libc/common/gen -c ../../../../../src/common/lib/libc/common/gen/atoi.c ; mv atoi.o ../0_3.o

0_4.o: 0_4.s
	$(CAS) -u -o 0_4.o 0_4.s

.PHONY: objs
