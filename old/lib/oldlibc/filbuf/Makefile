# oldlibc/filbuf: the modules of the libraries, made by ../Makefile (target objs)

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccvw
CCV1 = ccv1
CCV1L = ccv1l
CCV1J = ccv1j
CCV0 = ccv0
CCV0P = ccv0p
CAS = casvw

objs: 0_1.o 0_2.o 0_3.o 0_4.o 0_5.o

0_1.o: ../../../../old/lib/libc/common/stdio/filbuf.c
	$(CCV1L) -O -I../../../head/oldv7 -I../../../../old/lib/libc/common/stdio -c $(INC) ../../../../old/lib/libc/common/stdio/filbuf.c ; mv filbuf.o 0_1.o

0_2.o: ../../../../old/lib/libc/common/stdio/filbuf.c
	$(CCV1) -O -I../../../head/oldv7 -I../../../../old/lib/libc/common/stdio -c $(INC) ../../../../old/lib/libc/common/stdio/filbuf.c ; mv filbuf.o 0_2.o

0_3.o: ../../../../old/lib/libc/common/stdio/filbuf.c
	$(CCV0P) -O -I../../../head/oldv7 -I../../../../old/lib/libc/common/stdio -c $(INC) ../../../../old/lib/libc/common/stdio/filbuf.c ; mv filbuf.o 0_3.o

0_4.o: ../../../../old/lib/libc/common/stdio/filbuf.c
	$(CCV1J) -O -I../../../head/oldv7 -c $(INC) ../../../../old/lib/libc/common/stdio/filbuf.c ; mv filbuf.o 0_4.o

# libc-v14 (local): with _NFILE 40
0_5.o: ../../../../old/lib/libc/common/stdio/filbuf.c
	-@mkdir 0_5.d 2>/dev/null
	cd 0_5.d ; $(CC) -O -I../../../../head/oldnfile40 -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head ../../../../../old/lib/libc/common/stdio/filbuf.c ; mv filbuf.o ../0_5.o

.PHONY: objs
