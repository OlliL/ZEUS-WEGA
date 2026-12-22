# oldlibc/strcmp: the modules of the libraries, made by ../Makefile (target objs)

CC = cc
CCV1 = ccv1
CCV1L = ccv1l
CCV1J = ccv1j
CCV0 = ccv0
CCV0P = ccv0p
CAS = cas

objs: 0_1.o 0_2.o

0_1.o: ../../../../src/common/lib/libc/common/gen/strcmp.c
	$(CCV0P) -O -I../../../../src/common/lib/libc/common/gen -c ../../../../src/common/lib/libc/common/gen/strcmp.c ; mv strcmp.o 0_1.o

0_2.o: ../../../../src/common/lib/libc/common/gen/strcmp.c
	$(CCV1J) -O -I../../../head/oldv7 -c ../../../../src/common/lib/libc/common/gen/strcmp.c ; mv strcmp.o 0_2.o

.PHONY: objs
