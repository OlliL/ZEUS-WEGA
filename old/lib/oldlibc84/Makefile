# oldlibc84: ../libc-v22.a, the libc of the system (../../../src/common/lib/libc) with the gets of 05/84: a first character '\n'
# (an empty line) returns NULL as the end of the file does. Found in ct (05/21/84), prs, rmchg with rmdel and cdc, admin (05/29/84) of
# ZEUS 3.21; the libc.a of ZEUS 3.21 and the programs of 06/84 (get) have gets.c 2.1 of 09/12/83 (measured: the code of
# all programs of ZEUS 3.21). Every other member is the one of the system: made behind src/common/lib (../../Makefile, libc84) and
# again when the system changes (../../../src/Makefile, install).
#
# ../libc-v27.a: the libc of get, delta, prs, val of the update of ZEUS 3.21 (05/84, increment 288): the libc of the system with these gets
# and, by vw, data and filbuf with the stdio.h before 1.8 of 05/23/84 (_NFILE 20). For ZEUS its tzset does not take daylight from ftime
# (issue #763); WEGA has the ctime of the system.
#
#   make        ../libc-v22.a ../libc-v27.a
#   make clean
SHELL = /bin/sh

# the headers of src, never those of the system that builds (increment 210); SRCTOP: the way to src
SRCTOP = ../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CCVM = ccvm
CC = ccvw
AR = ar
L = $(SRCTOP)/common/lib/libc
SYSLIBC = $(L)/build/nonseg/libc.a

all: ../libc-v22.a ../libc-v27.a

../libc-v22.a: $(SYSLIBC) gets.o
	rm -f $@ libc.tmp
	cp $(SYSLIBC) libc.tmp
	$(AR) r libc.tmp gets.o
	mv libc.tmp $@

../libc-v27.a: $(SYSLIBC) gets.o data.o filbuf.o ctime.o
	rm -f $@ libc.tmp
	cp $(SYSLIBC) libc.tmp
	$(AR) r libc.tmp gets.o data.o filbuf.o ctime.o
	mv libc.tmp $@

data.o: $(L)/common/stdio/data.c
	$(CC) -O -I../../head/wega31 -c $(INC) $(L)/common/stdio/data.c

filbuf.o: $(L)/common/stdio/filbuf.c
	$(CC) -O -I../../head/wega31 -c $(INC) $(L)/common/stdio/filbuf.c

# vdef: the system the libc is built for (-DWEGA, -DZEUS)
# set +e: make of WEGA and ZEUS runs sh -ce, whose -e also ends at the grep in the if
ctime.o: $(SYSLIBC) $(L)/common/gen/ctime.c
	set +e ; if grep ZEUS $(L)/build/nonseg/vdef >/dev/null; then sed '/daylight = tb.dstflag/d' $(L)/common/gen/ctime.c > ctime.c; else cp $(L)/common/gen/ctime.c ctime.c; fi
	$(CC) -O `cat $(L)/build/nonseg/vdef` -c $(INC) ctime.c ; rm -f ctime.c

gets.o: gets.c
	$(CCVM) -O -c $(INC) gets.c

clean:
	rm -f ../libc-v22.a ../libc-v27.a libc.tmp gets.o data.o filbuf.o ctime.o ctime.c

.PHONY: all clean
