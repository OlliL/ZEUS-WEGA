# oldlibc/execlp: the modules of the libraries, made by ../Makefile (target objs); 0_1.s is execlp.s of
# ../libc before 2.2: it pops 10 bytes (inc r15,#10), 2.2 pops 12 (script 07/82)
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

objs: 0_1.o

0_1.o: 0_1.s
	$(CAS) -u -o 0_1.o 0_1.s

.PHONY: objs
