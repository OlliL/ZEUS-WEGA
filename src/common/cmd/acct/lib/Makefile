# acct/lib: a.a, the library of the accounting programs (System III acct/lib, its order of FILES) (05/84). cat.c, regex.c and
# regcmp.c are those of libPW, taken from there (acctcom needs them; System III's acct/lib had copies of an older libPW).
SHELL = /bin/sh

# the make rules (.c.o) and $(CC): the cc of the system
# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

CC = cc
AR = ar
CFLAGS = -O
# the sources of libPW
PW = $(SRCTOP)/common/lib/libPW
OBJS = pnpsplit.o copyn.o devtolin.o expand.o lintodev.o namtouid.o tmless.o tmsecs.o uidtonam.o substr.o cat.o regex.o regcmp.o

all: a.a

a.a: $(OBJS)
	rm -f a.a ; $(AR) r a.a $(OBJS)

pnpsplit.o: pnpsplit.c
	$(CC) $(CFLAGS) -I.. -c $(INC) pnpsplit.c

copyn.o: copyn.c
	$(CC) $(CFLAGS) -I.. -c $(INC) copyn.c

devtolin.o: devtolin.c
	$(CC) $(CFLAGS) -I.. -c $(INC) devtolin.c

expand.o: expand.c
	$(CC) $(CFLAGS) -I.. -c $(INC) expand.c

lintodev.o: lintodev.c
	$(CC) $(CFLAGS) -I.. -c $(INC) lintodev.c

namtouid.o: namtouid.c
	$(CC) $(CFLAGS) -I.. -c $(INC) namtouid.c

tmless.o: tmless.c
	$(CC) $(CFLAGS) -I.. -c $(INC) tmless.c

tmsecs.o: tmsecs.c
	$(CC) $(CFLAGS) -I.. -c $(INC) tmsecs.c

uidtonam.o: uidtonam.c
	$(CC) $(CFLAGS) -I.. -c $(INC) uidtonam.c

substr.o: substr.c
	$(CC) $(CFLAGS) -I.. -c $(INC) substr.c

cat.o: $(PW)/cat.c
	$(CC) $(CFLAGS) -c $(INC) $(PW)/cat.c

regex.o: $(PW)/regex.c
	$(CC) $(CFLAGS) -c $(INC) $(PW)/regex.c

regcmp.o: $(PW)/regcmp.c
	$(CC) $(CFLAGS) -c $(INC) $(PW)/regcmp.c

clean:
	rm -f a.a
	rm -f cat.o copyn.o devtolin.o expand.o lintodev.o namtouid.o pnpsplit.o regcmp.o regex.o substr.o tmless.o tmsecs.o uidtonam.o

.PHONY: clean
