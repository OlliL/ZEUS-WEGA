# learn: computer aided instruction, that of UNIX V7 (usr/src/cmd/learn) with the messages of Zilog, the action "ok" and the script commands
# #nocleanup and #cleanup; learn.c ... 1.1 of 09/13/83: ccvm, libc-v12, ld -i -X, not stripped in ZEUS 3.21. The messages stand in messages.h of
# the system: ../../../zeus/cmd/learn (English), ../../../wega/cmd/learn (German); the courses C, editor, files and morefiles are there too.
# lessons: the courses for both systems (eqn, ftuser, macros), as in ZEUS 3.21. Their programs: tee (V7), ftuser/count and ftuser/fetch (07/26/82, their
# text from the binaries): ccv0 without -O, libc-v1, the symbols cut to 8 letters (symcut). See compare/learn/findings.json.
#
#   make                       build learn, learntee, count and fetch
#   make install PREFIX=dir    install dir/usr/bin/learn and below dir/usr/lib/learn (WEGA: dir/z/bin, dir/z/learn)
#   make clean

# the headers of src, never those of the system that builds (increment 210)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head

# the messages of the system (messages.h)
MSG = -I$(SRCTOP)/$(VARIANT)/cmd/learn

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
# where it goes: ZEUS /usr/lib/learn and /usr/bin, WEGA /z/learn and /z/bin, packages of their own (owner 2026-12-25; src/wega/pkg)
LDIR = $(PREFIX)/`if [ $(VARIANT) = wega ]; then echo z; else echo usr/lib; fi`/learn
BDIR = $(PREFIX)/`if [ $(VARIANT) = wega ]; then echo z; else echo usr; fi`/bin
LIBC_V12 = ../../../../old/lib/libc-v12.a
LIBC_V1 = ../../../../old/lib/libc-v1.a
CRT = ../../lib/libc/nonseg/crt
ZMENU = ../zmenu
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o)
CRT0MODE =
OBJS = copy.o dounit.o learn.o list.o makpipe.o maktee.o mem.o mysys.o selsub.o selunit.o start.o whatnow.o wrapup.o
COURSES = eqn ftuser macros

all: learn learntee count fetch

# linked as cc links (-X), with the start-up file as crt0.o (its name is in the symbol table)
learn: crt0-learn.o $(OBJS) $(LIBC_V12)
	[ -d learn.t ] || mkdir learn.t ; cp crt0-learn.o learn.t/crt0.o
	$(LD) -X -i -e start -o $@ learn.t/crt0.o $(OBJS) $(LIBC_V12)
	rm -rf learn.t

$(OBJS): lrnref $(SRCTOP)/$(VARIANT)/cmd/learn/messages.h vdef

learn.o: lrndef

.c.o:
	$(CC) $(CFLAGS) $(VDEF) -c $(MSG) $(INC) $<

learntee: crt0-learntee.o tee.o symcut $(LIBC_V1)
	[ -d tee.t ] || mkdir tee.t ; cp crt0-learntee.o tee.t/crt0.o
	$(LD) -X -e start -o $@ tee.t/crt0.o tee.o $(LIBC_V1)
	rm -rf tee.t
	@if [ -z "$(SHIP)" ]; then $(RUN) ./symcut $@ ; fi

count: crt0-learncount.o count.o symcut $(LIBC_V1)
	[ -d count.t ] || mkdir count.t ; cp crt0-learncount.o count.t/crt0.o
	$(LD) -X -e start -o $@ count.t/crt0.o count.o $(LIBC_V1)
	rm -rf count.t
	@if [ -z "$(SHIP)" ]; then $(RUN) ./symcut $@ ; fi

fetch: crt0-learnfetch.o fetch.o symcut $(LIBC_V1)
	[ -d fetch.t ] || mkdir fetch.t ; cp crt0-learnfetch.o fetch.t/crt0.o
	$(LD) -X -e start -o $@ fetch.t/crt0.o fetch.o $(LIBC_V1)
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

crt0-learn.s crt0-learntee.s crt0-learncount.s crt0-learnfetch.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh `expr $@ : 'crt0-\(.*\).s'` > $@

crt0-learn.o: crt0-learn.s
crt0-learntee.o: crt0-learntee.s
crt0-learncount.o: crt0-learncount.s
crt0-learnfetch.o: crt0-learnfetch.s

crt0-learn.o crt0-learntee.o crt0-learncount.o crt0-learnfetch.o:
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ `echo $@ | sed -e 's/\.o$$/.s/'`; fi

/lib/libc.a:

# play: learn makes its working directory there; the mode is that of ZEUS 3.21, so only root can take a lesson (issue #691)
install: all
	sh ../../../mkdirs.sh $(BDIR) $(LDIR)/play
	cp learn $(BDIR)/learn ; chmod 755 $(BDIR)/learn
	for d in $(COURSES) ; do sh ../../../mkdirs.sh $(LDIR)/$$d ; for n in `ls lessons/$$d` ; do cp lessons/$$d/$$n $(LDIR)/$$d/$$n ; chmod 644 $(LDIR)/$$d/$$n ; done ; done
	if [ $(VARIANT) = wega ]; then for f in L1b L2 ; do sed 's;/usr/lib/learn;/z/learn;' lessons/ftuser/$$f > $(LDIR)/ftuser/$$f ; done ; fi
	cp learntee $(LDIR)/tee ; chmod 755 $(LDIR)/tee
	for f in count fetch ; do cp $$f $(LDIR)/ftuser/$$f ; chmod 755 $(LDIR)/ftuser/$$f ; done
	cd $(LDIR) ; chmod 755 . play $(COURSES)

clean:
	rm -f learn learntee count fetch symcut $(OBJS) tee.o count.o fetch.o vdef crt0-learn.o crt0-learn.s crt0-learntee.o crt0-learntee.s \
		crt0-learncount.o crt0-learncount.s crt0-learnfetch.o crt0-learnfetch.s
	rm -rf learn.t tee.t count.t fetch.t

# vdef is made new when the system changes: learn is compiled again with the messages of the other one
vdef: FORCE
	sh ../../../vdef.sh '$(VDEF)'

FORCE:

.PHONY: all install clean FORCE
