# news: the program /usr/bin/news (news.c of System III with the WEGA changes, the shipped cc and libc.a) and the items of
# /usr/lib/news (items/: the files of the WEGA root; no source in System III, Plexus or 4.4BSD).
#
#   make                       build ./news
#   make install PREFIX=dir    install dir/usr/bin/news (755, stripped) and the items below dir/usr/lib/news (mode 664)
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
CAS = casvw
LD = ldvw
CFLAGS = -O
PREFIX = /
STRIP = strip
# the libc of WEGA 3.1 (libc-v21.a, slibc-v14.a: vw, increment 205)
LIBC = ../../../../old/lib/libc-v21.a
CRT = ../../lib/libc/nonseg/crt
# make shipped: CRT0MODE=1, the start-up file is the one of the system (/lib/crt0.o), copied by the cp of the guest
# ($(RUN): the emulator; empty on WEGA itself)
CRT0MODE =

all: news

news: crt0.o news.o
	$(LD) -e start -o $@ crt0.o news.o $(LIBC)

crt0.s: $(CRT)/crt0.s.in $(CRT)/crt0.list $(CRT)/mkcrt0.sh
	sh $(CRT)/mkcrt0.sh news > $@

crt0.o: crt0.s
	if [ -n "$(CRT0MODE)" ]; then $(RUN) /bin/cp /lib/crt0.o $@; else $(CAS) -u -o $@ crt0.s; fi

news.o: news.c
	$(CC) $(CFLAGS) -c $(INC) news.c

install: news
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin $(PREFIX)/usr/lib/news
	cp news $(PREFIX)/usr/bin/news ; $(STRIP) $(PREFIX)/usr/bin/news ; chmod 755 $(PREFIX)/usr/bin/news
	for f in news $(VARIANT) ; do sh ../../etc/sys.sh $(VARIANT) < items/$$f > $(PREFIX)/usr/lib/news/$$f ; chmod 664 $(PREFIX)/usr/lib/news/$$f ; done

clean:
	rm -f crt0.o news.o crt0.s news

.PHONY: all install clean
