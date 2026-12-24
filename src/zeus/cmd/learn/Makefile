# learn: computer aided instruction, that of UNIX V7 (usr/src/cmd/learn) with the messages of Zilog, the action "ok" and the script commands
# #nocleanup and #cleanup; learn.c ... 1.1 of 09/13/83: ccvm, libc-v12, ld -i -X, not stripped in ZEUS 3.21. lessons: the courses (C, editor,
# eqn, files, ftuser, macros, morefiles) as in the root of ZEUS 3.21. Their programs: tee (V7), ftuser/count and ftuser/fetch (07/26/82, their
# text from the binaries): ccv0 without -O, libc-v1, the symbols cut to 8 letters (symcut). See compare/learn/findings.json.
#
#   make                       build learn, learntee, count and fetch
#   make install PREFIX=dir    install dir/usr/bin/learn and below dir/usr/lib/learn
#   make clean

# the headers of src, never those of the system that builds (increment 210)
VARIANT = zeus
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head

SHELL = /bin/sh

CC = ccvm
CCV0 = ccv0
CAS = casvw
LD = ldvw
CFLAGS = -O
# the symbol order of the PLZ assembler (the old cas)
PLZ = -:a-H
SHIP =
PREFIX = /
LIBC = ../../../../old/lib/libc-v12.a
LIBC1 = ../../../../old/lib/libc-v1.a
CRT = ../../../common/lib/libc/nonseg/crt
ZMENU = ../../../common/cmd/zmenu
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o)
CRT0MODE =
OBJS = copy.o dounit.o learn.o list.o makpipe.o maktee.o mem.o mysys.o selsub.o selunit.o start.o whatnow.o wrapup.o
COURSES = C editor eqn files ftuser macros morefiles

all: learn learntee count fetch getline.o getnum.o

# linked as cc links (-X), with the start-up file as crt0.o (its name is in the symbol table)
learn: crt0-learn.o $(OBJS) $(LIBC)
	[ -d learn.t ] || mkdir learn.t ; cp crt0-learn.o learn.t/crt0.o
	$(LD) -X -i -e start -o $@ learn.t/crt0.o $(OBJS) $(LIBC)
	rm -rf learn.t

$(OBJS): lrnref

learn.o: lrndef

.c.o:
	$(CC) $(CFLAGS) -c $(INC) $<

learntee: crt0-learntee.o tee.o symcut $(LIBC1)
	[ -d tee.t ] || mkdir tee.t ; cp crt0-learntee.o tee.t/crt0.o
	$(LD) -X -e start -o $@ tee.t/crt0.o tee.o $(LIBC1)
	rm -rf tee.t
	@if [ -z "$(SHIP)" ]; then $(RUN) ./symcut $@ ; fi

count: crt0-learncount.o count.o symcut $(LIBC1)
	[ -d count.t ] || mkdir count.t ; cp crt0-learncount.o count.t/crt0.o
	$(LD) -X -e start -o $@ count.t/crt0.o count.o $(LIBC1)
	rm -rf count.t
	@if [ -z "$(SHIP)" ]; then $(RUN) ./symcut $@ ; fi

fetch: crt0-learnfetch.o fetch.o symcut $(LIBC1)
	[ -d fetch.t ] || mkdir fetch.t ; cp crt0-learnfetch.o fetch.t/crt0.o
	$(LD) -X -e start -o $@ fetch.t/crt0.o fetch.o $(LIBC1)
	rm -rf fetch.t
	@if [ -z "$(SHIP)" ]; then $(RUN) ./symcut $@ ; fi

tee.o: tee.c
	$(CCV0) $(PLZ) -c $(INC) tee.c

count.o: count.c
	$(CCV0) $(PLZ) -c $(INC) count.c

fetch.o: fetch.c
	$(CCV0) $(PLZ) -c $(INC) fetch.c

symcut: $(ZMENU)/symcut.c
	$(CC) -O -o $@ $(INC) $(ZMENU)/symcut.c

# the objects of the course C are those of a PDP-11 in ZEUS 3.21 (issue #681); the shipped build compiles them
getline.o: lessons/C/getline.c
	if [ -n "$(SHIP)" ]; then $(CC) -O -c $(INC) lessons/C/getline.c ; else cp pdp11/getline $@ ; fi

getnum.o: lessons/C/getnum.c
	if [ -n "$(SHIP)" ]; then $(CC) -O -c $(INC) lessons/C/getnum.c ; else cp pdp11/getnum $@ ; fi

crt0-learn.s crt0-learntee.s crt0-learncount.s crt0-learnfetch.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh `expr $@ : 'crt0-\(.*\).s'` > $@

crt0-learn.o: crt0-learn.s
crt0-learntee.o: crt0-learntee.s
crt0-learncount.o: crt0-learncount.s
crt0-learnfetch.o: crt0-learnfetch.s

crt0-learn.o crt0-learntee.o crt0-learncount.o crt0-learnfetch.o:
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ `echo $@ | sed -e 's/\.o$$/.s/'`; fi

/lib/libc.a:

# play: learn makes its working directory there, so everybody may write (README of V7)
install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin $(PREFIX)/usr/lib/learn/play
	cp learn $(PREFIX)/usr/bin/learn ; chmod 755 $(PREFIX)/usr/bin/learn
	for d in $(COURSES) ; do sh ../../../mkdirs.sh $(PREFIX)/usr/lib/learn/$$d ; cp lessons/$$d/* $(PREFIX)/usr/lib/learn/$$d ; chmod 644 $(PREFIX)/usr/lib/learn/$$d/* ; done
	for f in Linfo Xinfo ; do cp lessons/$$f $(PREFIX)/usr/lib/learn/$$f ; chmod 644 $(PREFIX)/usr/lib/learn/$$f ; done
	for f in getline.o getnum.o ; do cp $$f $(PREFIX)/usr/lib/learn/C/$$f ; chmod 644 $(PREFIX)/usr/lib/learn/C/$$f ; done
	cp learntee $(PREFIX)/usr/lib/learn/tee ; chmod 755 $(PREFIX)/usr/lib/learn/tee
	for f in count fetch ; do cp $$f $(PREFIX)/usr/lib/learn/ftuser/$$f ; chmod 755 $(PREFIX)/usr/lib/learn/ftuser/$$f ; done
	chmod 777 $(PREFIX)/usr/lib/learn/play

clean:
	rm -f learn learntee count fetch symcut $(OBJS) tee.o count.o fetch.o getline.o getnum.o crt0-learn*.o crt0-learn*.s
	rm -rf learn.t tee.t count.t fetch.t

.PHONY: all install clean
