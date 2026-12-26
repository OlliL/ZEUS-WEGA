/*
 * ioctl.c: ioctl for terminals and for sockets. The kernel wants to know of the latter how much it has to copy, and whither (the
 * upper half of a command of BSD). Everything else goes the way of libc, whose ioctl this one replaces.
 */

#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <net/route.h>
#include <netinet/in.h>

#define	OUT	0x4000
#define	IN	0x8000
#define	INOUT	0xc000

static struct {
	int	c_cmd;
	int	c_size;
} cmds[] = {
	{ FIOCLEX,		0x2000 },
	{ FIONCLEX,		0x2000 },
	{ FIONREAD,		OUT|sizeof(long) },
	{ FIONBIO,		IN|sizeof(int) },
	{ FIOASYNC,		IN|sizeof(int) },
	{ FIOSETOWN,		IN|sizeof(int) },
	{ FIOGETOWN,		OUT|sizeof(int) },
	{ SIOCATMARK,		OUT|sizeof(int) },
	{ SIOCSPGRP,		IN|sizeof(int) },
	{ SIOCGPGRP,		OUT|sizeof(int) },
	{ SIOCADDRT,		IN|sizeof(struct rtentry) },
	{ SIOCDELRT,		IN|sizeof(struct rtentry) },
	{ SIOCSIFADDR,		IN|sizeof(struct ifreq) },
	{ SIOCGIFADDR,		INOUT|sizeof(struct ifreq) },
	{ SIOCSIFDSTADDR,	IN|sizeof(struct ifreq) },
	{ SIOCGIFDSTADDR,	INOUT|sizeof(struct ifreq) },
	{ SIOCSIFFLAGS,		IN|sizeof(struct ifreq) },
	{ SIOCGIFFLAGS,		INOUT|sizeof(struct ifreq) },
	{ SIOCGIFBRDADDR,	INOUT|sizeof(struct ifreq) },
	{ SIOCSIFBRDADDR,	IN|sizeof(struct ifreq) },
	{ SIOCGIFCONF,		INOUT|sizeof(struct ifconf) },
	{ SIOCGIFNETMASK,	INOUT|sizeof(struct ifreq) },
	{ SIOCSIFNETMASK,	IN|sizeof(struct ifreq) },
	{ SIOCGIFMETRIC,	INOUT|sizeof(struct ifreq) },
	{ SIOCSIFMETRIC,	IN|sizeof(struct ifreq) },
	{ SIOCSARP,		IN|sizeof(struct arpreq) },
	{ SIOCGARP,		INOUT|sizeof(struct arpreq) },
	{ SIOCDARP,		IN|sizeof(struct arpreq) },
	{ 0,			0 },
};

ioctl(fd, cmd, arg)
int fd, cmd;
char *arg;
{
	register i;
	struct {
		int	fd;
		int	size;			/* with cmd: the command of 32 bits */
		int	cmd;
		char	*arg;
	} u;

	for (i = 0; cmds[i].c_cmd; i++)
		if (cmds[i].c_cmd == cmd) {
			u.fd = fd;
			u.size = cmds[i].c_size;
			u.cmd = cmd;
			u.arg = arg;
			return(netcall(150, (char *)&u));
		}
	return(oioctl(fd, cmd, arg));
}
