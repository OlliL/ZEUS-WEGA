#if	!defined(lint) && defined(DOSCCS)
static char sccsid[] = "@(#)slattach.c	4.2 (2.11BSD) 2026/5/7";
#endif

#include <stdio.h>
#include <sys/param.h>
#include <sgtty.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <net/if.h>
#include <netdb.h>
#include <fcntl.h>
#ifdef Z8000
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <signal.h>
#endif

#define DEFAULT_BAUD	9600
int	slipdisc = SLIPDISC;

char	devname[32];
char	hostname[MAXHOSTNAMELEN];

main(argc, argv)
	int argc;
	char *argv[];
{
	register int fd;
	register char *dev = argv[1];
	struct sgttyb sgtty;
	int	speed;
#ifdef Z8000
	int	compress = 0;
	int	fds[2], pid;
	char	c;
#endif

#ifdef Z8000
	/* -c: compressed heads of TCP (CSLIP, RFC 1144); the other end must do it too */
	if (argc > 1 && strcmp(argv[1], "-c") == 0) {
		compress++;
		argv[1] = argv[0];
		argc--;
		argv++;
	}
	dev = argv[1];
#endif
	if (argc < 2 || argc > 3) {
#ifdef Z8000
		fprintf(stderr, "usage: %s [-c] ttyname [baudrate]\n", argv[0]);
#else
		fprintf(stderr, "usage: %s ttyname [baudrate]\n", argv[0]);
#endif
		exit(1);
	}
	speed = argc == 3 ? findspeed(atoi(argv[2])) : findspeed(DEFAULT_BAUD);
	if (speed == 0) {
		fprintf(stderr, "unknown speed %s", argv[2]);
		exit(1);
	}
#ifdef Z8000
	/*
	 * The one that stays has a process group of its own, whose terminal is the line: so the end of the shell that called
	 * slattach does not kill it, and the loss of the carrier does. The caller waits until the interface is there.
	 */
	if (pipe(fds) < 0 || (pid = fork()) < 0) {
		perror("slattach");
		exit(1);
	}
	if (pid > 0) {
		close(fds[1]);
		exit(read(fds[0], (char *)&c, 1) != 1);
	}
	close(fds[0]);
	setpgrp();
#endif
	if (strncmp("/dev/", dev, 5)) {
		(void)sprintf(devname, "/dev/%s", dev);
		dev = devname;
	}
	if ((fd = open(dev, O_RDWR | O_NDELAY)) < 0) {
		perror(dev);
		exit(1);
	}
	sgtty.sg_flags = RAW | ANYP;
	sgtty.sg_ispeed = sgtty.sg_ospeed = speed;
	if (ioctl(fd, TIOCSETP, &sgtty) < 0) {
		perror("ioctl(TIOCSETP)");
		exit(1);
	}
	if (ioctl(fd, TIOCSETD, &slipdisc) < 0) {
		perror("ioctl(TIOCSETD)");
		exit(1);
	}
#ifdef Z8000
	if (compress)
		cslip(fd);
	write(fds[1], "", 1);
	close(fds[1]);
#else
	if (fork() > 0)
		exit(0);
#endif
	for (;;)
		sigpause(0L);
}

#ifdef Z8000
/*
 * Turn the compression on for the interface of this line.
 */
cslip(fd)
	int fd;
{
	struct ifreq ifr;
	int unit, s;

	if (ioctl(fd, TIOCGETD, &unit) < 0) {
		perror("ioctl(TIOCGETD)");
		exit(1);
	}
	(void)sprintf(ifr.ifr_name, "sl%d", unit);
	if ((s = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
		perror("slattach: socket");
		exit(1);
	}
	if (ioctl(s, SIOCGIFFLAGS, (caddr_t)&ifr) < 0) {
		perror("ioctl(SIOCGIFFLAGS)");
		exit(1);
	}
	ifr.ifr_flags |= IFF_LINK0;
	if (ioctl(s, SIOCSIFFLAGS, (caddr_t)&ifr) < 0) {
		perror("ioctl(SIOCSIFFLAGS)");
		exit(1);
	}
	close(s);
}
#endif

struct sg_spds {
	int sp_val, sp_name;
}       spds[] = {
#ifdef B50
	{ 50, B50 },
#endif
#ifdef B75
	{ 75, B75 },
#endif
#ifdef B110
	{ 110, B110 },
#endif
#ifdef B150
	{ 150, B150 },
#endif
#ifdef B200
	{ 200, B200 },
#endif
#ifdef B300
	{ 300, B300 },
#endif
#ifdef B600
	{ 600, B600 },
#endif
#ifdef B1200
	{ 1200, B1200 },
#endif
#ifdef B1800
	{ 1800, B1800 },
#endif
#ifdef B2000
	{ 2000, B2000 },
#endif
#ifdef B2400
	{ 2400, B2400 },
#endif
#ifdef B3600
	{ 3600, B3600 },
#endif
#ifdef B4800
	{ 4800, B4800 },
#endif
#ifdef B7200
	{ 7200, B7200 },
#endif
#ifdef B9600
	{ 9600, B9600 },
#endif
#ifdef EXTA
	{ 19200, EXTA },
#endif
#ifdef EXTB
	{ 38400, EXTB },
#endif
	{ 0, 0 }
};

findspeed(speed)
	register int speed;
{
	register struct sg_spds *sp;

	sp = spds;
	while (sp->sp_val && sp->sp_val != speed)
		sp++;
	return (sp->sp_name);
}
