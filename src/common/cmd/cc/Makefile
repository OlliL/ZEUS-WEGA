# cc, the driver; scc is the same program under another name (Zilog's driver.c 1.4 of ZEUS 3.21, increment 210): built by
# ccvw (the static variables without a value stand in the data: ccvz, ccvl, ccv1 differ) with libc-v15.
#
#   make              build/nonseg/cc
#   make install PREFIX=dir
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)
# the system: WEGA has no -F (no floating point processor); the object depends on vdef (vdef.sh)
VDEF = -DWEGA

SHELL = /bin/sh

CC = ccvw
LD = ldvw
CFLAGS = -O
PREFIX = /
STRIP = strip
LIBC = ../../../../../../old/lib/libc-v15.a
CRT0 = /lib/crt0.o

NONSEG_OBJS = cc.o
ALL_TARGETS = build/nonseg/cc

all: $(ALL_TARGETS)

build/nonseg/cc: FORCE
	cd build/nonseg    ; $(MAKE) SRCTOP=../../$(SRCTOP) VDEF=$(VDEF) $(MAKEARGS) MAKEARGS=$(MAKEARGS) -f ../../Makefile cc

clean:
	for d in $(ALL_TARGETS) ; do\
		dir=`expr $$d : '\(.*\)/[^/]*'`;\
		FILES="$$dir/cc $$dir/vdef";\
		for f in $(NONSEG_OBJS); do FILES="$$FILES $$dir/$$f"; done;\
		rm -f $$FILES;\
	done

install: $(ALL_TARGETS)
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp build/nonseg/cc $(PREFIX)/bin/cc
	$(STRIP) $(PREFIX)/bin/cc
	cp $(PREFIX)/bin/cc $(PREFIX)/bin/scc

##################
# bin targets
##################

cc: $(NONSEG_OBJS)
	$(LD) -e start -o $@ $(CRT0) $(NONSEG_OBJS) $(LIBC)

###################
# obj targets
###################

cc.o: ../../cc.c vdef
	$(CC) $(CFLAGS) $(VDEF) -c $(INC) ../../cc.c

vdef: FORCE
	sh $(SRCTOP)/vdef.sh '$(VDEF)'

FORCE:

.PHONY: all install clean
