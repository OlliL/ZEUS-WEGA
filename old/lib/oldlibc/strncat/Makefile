# oldlibc/strncat: the modules of the libraries, made by ../Makefile (target objs)

SHELL = /bin/sh

CC = cc
CCV1 = ccv1
CCV0 = ccv0
CAS = cas

objs: 0_1.o 0_2.o

# 0_1 (ls 02/83): the strncat.c of libc, ccv1
0_1.o: ../../../../src/common/lib/libc/common/gen/strncat.c
	$(CCV1) -O -I../../../../src/common/lib/libc/common/gen -c ../../../../src/common/lib/libc/common/gen/strncat.c ; mv strncat.o 0_1.o

# 0_2: the same source by ccv0 (zmenu, zmprint)
0_2.o: ../../../../src/common/lib/libc/common/gen/strncat.c
	-@mkdir 0_2.d 2>/dev/null
	cd 0_2.d ; $(CCV0) -O -I../../../../../src/common/lib/libc/common/gen -c ../../../../../src/common/lib/libc/common/gen/strncat.c ; mv strncat.o ../0_2.o

.PHONY: objs
