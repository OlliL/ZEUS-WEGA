/*
 * icpload: load the kernel and the protocols of an intelligent communication processor (ZEUS 3.21, increment 250).
 * No source is known: written from the binary; the names are ours.
 */
#include <stdio.h>
#include <ctype.h>
#include <s.out.h>
#include <sys/icp/icpcomm.h>
#include <sys/icp/icp.h>
#include "icptab.h"

char icplwstr[] = " @[$]icpload.c	2.9 05/27/84 10:00:02 - Zilog Inc. ";

#define	BLK	512
#define	NBLK	127		/* blocks of a segment without its last one */
#define	SEG1	0x10000L	/* the second segment of the icp */

/* flags: what has to be written back */
#define	KERNEL	1		/* -k: the global references */
#define	CONFIG	2		/* -c: the configuration of the ports */

int	flags = 0;
char	*dev = "/dev/icpX";
int	fd;
int	ports;			/* of -c: a bit for each */
int	icpno;
int	running;
int	slot;			/* free entry of mmtab */
char	zero[BLK];
char	halts[BLK];
struct glob_ref glob;
struct mmtab mmtab[MMTABENTS];
struct icpquery query;

/* an address of the icp: the segment is the second byte on the bus */
union addr {
	long	a_long;
	char	a_byte[4];
};

extern int errno;
char	*calloc(), *strtok(), *strrchr(), *getports();
char	protoid();
int	mmcmp();

main(argc, argv)
int argc;
char **argv;
{
	int x1, x2;		/* not used */
	register i;		/* not used */
	register char *p;
	register j;		/* not used */

	if (argc < 2)
		fatal("Usage: icpload icp# [ [-k kernel] [-c ports:type] protocol ....]");
	for (p = argv[1]; *p; p++)
		if (isdigit(*p))
			icpno = icpno * 10 + *p - '0';
		else
			fatal("`%s' Invalid icp number", argv[1]);
	if (icpno < 0 || icpno > ICP_CMAX)
		fatal("Invalid icp number: `%d'", icpno);
	dev[8] = argv[1][0];
	if ((fd = open(dev, 2)) == -1)
		fatal("Cannot open icp %d (error %d)", icpno, errno);
	getglob();
	getmmtab();
	if (ioctl(fd, QUERY, &query) == -1)
		fatal("Cannot determine state of icp `%d'", icpno);
	if (argc == 2) {
		status();
		exit(0);
	}
	running = query.icpq_istate & ICP_RUNNING;
	doargs(&argv[2]);
	if (flags)
		putglob();
	close(fd);
}

getglob()
{
	if (lseek(fd, GTABADR, 0) == -1)
		fatal("Cannot reposition in icp memory");
	if (read(fd, &glob, sizeof glob) != sizeof glob)
		fatal("Cannot read from icp `%d'", icpno);
}

getmmtab()
{
	if (lseek(fd, MMTABADR, 0) == -1)
		fatal("Cannot reposition in icp memory");
	if (read(fd, mmtab, sizeof mmtab) != sizeof mmtab)
		fatal("Cannot read from icp `%d'", icpno);
}

doargs(av)
char **av;
{
	register char **p;

	for (p = av; *p; p++) {
		if (**p == '-')
			switch ((*p)[1]) {
			case 'k':
				p++;
				kernel(*p);
				continue;
			case 'c':
				p++;
				configure(*p);
				continue;
			default:
				fatal("Usage: icpload icp# [ [-k kernel] [-c ports:type] protocol ....]");
			}
		load(*p, 0);
	}
}

/* the ports of a list, 1,3-5:, go to ports; what is behind the colon */
char *
getports(list)
char *list;
{
	char *p, *buf;
	int lo, hi;
	register range, i;

	range = 0;
	buf = calloc(1, strlen(list) + 1);
	strcpy(buf, list);
	p = strtok(list, "-,:");
	while (1) {
		if (buf[strlen(p) + (p - list)] == '-') {
			lo = atoi(p);
			range = 1;
		} else {
			if (range == 1) {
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
			}
			if (buf[strlen(p) + (p - list)] == ':')
				break;
		}
		if ((p = strtok(0, "-,:")) == 0)
			break;
	}
	free(buf);
	return(&buf[strlen(p) + (p - list) + 1]);
}

/* load a protocol, or the kernel */
load(name, kern)
char *name;
{
	register ofd, n, rest, i;
	int k;
	long pos;
	long size;
	char *cp;
	char id;
	char found;
	struct s_exec hdr;
	struct segt seg[2];
	union addr a;

	if ((ofd = open(name, 0)) == -1)
		fatal("`%s': Cannot open", name);
	if (read(ofd, &hdr, sizeof hdr) != sizeof hdr)
		fatal("`%s': Cannot read header", name);
	if (hdr.s_segt > sizeof seg)
		fatal("`%s': Not a correct object module format", name);
	if (read(ofd, seg, hdr.s_segt) != hdr.s_segt)
		fatal("`%s': Cannot read segment table", name);
	if (hdr.s_magic != N_MAGIC1) {
		if (hdr.s_magic != S_MAGIC3 && hdr.s_magic != S_MAGIC1)
			fatal("`%s': Not a correct object module format", name);
		found = 0;
		for (k = 0; k < 2; k++) {
			switch (seg[k].sg_atr) {
			case 0x77:
				if (!kern) {
					fatal("`%s': Not a correct object module format", name);
					break;
				}
				/* no break */
			case 7:
			case 0x17:
				found++;
				break;
			case 8:
				break;
			case 0x7f:
				if (kern && k == 0)
					found++;
				else
					fatal("`%s': Not a correct object module format", name);
				break;
			default:
				fatal("`%s': Not a correct object module format", name);
			}
			if (found)
				break;
		}
	} else
		k = 0;
	size = hdr.s_imsize + hdr.s_bss;
	if (kern) {
		if (lseek(fd, 0L, 0) == -1)
			fatal("Cannot reposition icp `%d' memory for loading", icpno);
		for (i = 0; i < BLK; i = i + 2) {
			halts[i] = 0x8e;
			halts[i + 1] = 0;
		}
		n = NBLK;
		rest = BLK;
		for (i = 0; i < 3; i++)
			if (write(fd, zero, BLK) != BLK)
				fatal("Cannot write to icp `%d' memory", icpno);
		for (i = 3; i < n; i++)
			if (write(fd, halts, BLK) != BLK)
				fatal("Cannot write to icp `%d' memory", icpno);
		if (write(fd, halts, rest) != rest)
			fatal("Cannot write to icp `%d' memory", icpno);
		if (lseek(fd, SEG1, 0) == -1)
			fatal("Cannot reposition icp `%d' memory for loading", icpno);
		for (i = 0; i < n; i++)
			if (write(fd, halts, BLK) != BLK)
				fatal("Cannot write to icp `%d' memory", icpno);
		if (write(fd, halts, rest) != rest)
			fatal("Cannot write to icp `%d' memory", icpno);
		glob.g_FCW = ICP_FCW;
		glob.g_SEG = (hdr.s_entry >> 16) & 0xffffL;
		glob.g_PC = hdr.s_entry & 0xffffL;
		glob.g_icpid = icpno;
		glob.g_ivbase = PORT0 + icpno * ICP_PMAX * 2;
		glob.g_iverr = IIHINT;
		id = PROTOKERNEL;
	} else {
		if ((cp = strrchr(name, '/')) == 0)
			cp = name;
		else
			cp++;
		id = protoid(cp);
	}
	a.a_long = hdr.s_entry;
	a.a_byte[1] = a.a_byte[0];
	a.a_byte[0] = 0;
	getslot(name, id, a.a_long, size);
	if (lseek(fd, a.a_long, 0) == -1)
		fatal("Cannot reposition icp `%d' memory for loading", icpno);
	copy(name, ofd, fd, &seg[k], 1);
	copy(name, ofd, fd, &seg[k], 2);
	copy(name, ofd, fd, &seg[k], 3);
	close(ofd);
	mmtab[slot].mm_entrypt = hdr.s_entry;
	mmtab[slot].mm_imsize = size;
	if (hdr.s_magic == N_MAGIC1)
		mmtab[slot].mm_segflag = 0;
	else
		mmtab[slot].mm_segflag = 1;
	mmtab[slot].mm_protoid = id;
	pos = slot * sizeof(struct mmtab) + MMTABADR;
	if (lseek(fd, pos, 0) == -1)
		fatal("Cannot reposition icp `%d' memory for writing", icpno);
	if (write(fd, &mmtab[slot], sizeof(struct mmtab)) != sizeof(struct mmtab))
		fatal("Cannot write icp `%d' memory", icpno);
}

/* a part of the segment sp: 1 code, 2 data, 3 bss */
copy(name, ofd, fd, sp, part)
char *name;
struct segt *sp;
{
	register m, i, n, rest;
	register char *p;
	long base;
	char buf[BLK];
	union addr a;

	switch (part) {
	case 1:
		p = buf;
		n = sp->sg_code / BLK;
		rest = sp->sg_code % BLK;
		base = (long)(sp->sg_coff << 8) & 0xffffL;
		break;
	case 2:
		p = buf;
		n = sp->sg_data / BLK;
		rest = sp->sg_data % BLK;
		base = (long)(sp->sg_doff << 8) & 0xffffL;
		break;
	case 3:
		p = zero;
		n = sp->sg_bss / BLK;
		rest = sp->sg_bss % BLK;
		base = (long)(sp->sg_boff << 8) & 0xffffL;
		break;
	}
	if (base) {
		a.a_long = base;
		a.a_byte[1] = sp->sg_segno;
		if (lseek(fd, a.a_long, 0) == -1)
			fatal("Cannot reposition in icp memory");
	}
	for (i = 0; i < n; i++) {
		if (part != 3)
			if ((m = read(ofd, p, BLK)) == -1)
				fatal("Cannot read from `%s'", name);
		if (write(fd, p, BLK) == -1)
			fatal("Cannot write to icp `%d'", icpno);
	}
	if (rest) {
		if (part != 3)
			if (read(ofd, p, rest) != rest)
				fatal("Cannot read from `%s'", name);
		if (write(fd, p, rest) != rest)
			fatal("Cannot write to icp `%d'", icpno);
	}
}

/* the type of a port by its letter */
conftype(s)
char *s;
{
	register i;

	if (*s == 0)
		fprintf(stderr, "A type must be specified\n");
	else {
		for (i = 0; i < nconfig; i++)
			if (strcmp(config[i].c_name, s) == 0)
				return(config[i].c_type);
		fprintf(stderr, "`%s' is not a valid configurable type\n", s);
	}
	fprintf(stderr, "Valid configurable types are:\n\n");
	for (i = 0; i < nconfig; i++)
		fprintf(stderr, "%s\t%s\n", config[i].c_name, config[i].c_desc);
	exit(1);
}

fatal(a, b, c, d, e)
{
	fprintf(stderr, a, b, c, d, e);
	fprintf(stderr, "\n");
	exit(1);
}

/* the place of a program in the memory: slot is a free entry; it may take the place of the same protocol */
getslot(name, id, addr, size)
char *name;
char id;
long addr, size;
{
	int x1;		/* not used */
	register i;

	/* never true: == is stronger than & */
	if (addr == PHYSEG & GTABADR && addr < ENDDSTRUCTS)
		fatal("%s: protocol entry pt. is within the system data structures", name);
again:
	slot = 0;
	for (i = 0; i < MMTABENTS; i++) {
		if (mmtab[i].mm_protoid == 0) {
			if (slot == 0)
				slot = i;
			continue;
		}
		if (addr == mmtab[i].mm_entrypt)
			if (mmtab[i].mm_protoid == id && (running & 1) == 0) {
				mmtab[i].mm_protoid = 0;
				goto again;
			}
		if (addr <= mmtab[i].mm_entrypt) {
			if (addr + size > mmtab[i].mm_entrypt)
				fatal("%s: overlaps another protocol", name);
		} else if (mmtab[i].mm_entrypt + mmtab[i].mm_imsize > addr)
			fatal("`%s': lies within another protocol", name);
		else if ((addr + size & 0xffffL) > 0xffffL)
			fatal("`%s': goes across a segment boundary", name);
	}
	if (slot == 0)
		fatal("Out of icp memory table slots");
}

status()
{
	register i, type;
	int x1, x2;		/* not used */
	char *name;
	char empty;

	if (glob.g_FCW != ICP_FCW || glob.g_iverr != IIHINT)
		empty = 1;
	else
		empty = 0;
	printf("ICP %d:\n", icpno);
	printf("        Configuration\n", icpno);
	printf("      Port      Configuration\n");
	for (i = 0; i < ICP_PMAX; i++) {
		type = glob.g_pproto[i] & 0xff;
		if (empty)
			type = 0;
		if (type < 0 || type >= nconfig)
			fatal("Unknown configuration type for port `%d'", i);
		printf("       %1.1d        %s\n", i, config[type].c_desc);
	}
	printf("\n                          Protocols\n");
	printf("Name             Entry Point             Size\n\n");
	if (!empty) {
		qsort(mmtab, MMTABENTS, sizeof(struct mmtab), mmcmp);
		for (i = 0; i < MMTABENTS; i++)
			if (mmtab[i].mm_protoid) {
				if (mmtab[i].mm_protoid == (char)PROTOKERNEL)
					name = "kernel";
				else
					name = proto[mmtab[i].mm_protoid].p_name;
				printf("%-14s    0x%08X          0x%08X\n", name, mmtab[i].mm_entrypt, mmtab[i].mm_imsize);
			}
	}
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

putglob()
{
	long pos;

	if (flags & KERNEL) {
		if (lseek(fd, GTABADR, 0) == -1)
			fatal("Cannot reposition icp `%d' memory", icpno);
		if (write(fd, &glob, sizeof glob) != sizeof glob)
			fatal("Cannot write icp `%d' memory", icpno);
	} else if (flags & CONFIG) {
		pos = (long)((struct glob_ref *)0)->g_pproto & 0xffffL;
		if (lseek(fd, pos, 0) == -1)
			fatal("Cannot reposition icp `%d' memory", icpno);
		if (write(fd, glob.g_pproto, ICP_PMAX) != ICP_PMAX)
			fatal("Cannot write icp `%d' memory", icpno);
	}
}

/* for qsort: by the entry points, the free entries last */
mmcmp(a, b)
struct mmtab *a, *b;
{
	if (!a->mm_protoid && !b->mm_protoid)
		return(0);
	if (!a->mm_protoid && b->mm_protoid)
		return(1);
	if (a->mm_protoid && !b->mm_protoid)
		return(-1);
	return(a->mm_entrypt - b->mm_entrypt);
}

clear(p, n)
char *p;
{
	register i;
	register char *q;

	for (q = p, i = 0; i < n; q++, i++)
		*q = 0;
}

kernel(name)
char *name;
{
	if (running)
		fatal("Cannot load a kernel while icp is active");
	if (flags & KERNEL)
		fatal("Only one -k option allowed");
	clear(mmtab, sizeof mmtab);
	clear(&glob, sizeof glob);
	flags |= KERNEL;
	load(name, 1);
}

/* -c: ports:type; what the hardware can do is checked */
configure(s)
char *s;
{
	int on;
	register i, type;
	register char *t;

	flags |= CONFIG;
	ports = 0;
	t = getports(s);
	type = conftype(t);
	for (i = 0; i < ICP_PMAX; i++) {
		on = (ports >> i) & 1;
		if (on) {
			if (i >= 0 && i <= 3) {
				if (type != ICP_A)
					fatal("Port `%d' may not be configured to `%s'", i, config[type].c_desc);
			} else if (i == 4 || i == 5) {
				if (type != ICP_A && type != ICP_O)
					fatal("Port `%d' may not be configured to `%s'", i, config[type].c_desc);
			} else if (i == 6 || i == 7) {
				if (type != ICP_A && type != ICP_S && type != ICP_Z)
					fatal("Port `%d' may not be configured to `%s'", i, config[type].c_desc);
			} else if (i == 8) {
				if (type != ICP_P)
					fatal("Port `%d' may not be configured to `%s'", i, config[type].c_desc);
			}
			glob.g_pproto[i] = type;
		}
	}
	for (i = 0; i < 8; i += 2) {
		on = (ports >> i) & 1;
		if (on)
			if (glob.g_pproto[i] != glob.g_pproto[i + 1])
				fatal("Ports `%d' and `%d' are adjacent and must configured to the same type.", i + 1);
	}
}
