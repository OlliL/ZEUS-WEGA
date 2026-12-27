# problems: the trouble reports of WEGA (str(M), strfile(5)): the files of /usr/lib/problems (scrb_date, seqno, strfile: the
# files of the WEGA root; no source in System III, Plexus or 4.4BSD) and str, the input of a report.
# str: no source known (str.c 1.5, getfield.c 1.2, 05/27/84, binaries of Zilog): written from the binary of ZEUS 3.21; stripped.
#
#   make                       build the program
#   make install PREFIX=dir    install below dir/usr/bin and dir/usr/lib/problems (the modes of the WEGA root)
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule; SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

# the system (-DWEGA, -DZEUS; ../../../Makefile): its name in the texts of str; the object depends on vdef (vdef.sh)
VDEF = -DWEGA

CC = cc
LD = ld
CFLAGS = -O -DSHIPPED
PREFIX = /
STRIP = strip
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o
OBJS = str.o getfield.o

all: str

str: $(OBJS) $(LIBC)
	$(LD) -e start -o $@ $(CRT0) $(OBJS) $(LIBC)

str.o: str.c vdef
	$(CC) $(CFLAGS) $(VDEF) -c $(INC) str.c

getfield.o: getfield.c
	$(CC) $(CFLAGS) -c $(INC) getfield.c

/lib/libc.a:

vdef: FORCE
	sh ../../../vdef.sh '$(VDEF)'

FORCE:

install: str
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin
	rm -f $(PREFIX)/usr/bin/str ; cp str $(PREFIX)/usr/bin/str ; $(STRIP) $(PREFIX)/usr/bin/str ; chmod 751 $(PREFIX)/usr/bin/str
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib/problems
	cp scrb_date $(PREFIX)/usr/lib/problems/scrb_date ; chmod 644 $(PREFIX)/usr/lib/problems/scrb_date
	cp seqno $(PREFIX)/usr/lib/problems/seqno ; chmod 666 $(PREFIX)/usr/lib/problems/seqno
	cp strfile $(PREFIX)/usr/lib/problems/strfile ; chmod 666 $(PREFIX)/usr/lib/problems/strfile

clean:
	rm -f str $(OBJS)

.PHONY: all install clean
