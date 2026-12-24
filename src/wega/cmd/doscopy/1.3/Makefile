# doscopy: DOS file commands (doscat, dosrm, doscp, dosdir, dosls, dosmkdir,
# dosrmdir, dosformat). Compiled with the WEGA cc, linked with the crt0.o and libc.a
# of the build, stripped by install.
#
#   make                       build the DOS commands
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects and the programs

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = cc
# the libc.a and the plain crt0.o of the system (3.21), not those of the root the tools run in
LD = ld
LIBC_SYS = ../../../../common/lib/libc/build/nonseg/libc.a
CRT0_SYS = ../../../../common/lib/libc/build/nonseg/crt0.o
CFLAGS = -O
PREFIX = /
STRIP = strip

PROGS = doscat dosrm doscp dosdir dosls dosmkdir dosrmdir dosformat

OBJECTS = dosdev.o dosplit.o dosopn.o dosdel.o dosfat.o dosin.o dosout.o \
          doscat.o dosrm.o doscp.o dosdir.o dosls.o dosmkdir.o \
          dosrmdir.o dosformat.o
I = /usr/include

all: $(PROGS)

.c.o:
	$(CC) $(CFLAGS) -c $(INC) $<

$(OBJECTS): dos.h

doscat: doscat.o dosplit.o dosdev.o dosopn.o dosout.o $(CRT0_SYS) $(LIBC_SYS)
	$(LD) -e start -o $@ $(CRT0_SYS) doscat.o dosplit.o dosdev.o dosopn.o dosout.o $(LIBC_SYS)

dosrm: dosrm.o dosplit.o dosdev.o dosopn.o dosdel.o $(CRT0_SYS) $(LIBC_SYS)
	$(LD) -e start -o $@ $(CRT0_SYS) dosrm.o dosplit.o dosdev.o dosopn.o dosdel.o $(LIBC_SYS)

doscp: doscp.o dosplit.o dosdev.o dosopn.o dosdel.o dosfat.o dosin.o dosout.o $(CRT0_SYS) $(LIBC_SYS)
	$(LD) -e start -o $@ $(CRT0_SYS) doscp.o dosplit.o dosdev.o dosopn.o dosdel.o dosfat.o dosin.o \
	dosout.o $(LIBC_SYS)

dosdir: dosdir.o dosplit.o dosdev.o dosopn.o $(CRT0_SYS) $(LIBC_SYS)
	$(LD) -e start -o $@ $(CRT0_SYS) dosdir.o dosplit.o dosdev.o dosopn.o $(LIBC_SYS)

dosls: dosls.o dosplit.o dosdev.o dosopn.o $(CRT0_SYS) $(LIBC_SYS)
	$(LD) -e start -o $@ $(CRT0_SYS) dosls.o dosplit.o dosdev.o dosopn.o $(LIBC_SYS)

dosmkdir: dosmkdir.o dosplit.o dosdev.o dosopn.o dosin.o dosdel.o dosfat.o $(CRT0_SYS) $(LIBC_SYS)
	$(LD) -e start -o $@ $(CRT0_SYS) dosmkdir.o dosplit.o dosdev.o dosopn.o dosin.o dosdel.o \
	dosfat.o $(LIBC_SYS)

dosrmdir: dosrmdir.o dosplit.o dosdev.o dosopn.o dosdel.o $(CRT0_SYS) $(LIBC_SYS)
	$(LD) -e start -o $@ $(CRT0_SYS) dosrmdir.o dosplit.o dosdev.o dosopn.o dosdel.o $(LIBC_SYS)

dosformat: dosformat.o dosplit.o $(CRT0_SYS) $(LIBC_SYS)
	$(LD) -e start -o $@ $(CRT0_SYS) dosformat.o dosplit.o $(LIBC_SYS)

install: $(PROGS)
	sh ../../../../mkdirs.sh $(PREFIX)/usr/bin
	for p in $(PROGS); do cp $$p $(PREFIX)/usr/bin/$$p; $(STRIP) $(PREFIX)/usr/bin/$$p; done

clean:
	rm -f $(PROGS) $(OBJECTS)

dosdev.o:  dosdev.c
dosplit.o: dosplit.c $I/stdio.h $I/ctype.h
dosopn.o:  dosopn.c
dosdel.o:  dosdel.c
dosfat.o:  dosfat.c
dosin.o:   dosin.c $I/time.h $I/sys/types.h $I/sys/stat.h
dosout.o:  dosout.c
doscat.o:  doscat.c $I/stdio.h $I/sys/types.h $I/sys/stat.h
dosrm.o:   dosrm.c $I/stdio.h $I/sys/types.h $I/sys/stat.h
doscp.o:   doscp.c $I/stdio.h $I/ctype.h $I/sys/types.h $I/sys/stat.h
dosdir.o:  dosdir.c $I/stdio.h $I/sys/types.h $I/sys/stat.h
dosls.o:   dosls.c $I/stdio.h $I/sys/types.h $I/sys/stat.h
dosmkdir.o: dosmkdir.c $I/time.h $I/stdio.h $I/sys/types.h $I/sys/stat.h
dosrmdir.o: dosrmdir.c $I/stdio.h $I/sys/types.h $I/sys/stat.h
dosformat.o: dosformat.c $I/stdio.h $I/sys/types.h $I/sys/stat.h $I/fcntl.h

/lib/libc.a /lib/crt0.o /lib/slibc.a /lib/scrt0.o:

.PHONY: all install clean
