# oldlibc/popen: the modules of the libraries, made by ../Makefile (target objs)
SHELL = /bin/sh

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = ccvw
CCV1 = ccv1
CCV1L = ccv1l
CCV0 = ccv0
CCV0P = ccv0p
CAS = casvw

objs: 0_1.o 0_2.o 0_3.o

0_1.o: ../../../../old/lib/libc/common/stdio/popen.c
	$(CCV0P) -O -I../../../head/oldv7 -c $(INC) ../../../../old/lib/libc/common/stdio/popen.c ; mv popen.o 0_1.o

# 0_2: the same source by ccv0 (ex2.13preserve, 10/82)
0_2.o: ../../../../old/lib/libc/common/stdio/popen.c
	$(CCV0) -O -I../../../head/oldv7 -c $(INC) ../../../../old/lib/libc/common/stdio/popen.c ; mv popen.o 0_2.o

# 0_3: cut from awk (03/11/83; 0_1 with larger frames in popen and pclose)
0_3.o: 0_3.s
	$(CAS) -u -o 0_3.o 0_3.s

.PHONY: objs
