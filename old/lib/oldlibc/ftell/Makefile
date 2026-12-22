# oldlibc/ftell: the modules of the libraries, made by ../Makefile (target objs)

CC = cc
CCV1 = ccv1
CCV1L = ccv1l
CCV0 = ccv0
CCV0P = ccv0p
CAS = cas

objs: 0_1.o 0_2.o 0_3.o 0_4.o

0_1.o: ../../../../src/common/lib/libc/common/stdio/ftell.c
	$(CCV0) -O -I../../../../src/common/lib/libc/common/stdio -c ../../../../src/common/lib/libc/common/stdio/ftell.c ; mv ftell.o 0_1.o

0_2.o: ../../../../src/common/lib/libc/common/stdio/ftell.c
	$(CCV0P) -O -I../../../../src/common/lib/libc/common/stdio -c ../../../../src/common/lib/libc/common/stdio/ftell.c ; mv ftell.o 0_2.o

0_3.o: 0_3.s
	$(CAS) -u -o 0_3.o 0_3.s

0_4.o: 0_4.s
	$(CAS) -u -o 0_4.o 0_4.s

.PHONY: objs
