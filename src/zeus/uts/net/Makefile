# uts/net: the kernel of ZEUS with the network (increment 400, in work): the network of 2.11BSD (src/common/uts/bsd), our files
# between it and the kernel, and the kernel itself compiled with INET. The kernel in .. stays without it.
#
#   make                       zeus.net
#   make clean                 remove the objects and zeus.net
#
# Ours: netproc.c (the process of the network, its timers), netsys.c (system calls from 128 on), select.c, sigbsd.c, ttynet.c
# (select and SLIP of the terminals), tty_pty.c (pseudo terminal). They lie with the kernel in its segment 2; the network has
# segments of its own (all numbers of sld are decimal):
#
#   16, 17   code (hexadecimal 10, 11): NET1 and NET2, together nearly 64 KB
#   18       data (12)
#   19       mbufs (13): only static arrays go to -Mb, the other variables without a value go to those of the kernel
#
# The preprocessor has not enough room for the headers of the network: netcpp is /lib/cpp with a larger SBSIZE (to go when
# the compiler is improved, after 3.3). uipc_syscalls.c is compiled in one piece now.

SRCTOP = ../../..
HEAD = -I$(SRCTOP)/zeus/head -I$(SRCTOP)/common/head
INC = -DINET $(HEAD)
BSD = $(SRCTOP)/common/uts/bsd
CPPD = $(SRCTOP)/common/cmd/cc/cpp

SHELL = /bin/sh

# the emulator; empty on ZEUS itself
RUN = wrun
CC = cc
YACC = yacc
# the shipped compiler of ZEUS 3.21, not that of WEGA 3.1: its tables are too small, and it damaged tcp_input.o without a message.
# Under the emulator: the tools of host/tools/wbin.sh made with ZEUS_ROOT in the place of WEGA_ROOT
SCC = scc
SCCVL = sccvl
SCCVK = sccvk
CAS = cas
SLD = sld
CFLAGS = -O

# blocks of 24 characters for all terminals; without the network 100
NCLIST = 200

OURS = netproc.o netsys.o select.o sigbsd.o ttynet.o tty_pty.o

# from ../sys and ../dev, as in LIB1 and LIB2
SYS = trap.o sig.o iget.o prf.o slp.o subr.o rdwri.o fio.o malloc.o alloc.o machdep.o nami.o pipe.o sysent.o sys3.o \
	sys4.o sys2.o acct.o text.o ureg.o lock.o break.o mkseg.o debug.o
DEV = bio.o sio.o cio.o mem.o sys.o tty.o tt0.o clist.o partab.o udev1.o udev2.o udev3.o udev4.o udev5.o udev6.o ctdump.o
DRV = mt.o lpr.o ct.o md.o zd.o smd.o
CONF = event.o conf1.o conf2.o z.o mch.o

# these do not see INET: the same object as without the network
OLD = ../sys/srdwr.o ../dev/clist.o ../conf/ver.o ../fpe/fpe.o
ICPD = ../icp/icp.d.o ../icp/itty.d.o ../icp/ilp.d.o ../icp/x25.d.o ../icp/bsc.d.o ../icp/sna.d.o ../icp/oly.d.o ../icp/acu.d.o \
	../icp/apt.d.o ../icp/bs3.d.o

# the network: i_NAME.o from netinet/NAME.c, n_NAME.o from net, s_NAME.o from sys/uipc_NAME.c, z_NAME.o from machine.
# The names go to sld in the order of the alphabet and have at most 14 characters: sld gives the segment of -Md or -Mb to
# another file of the list when the file is named again and the list is not sorted (issue #94), and that module lands in the
# segments of the kernel, without a message. After a change of the lists look at nm -n zeus.net.
NET1 = i_if_ether.o i_in.o i_in_pcb.o i_in_proto.o i_ip_icmp.o i_ip_input.o i_ip_output.o i_raw_ip.o i_tcp_debug.o \
	i_tcp_input.o i_tcp_output.o i_tcp_subr.o i_tcp_timer.o i_tcp_usrreq.o i_udp_usrreq.o
NETN = n_af.o n_if.o n_if_loop.o n_if_sl.o n_raw_cb.o n_raw_usrreq.o n_route.o
NETU = s_domain.o s_mbuf.o s_socket.o s_socket2.o
NET2 = $(NETN) $(NETU) s_sys_socket.o s_syscalls.o z_netasm.o z_netsub.o

all: zeus.net

zeus.net: old $(CONF) $(OURS) main.o sys1.o $(SYS) $(DEV) $(DRV) $(NET1) $(NET2)
	$(SLD) -Ns -o zeus.net -e start -X -i -Ms62 \
		-Mt16 + $(NET1) + -Mt17 + $(NET2) + -Md18 + $(NET1) $(NET2) + -Mb19 + s_mbuf.o + \
		event.o conf1.o conf2.o z.o mch.o ../conf/ver.o ../fpe/fpe.o mt.o lpr.o ct.o $(ICPD) md.o zd.o smd.o $(OURS) \
		main.o sys1.o $(SYS) ../sys/srdwr.o $(DEV) $(NET1) $(NET2)

old:
	for d in sys dev icp conf fpe; do cd ../$$d ; $(MAKE) $(MAKEARGS) MAKEARGS=$(MAKEARGS) all || exit 1 ; done

netcpp: $(CPPD)/cpp.c $(CPPD)/cpy.y $(CPPD)/yylex.c
	sed 's/^\(# define SBSIZE\) 16000/\1 28000/' $(CPPD)/cpp.c > ncpp.c
	cp $(CPPD)/yylex.c yylex.c
	$(YACC) $(CPPD)/cpy.y
	mv y.tab.c ncpy.c
	$(CC) -O -c $(HEAD) ncpp.c
	$(CC) -O -c $(HEAD) ncpy.c
	$(CC) -o netcpp ncpp.o ncpy.o
	rm -f ncpp.? ncpy.? yylex.c

# the kernel: a copy of the source, the rest as in ../sys and ../dev
$(OURS):
	sh kcc.sh $(SCCVL) `basename $@ .o`.c "$(CFLAGS) $(INC)"

$(SYS):
	sh kcc.sh $(SCCVL) ../sys/`basename $@ .o`.c "$(CFLAGS) $(INC)"

# the symbol table of sccvl is too small for these two with INET
main.o sys1.o:
	sh kcc.sh $(SCC) ../sys/`basename $@ .o`.c "$(CFLAGS) $(INC)"

tty.o:
	sh kcc.sh $(SCCVK) ../dev/tty.c "$(CFLAGS) $(INC)"

clist.o: old
	cp ../dev/clist.o clist.o

bio.o sio.o cio.o mem.o sys.o tt0.o partab.o udev1.o udev2.o udev3.o udev4.o udev5.o udev6.o ctdump.o $(DRV):
	sh kcc.sh $(SCCVL) ../dev/`basename $@ .o`.c "$(CFLAGS) $(INC)"

conf1.o conf2.o:
	sh kcc.sh $(SCCVL) ../conf/`basename $@ .o`.c "$(CFLAGS) $(INC)"

event.o: old
	cp ../conf/event.nicp.o event.o

# struct file and struct proc have other sizes (sys/file.h, sys/proc.h)
z.o:
	sed -e 's;"../h/sysparm.h";<sys/sysparm.h>;' -e 's/\(int	Nclist.*\)NCLIST/\1$(NCLIST)/' -e 's/cfree\[NCLIST\]/cfree[$(NCLIST)]/' \
		-e 's/boop\[12\]/boop[14]/' -e 's/doop\[44\]/doop[48]/' ../conf/z.c > zk.c
	$(SCCVL) -c $(INC) zk.c
	mv zk.o z.o
	rm -f zk.c

# the user structure has 14 clicks and begins at F200 (sys/param.h: USIZE, UBASE)
mch.o:
	sed -e 's/^\(_u	::= <<62>>\)%F400/\1%F200/' -e 's/add	r3,#%000C/add	r3,#%000E/' -e 's/ldb	rh1,#%F3/ldb	rh1,#%F1/' \
		-e 's/add	r7,#%FF0C/add	r7,#%FF0E/' ../conf/mch.s > mchk.s
	$(CAS) -u -o mch.o mchk.s
	rm -f mchk.s

# the network
$(NET1): netcpp
	sh ncc.sh $(SCC) netinet/`basename $@ .o | sed 's/^i_//'` $@ "$(RUN)"

$(NETN): netcpp
	sh ncc.sh $(SCC) net/`basename $@ .o | sed 's/^n_//'` $@ "$(RUN)"

$(NETU) s_syscalls.o: netcpp
	sh ncc.sh $(SCC) sys/`basename $@ .o | sed 's/^s_/uipc_/'` $@ "$(RUN)"

s_sys_socket.o: netcpp
	sh ncc.sh $(SCC) sys/sys_socket $@ "$(RUN)"

z_netsub.o: netcpp
	sh ncc.sh $(SCC) machine/netsub $@ "$(RUN)"

z_netasm.o:
	$(CAS) -u -o z_netasm.o $(BSD)/machine/netasm.s

clean:
	rm -f zeus.net netcpp *.o *.i *.s ncpp.* ncpy.* yylex.c zk.*
	rm -rf tmp.*
	rm -f [insz]_*

.PHONY: all old clean
