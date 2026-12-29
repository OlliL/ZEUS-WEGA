# oldlibc/strncat: the modules of the libraries, made by ../Makefile (target objs)

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccvw
CCV1 = ccv1
CCV0 = ccv0
CAS = casvw

objs: 0_1.o 0_2.o

# 0_1 (ls 02/83): the strncat.c of libc, ccv1
0_1.o: ../../../../old/lib/libc/common/gen/strncat.c
	$(CCV1) -O -I../../../../old/lib/libc/common/gen -c $(INC) ../../../../old/lib/libc/common/gen/strncat.c ; mv strncat.o 0_1.o

# 0_2: the same source by ccv0 (zmenu, zmprint)
0_2.o: ../../../../old/lib/libc/common/gen/strncat.c
	-@mkdir 0_2.d 2>/dev/null
	cd 0_2.d ; $(CCV0) -O -I../../../../../old/lib/libc/common/gen -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head ../../../../../old/lib/libc/common/gen/strncat.c ; mv strncat.o ../0_2.o

.PHONY: objs
