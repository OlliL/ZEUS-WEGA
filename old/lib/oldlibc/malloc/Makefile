# oldlibc/malloc: the modules of the libraries, made by ../Makefile (target objs)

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

objs: 0_1.o 0_2.o 0_3.o 0_4.o 0_6.o 0_7.o 0_8.o

0_1.o: malloc.c
	-@mkdir 0_1.d 2>/dev/null
	cd 0_1.d ; $(CCV1L) -O -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head ../malloc.c ; mv malloc.o ../0_1.o

0_2.o: malloc.c
	$(CCV1) -O -c $(INC) malloc.c ; mv malloc.o 0_2.o

0_3.o: 0_3.s
	$(CAS) -u -o 0_3.o 0_3.s

0_4.o: 0_4.s
	$(CAS) -u -o 0_4.o 0_4.s

0_6.o: malloc.c
	-@mkdir 0_6.d 2>/dev/null
	cd 0_6.d ; $(CCV1J) -O -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head ../malloc.c ; mv malloc.o ../0_6.o

0_7.o: 0_7.c
	$(CC) -O -c $(INC) 0_7.c

0_8.o: 0_8.c
	$(CCV0) -O -c $(INC) 0_8.c

.PHONY: objs
