# problems: the trouble reports of WEGA (str(M), strfile(5)): the files of /usr/lib/problems (scrb_date, seqno, strfile: the
# files of the WEGA root; no source in System III, Plexus or 4.4BSD) and str, the input of a report.
# str: no source known (str.c 1.5, getfield.c 1.2, 05/27/84, binaries of Zilog): written from the binary of ZEUS 3.21;
# ccvm, the libc of the system; stripped.
#
#   make                       build the program
#   make install PREFIX=dir    install below dir/usr/bin and dir/usr/lib/problems (the modes of the WEGA root)
#   make clean

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

SHELL = /bin/sh

# the system (-DWEGA, -DZEUS; ../../../Makefile): its name in the texts of str; the object depends on vdef (vdef.sh)
VDEF = -DWEGA

CC = ccvm
CAS = casvw
LD = ldvw
CFLAGS = -O
PREFIX = /
STRIP = strip
LIBC = ../../lib/libc/build/nonseg/libc.a
CRT = ../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o), copied by
# the cp of the guest ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =
OBJS = str.o getfield.o

all: str

str: crt0-str.o $(OBJS) $(LIBC)
	$(LD) -e start -o $@ crt0-str.o $(OBJS) $(LIBC)

crt0-str.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh str > $@

crt0-str.o: crt0-str.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0-str.s; fi

str.o: str.c vdef
	$(CC) $(CFLAGS) $(VDEF) -c $(INC) str.c

getfield.o: getfield.c
	$(CC) $(CFLAGS) -c $(INC) getfield.c

# make shipped links with the library of the guest: nothing to make on the host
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
	rm -f str $(OBJS) crt0-str.s crt0-str.o

.PHONY: all install clean
