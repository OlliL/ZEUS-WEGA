# oldlibc/clrerr: the modules of the libraries, made by ../Makefile (target objs)

CC = cc
CCV1 = ccv1
CCV1L = ccv1l
CCV0 = ccv0
CCV0P = ccv0p
CAS = cas

objs: 0_1.o

0_1.o: ../../../../src/common/lib/libc/common/stdio/clrerr.c
	$(CCV0P) -O -I../../../../src/common/lib/libc/common/stdio -c ../../../../src/common/lib/libc/common/stdio/clrerr.c ; mv clrerr.o 0_1.o

.PHONY: objs
