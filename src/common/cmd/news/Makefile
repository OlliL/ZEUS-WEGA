# news: the program /usr/bin/news (news.c of System III with the WEGA changes) and the items of
# /usr/lib/news (items/: the files of the WEGA root; no source in System III, Plexus or 4.4BSD).
#
#   make                       build ./news
#   make install PREFIX=dir    install dir/usr/bin/news (755, stripped) and the items below dir/usr/lib/news (mode 664)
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
PREFIX = /
STRIP = strip
# the libc of the system
LIBC = /lib/libc.a
CRT0 = /lib/crt0.o

all: news

news: news.o
	$(LD) -e start -o $@ $(CRT0) news.o $(LIBC)

news.o: news.c
	$(CC) $(CFLAGS) -c $(INC) news.c

install: news
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin $(PREFIX)/usr/lib/news
	cp news $(PREFIX)/usr/bin/news ; $(STRIP) $(PREFIX)/usr/bin/news ; chmod 755 $(PREFIX)/usr/bin/news
	for f in news $(VARIANT) ; do sh ../../etc/sys.sh $(VARIANT) < items/$$f > $(PREFIX)/usr/lib/news/$$f ; chmod 664 $(PREFIX)/usr/lib/news/$$f ; done

clean:
	rm -f news.o news

.PHONY: all install clean
