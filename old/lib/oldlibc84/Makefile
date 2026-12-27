# oldlibc84: ../libc-v22.a, the libc of the system (../../../src/common/lib/libc) with the gets of 05/84: a first character '\n'
# (an empty line) returns NULL as the end of the file does. Found in ct (05/21/84), prs, rmchg with rmdel and cdc, admin (05/29/84) of
# ZEUS 3.21; the libc.a of ZEUS 3.21 and the programs of 06/84 (get) have gets.c 2.1 of 09/12/83 (measured: the code of
# all programs of ZEUS 3.21). Every other member is the one of the system: made behind src/common/lib (../../Makefile, libc84) and
# again when the system changes (../../../src/Makefile, install).
#
#   make        ../libc-v22.a
#   make clean
SHELL = /bin/sh

# the headers of src, never those of the system that builds (increment 210); SRCTOP: the way to src
SRCTOP = ../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CCVM = ccvm
AR = ar
SYSLIBC = $(SRCTOP)/common/lib/libc/build/nonseg/libc.a

all: ../libc-v22.a

../libc-v22.a: $(SYSLIBC) gets.o
	rm -f $@ libc.tmp
	cp $(SYSLIBC) libc.tmp
	$(AR) r libc.tmp gets.o
	mv libc.tmp $@

gets.o: gets.c
	$(CCVM) -O -c $(INC) gets.c

clean:
	rm -f ../libc-v22.a libc.tmp gets.o

.PHONY: all clean
