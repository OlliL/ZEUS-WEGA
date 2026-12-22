# cc and scc, the drivers. cc.c is the source of both: scc is cc.c compiled with -DSCC.
#
#   make              build/nonseg/cc, build/seg/scc
#   make install PREFIX=dir
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = ccvw
LD = ldvw
CFLAGS = -O
PREFIX = /
STRIP = strip
LIBC = ../../../../../../old/lib/libc-v8.a
CRT0 = /lib/crt0.o

NONSEG_OBJS = cc.o
SEG_OBJS = cc.o
ALL_TARGETS = build/nonseg/cc build/seg/scc

all: $(ALL_TARGETS)

build/nonseg/cc: FORCE
	cd build/nonseg    ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile cc

build/seg/scc: FORCE
	cd build/seg   ; $(MAKE) SRCTOP=../../$(SRCTOP) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile scc CFLAGS="$(CFLAGS) -DSCC"

clean:
	for d in $(ALL_TARGETS) ; do\
		dir=`expr $$d : '\(.*\)/[^/]*'`;\
		FILES="$$dir/cc $$dir/scc";\
		for f in $(NONSEG_OBJS) $(SEG_OBJS); do FILES="$$FILES $$dir/$$f"; done;\
		rm -f $$FILES;\
	done

install: $(ALL_TARGETS)
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp build/nonseg/cc $(PREFIX)/bin/cc
	$(STRIP) $(PREFIX)/bin/cc
	cp build/seg/scc   $(PREFIX)/bin/scc
	$(STRIP) $(PREFIX)/bin/scc

##################
# bin targets
##################

cc: $(NONSEG_OBJS)
	$(LD) -e start -o $@ $(CRT0) $(NONSEG_OBJS) $(LIBC)

scc: $(SEG_OBJS)
	$(LD) -e start -o $@ $(CRT0) $(SEG_OBJS)    $(LIBC)

###################
# obj targets
###################

cc.o: ../../cc.c
	$(CC) $(CFLAGS) -c $(INC) ../../cc.c

FORCE:

.PHONY: all install clean
