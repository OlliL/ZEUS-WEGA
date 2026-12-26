# cmd/net: the programs of the network (increment 400), of 2.11BSD, patch level 500; what is changed for the Z8000 stands under
# #ifdef Z8000. They want a kernel with the network (uts/inet), the library ../../lib/libnet and the headers ../../head/bsd.
#
#   /usr/bin       telnet, ftp, netstat, ping (ping with the rights of root)
#   /etc           ifconfig, route, slattach, arp
#   /usr/lib/net   inetd, telnetd, ftpd: the servers
#   /usr/man       their pages; section 8 of BSD is M here
#
# Segmented are those that look into the kernel or deal with its addresses, the others have code and data apart (-i).
#
#   make install PREFIX=dir    install below dir/
#   make clean

VARIANT = wega
VDEF = -DWEGA
SRCTOP = ../../..
# from the directory of a program
INC = -DZ8000 -DINET $(VDEF) -I../../../head/bsd -I../$(SRCTOP)/$(VARIANT)/head -I../$(SRCTOP)/common/head
LIBD = ../../lib/libnet
# the preprocessor with more room; the library makes it
NETCPP = $(LIBD)/netcpp

MAN1 = telnet ftp netstat
MANM = arp ftpd ifconfig inetd ping route slattach telnetd
# makewhatis wants one word behind the chapter and the name without a font
MANSED = -e '/^\.TH/s/ *"[^"]*"$$/ UCB/' -e 's/^\\fB\([a-z]*\)\\fP \\-/\1 \\-/'
MAN5 = hosts networks protocols services

SHELL = /bin/sh
RUN = wrun
# the compilers of 3.21
CC = ccvz
SCC = sccvz
YACC = yacc
STRIP = strip
PREFIX = /
CFLAGS = -O $(SHIP)
SHIP =
LIB = $(LIBD)/build/$(BUILDDIR)nonseg/libnet.a
SLIB = $(LIBD)/build/$(BUILDDIR)seg/slibnet.a
BUILDDIR =

FTPO = ftp/cmds.o ftp/cmdtab.o ftp/ftp.o ftp/glob.o ftp/main.o ftp/ruserpass.o ftp/domacro.o
FTPDO = ftpd/ftpd.o ftpd/ftpcmd.o ftpd/glob.o ftpd/logwtmp.o ftpd/popen.o ftpd/vers.o
NETSO = netstat/if.o netstat/inet.o netstat/main.o netstat/mbuf.o netstat/route.o
NONSEG = $(FTPO) $(FTPDO) inetd/inetd.o ping/ping.o telnet/telnet.o telnetd/telnetd.o
SEG = $(NETSO) arp/arp.o ifconfig/ifconfig.o route/route.o slattach/slattach.o

PROGS = telnet/telnet ftp/ftp netstat/netstat ping/ping ifconfig/ifconfig route/route slattach/slattach arp/arp inetd/inetd \
	telnetd/telnetd ftpd/ftpd

# one after the other, whatever -j says: the library makes the headers and netcpp
all:
	$(MAKE) $(NETCPP) $(LIB) $(SLIB)
	$(MAKE) $(MAKEARGS) progs

progs: $(PROGS)

$(NETCPP):
	cd $(LIBD) ; $(MAKE) netcpp VARIANT=$(VARIANT) CC=$(CC)

$(LIB) $(SLIB):
	cd $(LIBD) ; $(MAKE) $(MAKEARGS) VARIANT=$(VARIANT) CC=$(CC) SCC=$(SCC) BUILDDIR=$(BUILDDIR) SHIP=$(SHIP)

telnet/telnet: telnet/telnet.o $(LIB)
	$(CC) -i -o $@ telnet/telnet.o $(LIB)

ftp/ftp: $(FTPO) $(LIB)
	$(CC) -i -o $@ $(FTPO) $(LIB)

ping/ping: ping/ping.o $(LIB)
	$(CC) -i -o $@ ping/ping.o $(LIB)

inetd/inetd: inetd/inetd.o $(LIB)
	$(CC) -i -o $@ inetd/inetd.o $(LIB)

telnetd/telnetd: telnetd/telnetd.o $(LIB)
	$(CC) -i -o $@ telnetd/telnetd.o $(LIB)

ftpd/ftpd: $(FTPDO) $(LIB)
	$(CC) -i -o $@ $(FTPDO) $(LIB)

netstat/netstat: $(NETSO) $(SLIB)
	$(SCC) -o $@ $(NETSO) $(SLIB)

arp/arp: arp/arp.o $(SLIB)
	$(SCC) -o $@ arp/arp.o $(SLIB)

ifconfig/ifconfig: ifconfig/ifconfig.o $(SLIB)
	$(SCC) -o $@ ifconfig/ifconfig.o $(SLIB)

route/route: route/route.o $(SLIB)
	$(SCC) -o $@ route/route.o $(SLIB)

slattach/slattach: slattach/slattach.o $(SLIB)
	$(SCC) -o $@ slattach/slattach.o $(SLIB)

ftpd/ftpcmd.c: ftpd/ftpcmd.y
	cd ftpd ; $(YACC) ftpcmd.y ; mv y.tab.c ftpcmd.c

ftp/cmds.o: ftp/cmds.c
ftp/cmdtab.o: ftp/cmdtab.c
ftp/ftp.o: ftp/ftp.c
ftp/glob.o: ftp/glob.c
ftp/main.o: ftp/main.c
ftp/ruserpass.o: ftp/ruserpass.c
ftp/domacro.o: ftp/domacro.c
ftpd/ftpd.o: ftpd/ftpd.c
ftpd/ftpcmd.o: ftpd/ftpcmd.c
ftpd/glob.o: ftpd/glob.c
ftpd/logwtmp.o: ftpd/logwtmp.c
ftpd/popen.o: ftpd/popen.c
ftpd/vers.o: ftpd/vers.c
netstat/if.o: netstat/if.c
netstat/inet.o: netstat/inet.c
netstat/main.o: netstat/main.c
netstat/mbuf.o: netstat/mbuf.c
netstat/route.o: netstat/route.c
inetd/inetd.o: inetd/inetd.c
ping/ping.o: ping/ping.c
telnet/telnet.o: telnet/telnet.c
telnetd/telnetd.o: telnetd/telnetd.c
arp/arp.o: arp/arp.c
ifconfig/ifconfig.o: ifconfig/ifconfig.c
route/route.o: route/route.c
slattach/slattach.o: slattach/slattach.c

$(NONSEG): $(NETCPP)
	sh ncc.sh "$(CC) $(CFLAGS)" `dirname $@`/`basename $@ .o` "$(INC)" "$(RUN)"

$(SEG): $(NETCPP)
	sh ncc.sh "$(SCC) $(CFLAGS)" `dirname $@`/`basename $@ .o` "-DSEG $(INC)" "$(RUN)"

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/bin $(PREFIX)/etc $(PREFIX)/usr/lib/net
	for f in telnet ftp netstat ping ; do cp $$f/$$f $(PREFIX)/usr/bin/$$f ; $(STRIP) $(PREFIX)/usr/bin/$$f ; chmod 755 $(PREFIX)/usr/bin/$$f ; done
	chmod 4755 $(PREFIX)/usr/bin/ping
	for f in ifconfig route slattach arp ; do cp $$f/$$f $(PREFIX)/etc/$$f ; $(STRIP) $(PREFIX)/etc/$$f ; chmod 755 $(PREFIX)/etc/$$f ; done
	for f in inetd telnetd ftpd ; do cp $$f/$$f $(PREFIX)/usr/lib/net/$$f ; $(STRIP) $(PREFIX)/usr/lib/net/$$f ; chmod 755 $(PREFIX)/usr/lib/net/$$f ; done
	sh ../../../mkdirs.sh $(PREFIX)/usr/man/man1 $(PREFIX)/usr/man/man5 $(PREFIX)/usr/man/manM
	for f in $(MAN1) ; do sed $(MANSED) $$f/$$f.1 > $(PREFIX)/usr/man/man1/$$f.1 ; chmod 644 $(PREFIX)/usr/man/man1/$$f.1 ; done
	for f in $(MAN5) ; do sed $(MANSED) man5/$$f.5 > $(PREFIX)/usr/man/man5/$$f.5 ; chmod 644 $(PREFIX)/usr/man/man5/$$f.5 ; done
	for f in $(MANM) ; do sed -e '/^\.TH/s/ 8 / M /' $(MANSED) $$f/$$f.8 > $(PREFIX)/usr/man/manM/$$f.M ; chmod 644 $(PREFIX)/usr/man/manM/$$f.M ; done

clean:
	rm -f $(PROGS) $(NONSEG) $(SEG) ftpd/ftpcmd.c y.tab.* */n_*

.PHONY: all progs install clean
