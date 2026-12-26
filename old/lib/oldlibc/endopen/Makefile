# oldlibc/endopen: the modules of the libraries, made by ../Makefile (target objs)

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

objs: 0_1.o 0_2.o 0_3.o 0_4.o 0_5.o 0_6.o 0_7.o

0_1.o: 0_5.c
	-@mkdir 0_1.d 2>/dev/null
	cd 0_1.d ; $(CCV1L) -O -I../../../../head/oldv7 -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head ../0_5.c ; mv 0_5.o ../0_1.o

0_2.o: ../../../../old/lib/libc/common/stdio/endopen.c
	$(CCV1) -O -I../../../../old/lib/libc/common/stdio -c $(INC) ../../../../old/lib/libc/common/stdio/endopen.c ; mv endopen.o 0_2.o

0_3.o: 0_3.c
	$(CCV0P) -O -c $(INC) 0_3.c

0_4.o: ../../../../old/lib/libc/common/stdio/endopen.c
	$(CCV0P) -O -I../../../../old/lib/libc/common/stdio -c $(INC) ../../../../old/lib/libc/common/stdio/endopen.c ; mv endopen.o 0_4.o

0_5.o: 0_5.c
	$(CCV1J) -O -I../../../head/oldv7 -c $(INC) 0_5.c

0_6.o: 0_3.c
	-@mkdir 0_6.d 2>/dev/null
	cd 0_6.d ; $(CCV1J) -O -I../../../../head/oldv7 -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head ../0_3.c ; mv 0_3.o ../0_6.o

.PHONY: objs

# 0_3.c before the modes "rw" and "wr" (adventure, 08/81)
0_7.o: 0_7.c
	$(CCV0P) -O -c $(INC) 0_7.c
