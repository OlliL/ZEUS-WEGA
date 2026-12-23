# acct/lib: a.a, the library of the accounting programs of 01/83 (System III acct/lib, its order of FILES); the compiler
# of each module measured in the originals (acctmerg, acctprc1, acctcms): copyn, tmless, tmsecs ccv0, expand, pnpsplit,
# uidtonam ccv1j (the compiler of 01/04/83); the others are in no program of 01/83 (ccv1j). a1.a: the library of acctcon1 (03/83), every module by ccv1l
# (measured: copyn, lintodev, namtouid, tmless, tmsecs, pnpsplit2); pnpsplit2.c is WEGA's pnpsplit of 03/83 (it reads
# /usr/lib/acct/holidays), drafted from acctcon1. cat.c, regex.c, regcmp.c, substr.c are WEGA's of libPW (the Z8000 forms with
# _cat and _zregex; System III's acct/lib had copies of the older libPW), regex.c as of 01/83 with two debug printf in
# _zregex (measured in acctcom of 01/83, which links a1.a; no other accounting program links them)

# the make rules (.c.o) and $(CC): the shipped cc of WEGA 3.1 (vw, increment 205)
# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = ccvw
CCV1 = ccv1
CCVM = ccvm
AR = ar
CFLAGS = -O
OBJS = pnpsplit.o copyn.o devtolin.o expand.o lintodev.o namtouid.o tmless.o tmsecs.o uidtonam.o substr.o cat.o regex.o regcmp.o

all: a.a

a.a: $(OBJS)
	rm -f a.a ; $(AR) r a.a $(OBJS)

pnpsplit.o: pnpsplit.c
	$(CCVM) $(CFLAGS) -I.. -c $(INC) pnpsplit.c

copyn.o: copyn.c
	$(CCVM) $(CFLAGS) -I.. -c $(INC) copyn.c

devtolin.o: devtolin.c
	$(CCVM) $(CFLAGS) -I.. -c $(INC) devtolin.c

expand.o: expand.c
	$(CCVM) $(CFLAGS) -I.. -c $(INC) expand.c

lintodev.o: lintodev.c
	$(CCVM) $(CFLAGS) -I.. -c $(INC) lintodev.c

namtouid.o: namtouid.c
	$(CCVM) $(CFLAGS) -I.. -c $(INC) namtouid.c

tmless.o: tmless.c
	$(CCVM) $(CFLAGS) -I.. -c $(INC) tmless.c

tmsecs.o: tmsecs.c
	$(CCVM) $(CFLAGS) -I.. -c $(INC) tmsecs.c

uidtonam.o: uidtonam.c
	$(CCVM) $(CFLAGS) -I.. -c $(INC) uidtonam.c

substr.o: substr.c
	$(CCVM) $(CFLAGS) -I.. -c $(INC) substr.c

cat.o: cat.c
	$(CCV1) $(CFLAGS) -I.. -c $(INC) cat.c

regex.o: regex.c
	$(CCV1) $(CFLAGS) -I.. -c $(INC) regex.c

regcmp.o: regcmp.c
	$(CCVM) $(CFLAGS) -I.. -c $(INC) regcmp.c

clean:
	rm -f a.a
	rm -f cat.o copyn.o devtolin.o expand.o lintodev.o namtouid.o pnpsplit.o regcmp.o regex.o substr.o tmless.o tmsecs.o uidtonam.o

.PHONY: clean
