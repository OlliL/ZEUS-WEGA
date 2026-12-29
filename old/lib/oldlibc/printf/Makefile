# oldlibc/printf: the modules of the libraries, made by ../Makefile (target objs)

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

objs: 0_1.o 0_2.o 0_3.o 0_4.o 0_5.o 0_6.o 0_7.o 0_8.o

0_1.o: 0_2.c
	-@mkdir 0_1.d 2>/dev/null
	cd 0_1.d ; $(CCV1L) -O -I../../../../head/oldv7 -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head ../0_2.c ; mv 0_2.o ../0_1.o

0_2.o: 0_2.c
	$(CCV1) -O -I../../../head/oldv7 -c $(INC) 0_2.c

0_3.o: 0_5.c
	-@mkdir 0_3.d 2>/dev/null
	cd 0_3.d ; $(CCV0) -O -I../../../../head/oldv7 -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head ../0_5.c ; mv 0_5.o ../0_3.o

0_4.o: 0_4.c
	$(CCV1) -O -c $(INC) 0_4.c

0_5.o: 0_5.c
	$(CCV0P) -O -I../../../head/oldv7 -c $(INC) 0_5.c

0_6.o: 0_4.c
	-@mkdir 0_6.d 2>/dev/null
	cd 0_6.d ; $(CCV1) -O -I../../../../head/oldv7 -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head ../0_4.c ; mv 0_4.o ../0_6.o

0_7.o: 0_2.c
	-@mkdir 0_7.d 2>/dev/null
	cd 0_7.d ; $(CCV1J) -O -I../../../../head/oldv7 -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head ../0_2.c ; mv 0_2.o ../0_7.o

0_8.o: 0_8.c
	$(CC) -O -I../../../head/oldnfile40 -c $(INC) 0_8.c

.PHONY: objs
