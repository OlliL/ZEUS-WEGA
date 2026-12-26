# uts/net: what the kernels of ZEUS and WEGA share for the network (increment 400): our files between the kernel and the network of
# 2.11BSD (../bsd), and the rules for everything that is made with INET. Made in src/zeus/uts/inet and src/wega/uts/inet, whose
# Makefiles call this one there (make -f); the kernel without the network (../sys and the uts of the system) stays as it is.
#
#   LIB1          the kernel proper, as ../sys/LIB1, with INET, and OURS
#   netinet.o     the network, segment 10 (hexadecimal; for sld 16): netinet and net
#   netmbuf.o     the mbufs; its bss, and only that, is large: segment 13 (19)
#   netsock.o     sockets and the edge, segment 11 (17); the data of all three: segment 12 (18)
#
# netproc.c: the process of the network, its timers; netsys.c: system calls from 128 on; select.c; sigbsd.c; ttynet.c: select and
# SLIP of the terminals; tty_pty.c: pseudo terminal.
#
# The names netinet.o, netmbuf.o, netsock.o go to sld in the order of the alphabet: sld gives the segment of -Md or -Mb to another
# file of the list when a file is named again and the list is not sorted (issue #94). After a change look at nm -n of the kernel.
#
# The preprocessor has not enough room for the headers of the network: netcpp is /lib/cpp with a larger SBSIZE (to go when the
# compiler is improved, after 3.3).

VARIANT = zeus
VDEF = -DZEUS
SRCTOP = ../../..
# the interrupt functions in line, as ../sys/Makefile
INL = inl.$(VARIANT).sed

COM = $(SRCTOP)/common/uts
NET = $(COM)/net
BSD = $(COM)/bsd
CPPD = $(SRCTOP)/common/cmd/cc/cpp
HEAD = -I$(SRCTOP)/$(VARIANT)/head -I$(SRCTOP)/common/head
INC = -DINET $(VDEF) $(HEAD)

SHELL = /bin/sh

# the emulator; empty on the system itself
RUN = wrun
CC = cc
YACC = yacc
# the segmented compiler of 3.21: the old ones of the tree have too small tables for the network
SCC = scc
SCCVL = sccvl
AS = as
AR = ar
SLD = sld
CFLAGS = -O

OURS = netproc.o netsys.o select.o sigbsd.o ttynet.o tty_pty.o

# from ../sys, in the order of its LIB1: sld reads an archive once
SYS1 = trap.o sig.o iget.o prf.o slp.o subr.o rdwri.o fio.o malloc.o alloc.o machdep.o nami.o pipe.o sysent.o sys3.o
SYS2 = sys4.o sys2.o acct.o text.o ureg.o lock.o break.o mkseg.o debug.o srdwr.o

# i_NAME.o from netinet/NAME.c, n_NAME.o from net, s_NAME.o from sys/uipc_NAME.c, z_NAME.o from machine
NET1 = i_if_ether.o i_in.o i_in_pcb.o i_in_proto.o i_ip_icmp.o i_ip_input.o i_ip_output.o i_raw_ip.o i_tcp_debug.o \
	i_tcp_input.o i_tcp_output.o i_tcp_subr.o i_tcp_timer.o i_tcp_usrreq.o i_udp_usrreq.o
NETN = n_af.o n_if.o n_if_loop.o n_if_sl.o n_raw_cb.o n_raw_usrreq.o n_route.o n_slcompress.o
NETU = s_domain.o s_socket.o s_socket2.o s_syscalls.o
NET2 = $(NETN) $(NETU) s_sys_socket.o z_netasm.o z_netsub.o

all: LIB1 netinet.o netmbuf.o netsock.o

LIB1: main.o sys1.o $(SYS1) $(SYS2) $(OURS) slfast.o
	rm -f LIB1
	$(AR) rc LIB1 main.o $(SYS1) sys1.o $(SYS2) $(OURS) slfast.o

netinet.o: $(NET1)
	$(SLD) -r -o netinet.o $(NET1)

netmbuf.o: s_mbuf.o
	cp s_mbuf.o netmbuf.o

netsock.o: $(NET2)
	$(SLD) -r -o netsock.o $(NET2)

netcpp: $(CPPD)/cpp.c $(CPPD)/cpy.y $(CPPD)/yylex.c
	sed 's/^\(# define SBSIZE\) 16000/\1 28000/' $(CPPD)/cpp.c > ncpp.c
	cp $(CPPD)/yylex.c yylex.c
	$(YACC) $(CPPD)/cpy.y
	mv y.tab.c ncpy.c
	$(CC) -O -c $(HEAD) ncpp.c
	$(CC) -O -c $(HEAD) ncpy.c
	$(CC) -o netcpp ncpp.o ncpy.o
	rm -f ncpp.? ncpy.? yylex.c

$(OURS):
	sh $(NET)/kcc.sh $(SCCVL) $(NET)/`basename $@ .o`.c "$(CFLAGS) $(INC)" $(COM)/sys/$(INL)

$(SYS1) $(SYS2):
	sh $(NET)/kcc.sh $(SCCVL) $(COM)/sys/`basename $@ .o`.c "$(CFLAGS) $(INC)" $(COM)/sys/$(INL)

# the symbol table of sccvl is too small for these two with INET
main.o sys1.o:
	sh $(NET)/kcc.sh $(SCC) $(COM)/sys/`basename $@ .o`.c "$(CFLAGS) $(INC)" $(COM)/sys/$(INL)

$(NET1): netcpp
	sh $(NET)/ncc.sh $(SCC) $(BSD) netinet/`basename $@ .o | sed 's/^i_//'` $@ "$(HEAD)" "$(RUN)"

$(NETN): netcpp
	sh $(NET)/ncc.sh $(SCC) $(BSD) net/`basename $@ .o | sed 's/^n_//'` $@ "$(HEAD)" "$(RUN)"

$(NETU) s_mbuf.o: netcpp
	sh $(NET)/ncc.sh $(SCC) $(BSD) sys/`basename $@ .o | sed 's/^s_/uipc_/'` $@ "$(HEAD)" "$(RUN)"

s_sys_socket.o: netcpp
	sh $(NET)/ncc.sh $(SCC) $(BSD) sys/sys_socket $@ "$(HEAD)" "$(RUN)"

z_netsub.o: netcpp
	sh $(NET)/ncc.sh $(SCC) $(BSD) machine/netsub $@ "$(HEAD)" "$(RUN)"

z_netasm.o:
	$(AS) -u -o z_netasm.o $(BSD)/machine/netasm.s

# the constant WEGA in it chooses the system
slfast.o:
	if test $(VARIANT) = wega ; then sed 's/WEGA	:= 0/WEGA	:= 1/' $(NET)/slfast.s > slfastk.s ; else cp $(NET)/slfast.s slfastk.s ; fi
	$(AS) -u -o slfast.o slfastk.s
	rm -f slfastk.s

clean:
	rm -f LIB1 netcpp *.o *.i *.s ncpp.* ncpy.* yylex.c [insz]_*
	rm -rf tmp.*

.PHONY: all clean
