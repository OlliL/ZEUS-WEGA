# oldlibc/doscan: the modules of the libraries, made by ../Makefile (target objs)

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

objs: 0_1.o 0_2.o 0_3.o 0_4.o 0_5.o

0_1.o: 0_1.c
	$(CCV1) -O -I../../../head/oldv7 -c $(INC) 0_1.c

0_2.o: 0_2.c
	$(CC) -O -I../../../head/oldnfile40 -c $(INC) 0_2.c

0_3.o: 0_3.s
	$(CAS) -u -o 0_3.o 0_3.s

0_4.o: 0_1.c
	-@mkdir 0_4.d 2>/dev/null
	cd 0_4.d ; $(CCV0P) -O -I../../../../head/oldv7 -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head ../0_1.c ; mv 0_1.o ../0_4.o

# 0_5: 0_5.s, the output of the codgen of v0 without OLD_D3K2 for 0_1.c (atrun, libc-v1; no driver has that combination, owner 2026-12-04)
0_5.o: 0_5.s
	$(CAS) -u -o 0_5.o 0_5.s

.PHONY: objs
