# oldlibc/data: the modules of the libraries, made by ../Makefile (target objs)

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
CCV0 = ccv0
CCV0P = ccv0p
CAS = casvw

objs: 0_1.o 0_2.o

0_1.o: 0_1.c
	$(CCV0P) -O -I../../../head/wega31 -c $(INC) 0_1.c

# libc-v14 (local): the data.c of ../libc with _NFILE 40
0_2.o: ../../../../old/lib/libc/common/stdio/data.c
	-@mkdir 0_2.d 2>/dev/null
	cd 0_2.d ; $(CC) -O -I../../../../head/oldnfile40 -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head ../../../../../old/lib/libc/common/stdio/data.c ; mv data.o ../0_2.o

.PHONY: objs
