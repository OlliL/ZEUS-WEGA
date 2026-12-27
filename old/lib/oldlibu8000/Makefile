# oldlibu8000: ../libu8000-v1.a, the disassembler library of WEGA 3.1 (disasm.c 1.2, 01/29/83) for adb, by v1 (ccv1) without -O;
# ZEUS 3.21 has libz8000 (../../../src/common/lib/libz8000). WEGA 3.1's slibu8000.a is in the tag v3.1-wega.
#
#   make        ../libu8000-v1.a
#   make clean
SHELL = /bin/sh

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones
SRCTOP = ../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CCV1 = ccv1
AR = ar

all: ../libu8000-v1.a

../libu8000-v1.a: disasm.o
	rm -f $@
	$(AR) r $@ disasm.o

disasm.o: disasm.c
	$(CCV1) -c $(INC) disasm.c

clean:
	rm -f ../libu8000-v1.a disasm.o

.PHONY: all clean
