# doscopy: DOS file commands (doscat, dosrm, doscp, dosdir, dosls, dosmkdir,
# dosrmdir, dosformat). Compiled with the WEGA cc, linked with the crt0.o and libc.a
# of the build, stripped by install.
#
#   make                       build the DOS commands
#   make install PREFIX=dir    install below dir (default /)
#   make clean                 remove the objects and the programs

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

CC = cc
# the libc.a and the plain crt0.o of the system (3.21), not those of the root the tools run in
LD = ld
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
CFLAGS = -O -DSHIPPED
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

doscat: doscat.o dosplit.o dosdev.o dosopn.o dosout.o $(CRT0) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) doscat.o dosplit.o dosdev.o dosopn.o dosout.o $(LIBC)

dosrm: dosrm.o dosplit.o dosdev.o dosopn.o dosdel.o $(CRT0) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) dosrm.o dosplit.o dosdev.o dosopn.o dosdel.o $(LIBC)

doscp: doscp.o dosplit.o dosdev.o dosopn.o dosdel.o dosfat.o dosin.o dosout.o $(CRT0) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) doscp.o dosplit.o dosdev.o dosopn.o dosdel.o dosfat.o dosin.o \
	dosout.o $(LIBC)

dosdir: dosdir.o dosplit.o dosdev.o dosopn.o $(CRT0) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) dosdir.o dosplit.o dosdev.o dosopn.o $(LIBC)

dosls: dosls.o dosplit.o dosdev.o dosopn.o $(CRT0) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) dosls.o dosplit.o dosdev.o dosopn.o $(LIBC)

dosmkdir: dosmkdir.o dosplit.o dosdev.o dosopn.o dosin.o dosdel.o dosfat.o $(CRT0) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) dosmkdir.o dosplit.o dosdev.o dosopn.o dosin.o dosdel.o \
	dosfat.o $(LIBC)

dosrmdir: dosrmdir.o dosplit.o dosdev.o dosopn.o dosdel.o $(CRT0) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) dosrmdir.o dosplit.o dosdev.o dosopn.o dosdel.o $(LIBC)

dosformat: dosformat.o dosplit.o $(CRT0) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) dosformat.o dosplit.o $(LIBC)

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
