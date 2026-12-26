# libnet: /usr/lib/libnet.a and /usr/lib/slibnet.a, the library for the programs of the network (increment 400): the system calls of
# the kernel for the network, signals and terminals as in BSD, the tables hosts, networks, protocols, services, and what libc does
# not have of BSD. Compiled with the headers of ../../head/bsd; linked with -lnet before libc, whose perror and sleep it replaces.
# inet_*.c, get*.c, herror.c, bcmp.c, daemon.c, ffs.c, strcasecmp.c: 2.11BSD, patch level 500; the rest is ours.
#
#   make        build/nonseg/libnet.a build/seg/slibnet.a
#   make install PREFIX=dir   dir/usr/lib/libnet.a, dir/usr/lib/slibnet.a
#   make clean

VARIANT = wega
SRCTOP = ../../..
HB = $(SRCTOP)/common/head/bsd
INC = -I$(HB) -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head

SHELL = /bin/sh

# the compilers of 3.21
CC = ccvz
SCC = sccvz
AS = as
YACC = yacc
# the emulator; empty on the system itself
RUN = wrun
CPPD = $(SRCTOP)/common/cmd/cc/cpp
AR = ar
PREFIX = /
CFLAGS = -O $(SHIP)
SHIP =
BUILDDIR =
SEG =

# sorted for ld, which reads an archive once: who calls comes first
OBJS = daemon.o gethnamadr.o gethostent.o getnbyaddr.o getnbyname.o getnent.o getpname.o getproto.o getpent.o getsbyname.o \
	getsbyport.o getsent.o herror.o writev.o inet_ntoa.o inet_addr.o inet_maddr.o inet_netof.o inet_lnaof.o inet_network.o \
	getusershell.o getwd.o directory.o bsdfile.o syslog.o strerror.o ghostname.o gettod.o sleep.o \
	strcasecmp.o bcmp.o ffs.o longjmp.o wait3.o ioctl.o netcalls.o strtol.o strdup.o memset.o bsdsig.o

all:
	cd $(HB) ; $(MAKE)
	$(MAKE) netcpp
	$(MAKE) build/nonseg/libnet.a
	$(MAKE) build/seg/slibnet.a

build/nonseg/libnet.a: FORCE
	test -d build/$(BUILDDIR)nonseg || sh ../../../mkdirs.sh build/$(BUILDDIR)nonseg
	cd build/$(BUILDDIR)nonseg ; $(MAKE) $(MAKEARGS) SRCTOP=../../$(SRCTOP) VARIANT=$(VARIANT) SHIP=$(SHIP) RUN=$(RUN) CC=$(CC) -f ../../Makefile libnet.a

build/seg/slibnet.a: FORCE
	test -d build/$(BUILDDIR)seg || sh ../../../mkdirs.sh build/$(BUILDDIR)seg
	cd build/$(BUILDDIR)seg ; $(MAKE) $(MAKEARGS) SRCTOP=../../$(SRCTOP) VARIANT=$(VARIANT) SHIP=$(SHIP) RUN=$(RUN) CC=$(SCC) SEG=-DSEG -f ../../Makefile slibnet.a

# the preprocessor with more room (as in ../../uts/net), for ../../cmd/net too; to go when the compiler is improved after 3.3. The one of ccvz
# also reads no more than 8 characters of the name of a macro (gethostbyname, gethostbyaddr).
netcpp: $(CPPD)/cpp.c $(CPPD)/cpy.y $(CPPD)/yylex.c
	sed 's/^\(# define SBSIZE\) 16000/\1 28000/' $(CPPD)/cpp.c > ncpp.c
	cp $(CPPD)/yylex.c yylex.c
	$(YACC) $(CPPD)/cpy.y
	mv y.tab.c ncpy.c
	$(CC) -O -c -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head ncpp.c
	$(CC) -O -c -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head ncpy.c
	$(CC) -o netcpp ncpp.o ncpy.o
	rm -f ncpp.? ncpy.? yylex.c

install: all
	sh ../../../mkdirs.sh $(PREFIX)/usr/lib
	cp build/$(BUILDDIR)nonseg/libnet.a $(PREFIX)/usr/lib/libnet.a
	cp build/$(BUILDDIR)seg/slibnet.a $(PREFIX)/usr/lib/slibnet.a

clean:
	rm -f netcpp ncpp.* ncpy.* yylex.c y.tab.*
	cd build/nonseg ; rm -f libnet.a $(OBJS) sigtram.o net.o
	cd build/seg ; rm -f slibnet.a $(OBJS) sigtram.o net.o

##################
# in the build directories
##################

libnet.a: $(OBJS) ../../sigtram.s ../../net.s
	$(AS) -u -o sigtram.o ../../sigtram.s
	$(AS) -u -o net.o ../../net.s
	rm -f libnet.a
	$(AR) rc libnet.a $(OBJS) sigtram.o net.o

slibnet.a: $(OBJS) ../../sigtrseg.s ../../netseg.s
	$(AS) -u -o sigtram.o ../../sigtrseg.s
	$(AS) -u -o net.o ../../netseg.s
	rm -f slibnet.a
	$(AR) rc slibnet.a $(OBJS) sigtram.o net.o

$(OBJS):
	sh ../../ncc.sh "$(CC) $(CFLAGS)" ../../`basename $@ .o`.c $@ "$(SEG) $(INC)" "$(RUN)"

FORCE:

.PHONY: all install clean
