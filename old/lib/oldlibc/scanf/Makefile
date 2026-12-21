# oldlibc/scanf: the modules of the libraries, made by ../Makefile (target objs)

CC = cc
CCV1 = ccv1
CCV1L = ccv1l
CCV1J = ccv1j
CCV0 = ccv0
CCV0P = ccv0p
CAS = cas

objs: 0_1.o 0_2.o 0_3.o

0_1.o: ../../../../src/common/lib/libc/common/stdio/scanf.c
	$(CCV1J) -O -I../../../../src/common/lib/libc/common/stdio -c ../../../../src/common/lib/libc/common/stdio/scanf.c ; mv scanf.o 0_1.o

0_2.o: ../../../../src/common/lib/libc/common/stdio/scanf.c
	$(CCV0P) -O -I../../../../src/common/lib/libc/common/stdio -c ../../../../src/common/lib/libc/common/stdio/scanf.c ; mv scanf.o 0_2.o

# 0_3: ccv0 (atrun, libc-v1)
0_3.o: ../../../../src/common/lib/libc/common/stdio/scanf.c
	$(CCV0) -O -I../../../../src/common/lib/libc/common/stdio -c ../../../../src/common/lib/libc/common/stdio/scanf.c ; mv scanf.o 0_3.o

.PHONY: objs
