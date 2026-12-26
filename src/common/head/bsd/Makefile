# head/bsd: the headers for programs of the network and others that come from BSD (usr/include/bsd), used with -I/usr/include/bsd
# before all others and with -lnet (increment 400). What a header here does not have, the one of the system in ../ has.
#
#   make                       fetches those the kernel has too (../../uts/bsd): net, netinet, and some of sys (not in git)
#   make install PREFIX=dir    install below dir/usr/include/bsd
#   make clean

SHELL = /bin/sh
PREFIX = /
UTS = ../../uts/bsd
KSYS = socket.h ioctl.h uio.h time.h select.h syslog.h socketvar.h protosw.h domain.h mbuf.h
DIRS = . sys arpa net netinet

all: net/if.h

net/if.h: $(UTS)/net/if.h $(UTS)/netinet/in.h $(UTS)/h/ioctl.h $(UTS)/h/socket.h
	test -d net || mkdir net
	test -d netinet || mkdir netinet
	for f in $(KSYS) ; do cp $(UTS)/h/$$f sys/$$f || exit 1 ; done
	cp $(UTS)/netinet/*.h netinet
	cp $(UTS)/net/*.h net

install: all
	for d in $(DIRS) ; do sh ../../../mkdirs.sh $(PREFIX)/usr/include/bsd/$$d ; for f in $$d/*.h ; do cp $$f $(PREFIX)/usr/include/bsd/$$f ; chmod 444 $(PREFIX)/usr/include/bsd/$$f ; done ; done

clean:
	rm -rf net netinet
	cd sys ; rm -f $(KSYS)

.PHONY: all install clean
