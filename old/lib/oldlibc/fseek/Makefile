# oldlibc/fseek: the modules of the libraries, made by ../Makefile (target objs)

CC = cc
CCV1 = ccv1
CCV1L = ccv1l
CCV0 = ccv0
CCV0P = ccv0p
CAS = cas

objs: 0_1.o 0_2.o 0_3.o 0_4.o

0_1.o: ../../../../src/common/lib/libc/common/stdio/fseek.c
	$(CCV1) -O -I../../../../src/common/lib/libc/common/stdio -c ../../../../src/common/lib/libc/common/stdio/fseek.c ; mv fseek.o 0_1.o

# 0_2 (libc-v1): v0 with OLD_D3K2 (offset, the second parameter, stays known at the labels)
0_2.o: ../../../../src/common/lib/libc/common/stdio/fseek.c
	$(CCV0) -O -I../../../../src/common/lib/libc/common/stdio -c ../../../../src/common/lib/libc/common/stdio/fseek.c ; mv fseek.o 0_2.o

0_3.o: ../../../../src/common/lib/libc/common/stdio/fseek.c
	$(CCV1L) -O -I../../../../src/common/lib/libc/common/stdio -c ../../../../src/common/lib/libc/common/stdio/fseek.c ; mv fseek.o 0_3.o

0_4.o: 0_4.s
	$(CAS) -u -o 0_4.o 0_4.s

.PHONY: objs
