# learn: computer aided instruction, that of UNIX V7 (usr/src/cmd/learn) with the messages of Zilog, the action "ok" and the script commands
# #nocleanup and #cleanup; learn.c ... 1.1 of 09/13/83: ld -i -X, not stripped in ZEUS 3.21. The messages stand in messages.h of
# the system: ../../../zeus/cmd/learn (English), ../../../wega/cmd/learn (German); the courses C, editor, files and morefiles are there too.
# lessons: the courses for both systems (eqn, ftuser, macros), as in ZEUS 3.21. Their programs: tee (V7), ftuser/count and ftuser/fetch (07/26/82, their
# text from the binaries). See compare/learn/findings.json.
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

CC = cc
LD = ld
STRIP = strip
CFLAGS = -O
PREFIX = /
# where it goes: ZEUS /usr/lib/learn and /usr/bin, WEGA /z/learn and /z/bin, packages of their own (owner 2026-12-25; src/wega/pkg)
LDIR = $(PREFIX)/`if [ $(VARIANT) = wega ]; then echo z; else echo usr/lib; fi`/learn
BDIR = $(PREFIX)/`if [ $(VARIANT) = wega ]; then echo z; else echo usr; fi`/bin
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
OBJS = copy.o dounit.o learn.o list.o makpipe.o maktee.o mem.o mysys.o selsub.o selunit.o start.o whatnow.o wrapup.o
COURSES = eqn ftuser macros

all: learn learntee count fetch lcount

# linked as cc links (-X)
learn: $(OBJS) $(LIBC)
	$(LD) -X -i -e start -o $@ $(CRT0) $(OBJS) $(LIBC)

$(OBJS): lrnref $(SRCTOP)/$(VARIANT)/cmd/learn/messages.h vdef

learn.o: lrndef

.c.o:
	$(CC) $(CFLAGS) $(VDEF) -c $(MSG) $(INC) $<

learntee: tee.o $(LIBC)
	$(LD) -X -e start -o $@ $(CRT0) tee.o $(LIBC)

count: count.o $(LIBC)
	$(LD) -X -e start -o $@ $(CRT0) count.o $(LIBC)

fetch: fetch.o $(LIBC)
	$(LD) -X -e start -o $@ $(CRT0) fetch.o $(LIBC)

lcount: lcount.o $(LIBC)
	$(LD) -X -e start -o $@ $(CRT0) lcount.o $(LIBC)

tee.o: tee.c
	$(CC) -c $(INC) tee.c

count.o: count.c
	$(CC) -c $(INC) count.c

fetch.o: fetch.c
	$(CC) -c $(INC) fetch.c

lcount.o: lcount.c
	$(CC) $(CFLAGS) -c $(INC) lcount.c

/lib/libc.a:

# play: learn makes its working directory there; the mode is that of ZEUS 3.21, so only root can take a lesson (issue #691)
install: all
	sh ../../../mkdirs.sh $(BDIR) $(LDIR)/play
	cp learn $(BDIR)/learn ; chmod 755 $(BDIR)/learn
	for d in $(COURSES) ; do sh ../../../mkdirs.sh $(LDIR)/$$d ; for n in `ls lessons/$$d` ; do cp lessons/$$d/$$n $(LDIR)/$$d/$$n ; chmod 644 $(LDIR)/$$d/$$n ; done ; done
	if [ $(VARIANT) = wega ]; then for f in L1b L2 ; do sed 's;/usr/lib/learn;/z/learn;' lessons/ftuser/$$f > $(LDIR)/ftuser/$$f ; done ; fi
	cp learntee $(LDIR)/tee ; chmod 755 $(LDIR)/tee
	for f in count fetch ; do cp $$f $(LDIR)/ftuser/$$f ; chmod 755 $(LDIR)/ftuser/$$f ; done
	cp lcount $(LDIR)/lcount ; $(STRIP) $(LDIR)/lcount ; chmod 755 $(LDIR)/lcount
	cd $(LDIR) ; chmod 755 . $(COURSES) ; chmod 777 play

clean:
	rm -f learn learntee count fetch lcount $(OBJS) tee.o count.o fetch.o lcount.o vdef
	rm -rf learn.t tee.t count.t fetch.t

# vdef is made new when the system changes: learn is compiled again with the messages of the other one
vdef: FORCE
	sh ../../../vdef.sh '$(VDEF)'

FORCE:

.PHONY: all install clean FORCE
