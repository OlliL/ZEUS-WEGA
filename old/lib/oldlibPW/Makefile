# oldlibPW: the libraries libPW-vN.a of the time of the old programs, in .. (as ../oldlibc for the libc).
#
# The members are the sources of ../../../src/common/lib/libPW (its order) by ccv1, the compiler of the libPW of WEGA 3.1 (that of ZEUS 3.21,
# in src, is of 05/26/84, ccvl; increment 210), except the modules here, NAME/0_n, in the versions the originals hold. Version numbers
# of the modules are invented. cat 0_1, regex 0_1, repl 0_1: those of WEGA 3.1 (Library.SC 07/22/83).
#
#   libPW-v1.a  the SCCS commands of 01/83 (../../../src/common/cmd/sccs: admin, bdiff, comb, delta, help, prs, rmchg, unget, val;
#               get of 07/83 has libPW-v2.a):
#               xalloc 0_1 (System III xalloc.c without its SCCSID: fatal("out of space (ut9)"), the coalesce test of
#               System III in xfree; ccv1); regcmp /usr/bin/regcmp (01/83): regcmp 0_1 (../../../src/common/lib/libPW/regcmp.c by ccv1l, the
#               compiler of lex).
#   libPW-v2.a  the libPW of WEGA 3.1: get, what (../../../src/common/cmd/sccs), logname
#
#   make        ../libPW-v1.a ../libPW-v2.a
#   make clean
SHELL = /bin/sh

# the headers of src, never those of the system that builds (increment 210): those of WEGA (the old versions are of its time),
# then the common ones, behind the -I of a rule (old/head only where the bytes need them); SRCTOP: the way to src from the
# directory make runs in (a make in a build directory gets it from its caller)
SRCTOP = ../../../src
INC = -I$(SRCTOP)/wega/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CCV1 = ccv1
CCV1L = ccv1l
AR = ar
PW = build
PWSRC = ../../../src/common/lib/libPW

# the modules that have the source of ../../../src/common/lib/libPW in both libraries, and those only in v2
MODS = anystr bal curdir giveup imatch index lockit logname move patoi patol rename repeat satoi setsig sname strend substr \
	trnslat userdir username verify any xcreat xlink xopen xpipe xunlink xwrite xmsg dname fatal clean userexit zero zeropad \
	regcmp xalloc

LIBPWv1 = $(PW)/anystr.o $(PW)/bal.o $(PW)/curdir.o fdfopen/0_1.o $(PW)/giveup.o $(PW)/imatch.o $(PW)/index.o $(PW)/lockit.o \
	$(PW)/logname.o $(PW)/move.o $(PW)/patoi.o $(PW)/patol.o regcmp/0_1.o regex/0_1.o $(PW)/rename.o $(PW)/repeat.o repl/0_1.o \
	$(PW)/satoi.o $(PW)/setsig.o $(PW)/sname.o $(PW)/strend.o $(PW)/substr.o $(PW)/trnslat.o $(PW)/userdir.o $(PW)/username.o \
	$(PW)/verify.o $(PW)/any.o $(PW)/xcreat.o $(PW)/xlink.o $(PW)/xopen.o $(PW)/xpipe.o $(PW)/xunlink.o $(PW)/xwrite.o \
	$(PW)/xmsg.o cat/0_1.o $(PW)/dname.o xalloc/0_1.o $(PW)/fatal.o $(PW)/clean.o $(PW)/userexit.o $(PW)/zero.o $(PW)/zeropad.o

LIBPWv2 = $(PW)/anystr.o $(PW)/bal.o $(PW)/curdir.o fdfopen/0_1.o $(PW)/giveup.o $(PW)/imatch.o $(PW)/index.o $(PW)/lockit.o \
	$(PW)/logname.o $(PW)/move.o $(PW)/patoi.o $(PW)/patol.o $(PW)/regcmp.o regex/0_1.o $(PW)/rename.o $(PW)/repeat.o repl/0_1.o \
	$(PW)/satoi.o $(PW)/setsig.o $(PW)/sname.o $(PW)/strend.o $(PW)/substr.o $(PW)/trnslat.o $(PW)/userdir.o $(PW)/username.o \
	$(PW)/verify.o $(PW)/any.o $(PW)/xcreat.o $(PW)/xlink.o $(PW)/xopen.o $(PW)/xpipe.o $(PW)/xunlink.o $(PW)/xwrite.o \
	$(PW)/xmsg.o cat/0_1.o $(PW)/dname.o $(PW)/xalloc.o $(PW)/fatal.o $(PW)/clean.o $(PW)/userexit.o $(PW)/zero.o $(PW)/zeropad.o

all: ../libPW-v1.a ../libPW-v2.a

../libPW-v1.a: build/xalloc.o xalloc/0_1.o regcmp/0_1.o fdfopen/0_1.o cat/0_1.o regex/0_1.o repl/0_1.o
	sh mklib.sh $@ $(AR) $(LIBPWv1)

../libPW-v2.a: build/xalloc.o fdfopen/0_1.o cat/0_1.o regex/0_1.o repl/0_1.o
	sh mklib.sh $@ $(AR) $(LIBPWv2)

# build stands in git (.keep): make of WEGA and ZEUS reads the directory of a target before its rule, "Directory build/: Cannot open" without it
build/xalloc.o: Makefile
	test -d build || mkdir build
	for f in $(MODS) ; do (cd build ; cp ../$(PWSRC)/$$f.c . && $(CCV1) -O -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head $$f.c && rm -f $$f.c) || exit 1 ; done

cat/0_1.o: cat/0_1.c
	cd cat ; $(CCV1) -O -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head 0_1.c

regex/0_1.o: regex/0_1.c
	cd regex ; $(CCV1) -O -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head 0_1.c

repl/0_1.o: repl/0_1.c
	cd repl ; $(CCV1) -O -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head 0_1.c

xalloc/0_1.o: xalloc/0_1.c
	cd xalloc ; $(CCV1) -O -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head 0_1.c

regcmp/0_1.o: ../../../src/common/lib/libPW/regcmp.c
	cd regcmp ; cp ../../../../src/common/lib/libPW/regcmp.c 0_1.c ; $(CCV1L) -O -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head 0_1.c ; rm -f 0_1.c

# fdfopen 0_1: ../../../src/common/lib/libPW/fdfopen.c with the stdio.h of WEGA 3.1 (_NFILE 20; src has ZEUS's, 40: increment 210)
fdfopen/0_1.o: ../../../src/common/lib/libPW/fdfopen.c
	cd fdfopen ; cp ../../../../src/common/lib/libPW/fdfopen.c 0_1.c ; $(CCV1) -O -I../../../head/wega31 -c -I../$(SRCTOP)/wega/head -I../$(SRCTOP)/common/head 0_1.c ; rm -f 0_1.c

clean:
	rm -f ../libPW-v1.a ../libPW-v2.a xalloc/0_1.o regcmp/0_1.o fdfopen/0_1.o cat/0_1.o regex/0_1.o repl/0_1.o
	for f in $(MODS) ; do rm -f build/$$f.o build/$$f.c ; done

.PHONY: all clean
