# uucp: what only WEGA has beside the uucp of ZEUS 3.21 (../../../common/cmd/uucp): uusend (the uusend.c of 2.11BSD, RECOVER, with
# the changes of WEGA, see the file), uusetty (setty.c, D. Gierth 02/22/89; written from the binary, which is not stripped, with
# the uucpbsd.h (its uucp.h; the name is taken in common) and uucpdefs.h of the BSD uucp WEGA had) and the files L-cmds (the commands uuxqt may run: the list of WEGA's
# L-cmd under the name ZEUS's uuxqt reads) and SQFILE; built by the shipped cc with /lib/libc.a
#
#   make install PREFIX=dir    install below dir/ (the modes of the WEGA root)

# the headers of src, never those of the system that builds (increment 210): -I of the system, then the common ones,
# behind the -I of a rule (old headers); SRCTOP: the way to src from the directory make runs in (a make in a build
# directory gets it from its caller)
VARIANT = wega
SRCTOP = ../../..
INC = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
CPPFLAGS = $(INC)

PREFIX = /
CC = ccvw
CFLAGS = -O
STRIP = strip

all: uusend uusetty

uusend: uusend.o
	$(CC) -o uusend $(INC) uusend.o

uusend.o: uusend.c
	$(CC) $(CFLAGS) -c $(INC) uusend.c

uusetty: setty.o
	$(CC) -o uusetty $(INC) setty.o

setty.o: setty.c uucpbsd.h uucpdefs.h
	$(CC) $(CFLAGS) -c $(INC) setty.c

install: uusend uusetty
	sh ../../../mkdirs.sh $(PREFIX)/bin $(PREFIX)/usr/lib/uucp
	cp uusend $(PREFIX)/bin/uusend ; $(STRIP) $(PREFIX)/bin/uusend ; chmod 555 $(PREFIX)/bin/uusend
	cp uusetty $(PREFIX)/usr/lib/uucp/uusetty ; chmod 554 $(PREFIX)/usr/lib/uucp/uusetty
	rm -f $(PREFIX)/usr/lib/uucp/L-cmds ; cp L-cmds $(PREFIX)/usr/lib/uucp/L-cmds ; chmod 400 $(PREFIX)/usr/lib/uucp/L-cmds
	rm -f $(PREFIX)/usr/lib/uucp/SQFILE ; cp SQFILE $(PREFIX)/usr/lib/uucp/SQFILE ; chmod 440 $(PREFIX)/usr/lib/uucp/SQFILE

clean:
	rm -f uusend uusetty uusend.o setty.o

.PHONY: all install clean
