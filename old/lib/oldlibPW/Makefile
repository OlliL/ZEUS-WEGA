# oldlibPW: the libraries libPW-vN.a of the time of the old programs, in .. (as ../oldlibc for the libc).
#
# The members are those of ../../../src/common/lib/libPW (its order, its objects) except the modules here, NAME/0_n, in the versions the
# originals hold. Version numbers of the modules are invented.
#
#   libPW-v1.a  the SCCS commands of 01/83 (../../../src/common/cmd/sccs: admin, bdiff, comb, delta, help, prs, rmchg, unget, val;
#               get of 07/83 has the shipped libPW):
#               xalloc 0_1 (System III xalloc.c without its SCCSID: fatal("out of space (ut9)"), the coalesce test of
#               System III in xfree; ccv1); regcmp /usr/bin/regcmp (01/83): regcmp 0_1 (../../../src/common/lib/libPW/regcmp.c by ccv1l, the
#               compiler of lex).
#
#   make        ../libPW-v1.a
#   make clean

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CCV1 = ccv1
CCV1L = ccv1l
AR = ar
PW = ../../../src/common/lib/libPW/build/nonseg

LIBPWv1 = $(PW)/anystr.o $(PW)/bal.o $(PW)/curdir.o fdfopen/0_1.o $(PW)/giveup.o $(PW)/imatch.o $(PW)/index.o \
	$(PW)/lockit.o $(PW)/logname.o $(PW)/move.o $(PW)/patoi.o $(PW)/patol.o regcmp/0_1.o $(PW)/regex.o $(PW)/rename.o \
	$(PW)/repeat.o $(PW)/repl.o $(PW)/satoi.o $(PW)/setsig.o $(PW)/sname.o $(PW)/strend.o $(PW)/substr.o $(PW)/trnslat.o \
	$(PW)/userdir.o $(PW)/username.o $(PW)/verify.o $(PW)/any.o $(PW)/xcreat.o $(PW)/xlink.o $(PW)/xopen.o $(PW)/xpipe.o \
	$(PW)/xunlink.o $(PW)/xwrite.o $(PW)/xmsg.o $(PW)/cat.o $(PW)/dname.o xalloc/0_1.o $(PW)/fatal.o $(PW)/clean.o \
	$(PW)/userexit.o $(PW)/zero.o $(PW)/zeropad.o

all: ../libPW-v1.a

../libPW-v1.a: xalloc/0_1.o regcmp/0_1.o fdfopen/0_1.o
	sh mklib.sh $@ $(AR) $(LIBPWv1)

xalloc/0_1.o: xalloc/0_1.c
	cd xalloc ; $(CCV1) -O -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head 0_1.c

regcmp/0_1.o: ../../../src/common/lib/libPW/regcmp.c
	cd regcmp ; cp ../../../../src/common/lib/libPW/regcmp.c 0_1.c ; $(CCV1L) -O -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head 0_1.c ; rm -f 0_1.c

# fdfopen 0_1: ../../../src/common/lib/libPW/fdfopen.c with the stdio.h of WEGA 3.1 (_NFILE 20; src has ZEUS's, 40: increment 210)
fdfopen/0_1.o: ../../../src/common/lib/libPW/fdfopen.c
	cd fdfopen ; cp ../../../../src/common/lib/libPW/fdfopen.c 0_1.c ; $(CCV1) -O -I../../../head/wega31 -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head 0_1.c ; rm -f 0_1.c

clean:
	rm -f ../libPW-v1.a xalloc/0_1.o regcmp/0_1.o fdfopen/0_1.o

.PHONY: all clean
