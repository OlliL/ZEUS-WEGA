/*
 * icpcntrl: start and stop an intelligent communication processor and its protocols (ZEUS 3.21, increment 250).
 * No source is known: written from the binary; the names are ours.
 */
#include <stdio.h>
#include <ctype.h>
#include <sys/icp/icpcomm.h>
#include <sys/icp/icp.h>
#include "icptab.h"

char icpcwstr[] = "@[$]icpcntrl.c	2.1  07/29/83 16:39:22 - Zilog Inc.";

char	*dev = "/dev/icpX";
int	fd;
int	icpno;
int	running;
struct icpquery query;
char	*startv[10];
char	*stopv[10];

extern int errno;
char	*calloc(), *strtok();
char	protoid();

main(argc, argv)
int argc;
char **argv;
{
	register char *p;

	if (argc < 2)
		fatal("Usage: icpcntrl icp# [-start [proto:ports] -stop [proto:ports] ]");
	for (p = argv[1]; *p; p++) {
		if (isdigit(*p))
			icpno = icpno * 10 + *p - '0';
		else
			fatal("`%s' Invalid icp number", argv[1]);
		if (icpno >= ICP_CMAX)
			fatal("Invalid icp number: `%s'", argv[1]);
	}
	dev[8] = icpno + '0';
	if ((fd = open(dev, 2)) == -1)
		fatal("Cannot open icp %d (error %d)", icpno, errno);
	if (ioctl(fd, QUERY, &query) == -1)
		fatal("Cannot determine state of icp `%d'", icpno);
	running = query.icpq_istate & ICP_RUNNING;
	if (argc == 2) {
		status();
		exit(0);
	}
	doargs(&argv[2]);
	close(fd);
	exit(0);
}

/* the options: -start and -stop, each alone (the icp) or with protocols */
doargs(av)
char **av;
{
	register char **p;
	register nstart, nstop;	/* the last name; -1 none, -2 no option */
	int mode;

	mode = 0;
	nstart = nstop = -2;
	for (p = av; *p; p++)
		if (**p == '-') {
			if (strcmp(*p, "-start") == 0) {
				if (nstart != -2)
					fatal("Only one -start may be specified");
				mode = 1;
				nstart++;
			} else if (strcmp(*p, "-stop") == 0) {
				if (nstop != -2)
					fatal("Only one -stop may be specified");
				mode = 2;
				nstop++;
			} else
				fatal("`%s': Unknown option", *p);
		} else {
			switch (mode) {
 case 1:
				startv[++nstart] = *p;
			break; case 2:
				stopv[++nstop] = *p;
			break; default:
				fatal("Usage: icpcntrl icp# [-start [proto:ports] -stop [proto:ports] ]");
}
		}
	if (nstart >= 0) {
		if (nstop == -1)
			fatal("Starting protocols and stopping the icp is an invalid combination");
		else
			setproto(startv, nstart, STARTPP);
	} else if (nstart == -1) {
		if (nstop >= 0)
			fatal("Stopping protocols and starting the icp is an invalid combination");
		else if (nstop == -1)
			fatal("Starting and stopping the icp is an invalid combination");
		else {
			if (ioctl(fd, STARTI, 0) == -1)
				fatal("Icp `%d': Cannot start", icpno);
			return;
		}
	}
	if (nstop == -1) {
		if (ioctl(fd, STOPI, 0) == -1)
			fatal("Icp `%d': Cannot stop", icpno);
	} else if (nstop >= 0)
		setproto(stopv, nstop, STOPPP);
}

/* start or stop the protocols av[0] to av[n]: proto:ports */
setproto(av, n, cmd)
char **av;
{
	register i, j;
	register on, ports;
	struct icpquery q;
	char *name;
	char id;
	char *s;

	for (i = 0; i < ICP_PMAX; i++) {
		q.iport[i].icpq_pstate = 0;
		q.iport[i].icpq_pp = 0;
	}
	for (i = 0; i <= n; i++) {
		name = strtok(av[i], ":");
		id = protoid(name);
		s = strtok(0, "");
		if (s == 0 || (ports = getports(s)) == 0)
			fatal("Usage: icpcntrl icp# [-start [proto:ports] -stop [proto:ports] ]");
		for (j = 0; j < ICP_PMAX; j++) {
			on = ports >> j;
			if (on & 1)
				q.iport[j].icpq_pp = id;
		}
	}
	if (ioctl(fd, cmd, &q) == -1)
		for (j = 0; j < ICP_PMAX; j++)
			if (q.iport[j].icpq_pstate == 2) {
				fprintf(stderr, "Protocol `%s' port `%d', operation failed\n", proto[q.iport[j].icpq_pp & 0xff].p_name, j);
				perror("error");
			}
}

/* the ports of a list: a bit for each; 1,3-5 */
getports(list)
char *list;
{
	char *p, *buf;
	int lo, hi;
	int ports;
	register range, i;

	range = 0;
	ports = 0;
	buf = calloc(1, strlen(list) + 1);
	strcpy(buf, list);
	p = strtok(list, "-,");
	while (p) {
		if (buf[strlen(p) + (p - list)] == '-') {
			lo = atoi(p);
			range = 1;
		} else if (range == 1) {
			hi = atoi(p);
			if (lo < 0 || hi > ICP_PMAX - 1)
				fatal("Terminal numbers are >= 0 and < %d", ICP_PMAX);
			if (lo >= hi)
				fatal("Ranges must go from low to high");
			for (i = lo; i <= hi; i++)
				ports |= 1 << i;
			range = 0;
		} else {
			i = atoi(p);
			ports |= 1 << i;
			if (buf[strlen(p) + (p - list)] == ':')
				break;
		}
		if ((p = strtok(0, "-,")) == 0)
			break;
	}
	free(buf);
	return(ports);
}

fatal(a, b, c, d, e)
{
	fprintf(stderr, a, b, c, d, e);
	fprintf(stderr, "\n");
	exit(1);
}

status()
{
	register i;

	printf("      Icp %d (%s)\n", icpno, running ? "running" : "stopped");
	printf(" Port        Protocol\n\n");
	for (i = 0; i < ICP_PMAX; i++)
		printf("  %1.1d          %s\n", i, proto[query.iport[i].icpq_pp].p_name);
}

/* the number of a protocol */
char
protoid(name)
char *name;
{
	register i;

	for (i = 0; i < nproto; i++)
		if (strcmp(proto[i].p_name, name) == 0)
			return(proto[i].p_id);
	fatal("`%s': No such protocol defined", name);
}
