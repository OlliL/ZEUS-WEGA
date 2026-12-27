# csh: /bin/csh from Plexus' cmd/plx/csh (the Berkeley csh of 2.7BSD) as ZEUS 3.21 has it (SCCS lines 05/27/84):
# variables from the environment, cshprofile before .cshrc, script type by its first line (#!), echo with escapes and -n,
# time -v, unsetenv, if( and while(, the ESC-B builtin; a limit for the environment (setenv);
# printf.c is the small printf of ls. -DSYS3 (no TELL, BUFSIZ 512),
# separate I and D (-i), the files in alphabetical order (cc *.o).
#
#   make              build ./csh
#   make install PREFIX=dir
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = cc
LD = ld
CFLAGS = -O -DSHIPPED
DEFS = -DSYS3
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o

OBJECTS = alloc.o getpwent.o getpwnam.o getpwuid.o printf.o sh.o sh.dol.o sh.err.o sh.exec.o sh.exp.o sh.func.o \
	sh.glob.o sh.hist.o sh.init.o sh.lex.o sh.misc.o sh.parse.o sh.print.o sh.sem.o sh.set.o sh.wait.o

all: csh

csh: $(OBJECTS) $(LIBC)
	$(LD) -i -e start -o $@ $(CRT0) $(OBJECTS) $(LIBC)

$(OBJECTS): sh.h sh.local.h

.c.o:
	$(CC) $(CFLAGS) $(DEFS) -c $(INC) $<

install: csh
	sh ../../../mkdirs.sh $(PREFIX)/bin
	cp csh $(PREFIX)/bin/csh
	$(STRIP) $(PREFIX)/bin/csh

clean:
	rm -f alloc.o getpwent.o getpwnam.o getpwuid.o printf.o sh.dol.o sh.err.o sh.exec.o sh.exp.o sh.func.o sh.glob.o sh.hist.o sh.init.o sh.lex.o sh.misc.o sh.o sh.parse.o sh.print.o sh.sem.o sh.set.o sh.wait.o csh

.PHONY: all install clean

# the library of /lib is not made here
/lib/libc.a:
