# oldlibc/rdwr: the modules of the libraries, made by ../Makefile (target objs)

CC = cc
CCV1 = ccv1
CCV1L = ccv1l
CCV1J = ccv1j
CCV0 = ccv0
CCV0P = ccv0p
CAS = cas

objs: 0_1.o 0_2.o 0_3.o 0_4.o

0_1.o: ../../../../src/common/lib/libc/common/stdio/rdwr.c
	$(CCV1L) -O -I../../../head/oldv7 -I../../../../src/common/lib/libc/common/stdio -c ../../../../src/common/lib/libc/common/stdio/rdwr.c ; mv rdwr.o 0_1.o

0_2.o: ../../../../src/common/lib/libc/common/stdio/rdwr.c
	$(CCV1) -O -I../../../head/oldv7 -I../../../../src/common/lib/libc/common/stdio -c ../../../../src/common/lib/libc/common/stdio/rdwr.c ; mv rdwr.o 0_2.o

0_3.o: ../../../../src/common/lib/libc/common/stdio/rdwr.c
	$(CCV0P) -O -I../../../head/oldv7 -I../../../../src/common/lib/libc/common/stdio -c ../../../../src/common/lib/libc/common/stdio/rdwr.c ; mv rdwr.o 0_3.o

0_4.o: ../../../../src/common/lib/libc/common/stdio/rdwr.c
	$(CCV1J) -O -I../../../head/oldv7 -c ../../../../src/common/lib/libc/common/stdio/rdwr.c ; mv rdwr.o 0_4.o

.PHONY: objs
