# oldlibc/filbuf: the modules of the libraries, made by ../Makefile (target objs)

SHELL = /bin/sh

CC = cc
CCV1 = ccv1
CCV1L = ccv1l
CCV1J = ccv1j
CCV0 = ccv0
CCV0P = ccv0p
CAS = cas

objs: 0_1.o 0_2.o 0_3.o 0_4.o 0_5.o

0_1.o: ../../../../old/lib/libc/common/stdio/filbuf.c
	$(CCV1L) -O -I../../../head/oldv7 -I../../../../old/lib/libc/common/stdio -c ../../../../old/lib/libc/common/stdio/filbuf.c ; mv filbuf.o 0_1.o

0_2.o: ../../../../old/lib/libc/common/stdio/filbuf.c
	$(CCV1) -O -I../../../head/oldv7 -I../../../../old/lib/libc/common/stdio -c ../../../../old/lib/libc/common/stdio/filbuf.c ; mv filbuf.o 0_2.o

0_3.o: ../../../../old/lib/libc/common/stdio/filbuf.c
	$(CCV0P) -O -I../../../head/oldv7 -I../../../../old/lib/libc/common/stdio -c ../../../../old/lib/libc/common/stdio/filbuf.c ; mv filbuf.o 0_3.o

0_4.o: ../../../../old/lib/libc/common/stdio/filbuf.c
	$(CCV1J) -O -I../../../head/oldv7 -c ../../../../old/lib/libc/common/stdio/filbuf.c ; mv filbuf.o 0_4.o

# libc-v14 (local): with _NFILE 40
0_5.o: ../../../../old/lib/libc/common/stdio/filbuf.c
	-@mkdir 0_5.d 2>/dev/null
	cd 0_5.d ; $(CC) -O -I../../../../head/oldnfile40 -c ../../../../../old/lib/libc/common/stdio/filbuf.c ; mv filbuf.o ../0_5.o

.PHONY: objs
