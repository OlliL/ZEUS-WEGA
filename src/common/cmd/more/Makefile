# more (link page): /bin/more, Plexus' more (Berkeley more 4.1) as WEGA changed
# it (built without -DSYS3: the sgtty branch with TIOCSETP; its own SCCS stamps; setret/longret for setjmp/longjmp; stderr
# reopened for reading; printf through xprintf; a fifo shows no percentage; execute by execl; the WEGA magic numbers);
# whoami.h of Plexus. more.c 1.15 and regex.c 1.1 of 05/28/84 (ZEUS 3.21): ccvm, regex.c by ccv1m; the libc of the system. Byte-identical.
# The help text of more (/usr/lib/more.help): more.mk of Plexus copies it; the file is the one of the WEGA root.
#
#   make                       build ./more
#   make install PREFIX=dir    install more and its link page below dir/bin, more.help below dir/usr/lib (the modes of
#                              the WEGA root)

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CCVM = ccvm
CCV1M = ccv1m
CFLAGS = -O -I.
CAS = casvw
LD = ldvw
STRIP = strip
PREFIX = /
LIBC = ../../lib/libc/build/nonseg/libc.a
TERMLIB = ../../lib/libtermlib/build/nonseg/libtermlib.a
CRT = ../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o, /lib/scrt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =

all: more

more: crt0.o more.o regex.o $(TERMLIB) $(LIBC)
	$(LD) -e start -o $@ crt0.o more.o regex.o $(TERMLIB) $(LIBC)

crt0.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh more > $@

crt0.o: crt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0.s; fi

more.o: more.c whoami.h
	$(CCVM) $(CFLAGS) -c $(INC) more.c

regex.o: regex.c
	$(CCV1M) $(CFLAGS) -c $(INC) regex.c

install: more
	sh ../../../mkdirs.sh $(PREFIX)/bin $(PREFIX)/usr/lib
	rm -f $(PREFIX)/bin/more $(PREFIX)/bin/page
	cp more $(PREFIX)/bin/more ; $(STRIP) $(PREFIX)/bin/more ; ln $(PREFIX)/bin/more $(PREFIX)/bin/page
	rm -f $(PREFIX)/usr/lib/more.help ; sh ../../etc/sys.sh $(VARIANT) < more.help > $(PREFIX)/usr/lib/more.help ; chmod 444 $(PREFIX)/usr/lib/more.help

clean:
	rm -f crt0.o more.o regex.o crt0.s more

.PHONY: all install clean

/lib/libc.a /usr/lib/libtermlib.a:
