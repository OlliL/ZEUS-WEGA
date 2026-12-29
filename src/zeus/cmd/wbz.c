char sccsid[] = "@[$]wbz.c	4.7  08/21/84 16:33:54 - Zilog Inc";

/*
 * wbz - write the configuration of the kernel (block 0) of a system drive
 *
 * No source is known: written from the binary of ZEUS 3.21.
 */
#include <stdio.h>
#include <ctype.h>
#undef tolower

#define MAGIC	0xDEADBABEL
#define NVD	16		/* virtual disks of a drive */
#define NDRIVE	4
#define NMINOR	64
#define BLOCK	512

#define makedev(x, y)	((x) << 8 | (y))
#define major(x)	((x) >> 8)
#define minor(x)	((x) & 0377)

#define YES(a)	((a)[0] == 'y' || (a)[0] == 'Y')
#define NO(a)	((a)[0] == 'n' || (a)[0] == 'N')

int done = 0;

struct block0 {
	long	b_magic;
	long	b_x1;
	int	b_bdrive;	/* the secondary bootstrapper */
	long	b_boffset;
	long	b_x2;
	int	b_rdrive;
	long	b_roffset;
	int	b_rootdev;
	int	b_swapdev;
	int	b_pipedev;
	long	b_nswap;
	struct vd {
		long	v_offset;
		long	v_size;
		char	v_name[8];
	} b_vd[NVD];
	char	b_fill[BLOCK - 34 - NVD * 16];
} b0, old;

char roottype[6];
char curtype[4];		/* the drive the system is booted from */
int curdrive;
char swaptype[4];
char newtype[4];
char pipetype[4];
int newdrive;
char inbuf[20];
int fd;
int sw;

struct {			/* syscon (sys4.c getsw) */
	unsigned c_switch;
	long	c_kernel;
	long	c_memory;
	int	c_flags;
	long	c_spare;
} con;

long lnum(), asknum(), voffset(), lseek();

main()
{
	char ans[10];
	int go;

	b0.b_x2 = 1;
	b0.b_x1 = 1;
	b0.b_bdrive = 0;
	b0.b_boffset = 0;
	syscon(&con);
	sw = (con.c_switch & 0300) >> 6;
	switch (sw) {
	case 2:
		strcpy(curtype, "md");
		break;
	case 3:
		strcpy(curtype, "zd");
		break;
	case 1:
		strcpy(curtype, "smd");
		break;
	default:
		printf("cannot determine boot device from cpu switch\n");
	}
	curdrive = 0;
	if (opendrive(curtype, curdrive) == -1)
		exit(-1);
	rdblock(fd, &b0);
	close(fd);
	while (!done) {
		go = 1;
		gettype("new");
		strcpy(newtype, inbuf);
		newdrive = getdrive();
		do {
			printf("  \nDo you wish to see the current data in block0 of '%s%d' (y or n)? ", newtype, newdrive);
			answer(ans, sizeof ans);
		} while (!YES(ans) && !NO(ans));
		if (YES(ans)) {
			if (opendrive(newtype, newdrive) == -1) {
				more();
				continue;
			}
			rdblock(fd, &old);
			close(fd);
			if (old.b_magic == MAGIC) {
				showvd(NVD, &old);
				showhead(&old);
				do {
					printf("Reconfigure this drive (y or n)? ");
					answer(ans, sizeof ans);
				} while (!YES(ans) && !NO(ans));
				if (NO(ans))
					go = 0;
			} else
				printf("  \nThe current data in block0 of '%s%d' is INVALID\n", newtype, newdrive);
		}
		if (go) {
			if (strcmp(curtype, newtype) == 0 && curdrive == newdrive || b0.b_magic != MAGIC)
				config();
			clearvd();
			getvd();
			do {
				printf("\nOk to write (y or n)? ");
				answer(ans, sizeof ans);
			} while (!YES(ans) && !NO(ans));
			if (YES(ans)) {
				if (opendrive(newtype, newdrive) == -1)
					exit(-1);
				wrblock(fd);
				close(fd);
			}
		}
		more();
	}
	exit(0);
}

/* an answer of less than n characters; at the end of the input wbz ends */
answer(p, n)
char *p;
{
	int c, i;

	for (;;) {
		for (i = 0; (c = getchar()) != '\n'; i++) {
			if (c == EOF) {
				printf("\nwbz: no answer\n");
				exit(1);
			}
			if (i < n - 1)
				p[i] = c;
		}
		if (i < n)
			break;
		printf("Error: more than %d characters, again: ", n - 1);
	}
	p[i] = '\0';
}

/* a number, asked for until it is one */
long
asknum(what)
char *what;
{
	long n;
	char buf[10];

	for (;;) {
		printf("%s", what);
		answer(buf, sizeof buf);
		if (buf[0] != '\0' && (n = lnum(buf)) != -1)
			return(n);
		printf("    Error: invalid response!\n");
	}
}

more()
{
	char ans[10];

	do {
		printf("\nDo you have more drives to configure (y or n)? ");
		answer(ans, sizeof ans);
	} while (!YES(ans) && !NO(ans));
	if (NO(ans))
		done = 1;
}

/* the type of a drive to inbuf, in small letters */
gettype(what)
char *what;
{
	int i, new, swap;

	new = strcmp(what, "new") == 0;
	swap = strcmp(what, "swap") == 0;
	for (;;) {
		if (new)
			printf("\nEnter the drive type (md, zd or smd): ");
		else if (swap)
			printf("\nDrive type for 'swap' area (md, zd or smd): ");
		else
			printf("\nDrive type for '%s' filesystem (md, zd or smd): ", what);
		answer(inbuf, sizeof inbuf);
		if (strcmp(inbuf, "MD") == 0 || strcmp(inbuf, "ZD") == 0 || strcmp(inbuf, "SMD") == 0)
			for (i = 0; inbuf[i]; i++)
				inbuf[i] = tolower(inbuf[i]);
		if (strcmp(inbuf, "md") == 0 || strcmp(inbuf, "zd") == 0 || strcmp(inbuf, "smd") == 0)
			return;
		printf("Error: invalid drive type\n");
	}
}

getdrive()
{
	int n;

	for (;;) {
		printf("  drive number (0-%d): ", NDRIVE - 1);
		answer(inbuf, sizeof inbuf);
		n = num(inbuf);
		if (n >= 0 && n <= NDRIVE - 1)
			return(n);
		printf("  Error: drive number must be between 0 and %d\n", NDRIVE - 1);
	}
}

/* what only the drive the system is booted from has: root, swap, pipes, boot */
config()
{
	char ans[10];
	int min;

	b0.b_magic = MAGIC;
	gettype("root");
	strcpy(roottype, inbuf);
	b0.b_rdrive = getdrive();
	b0.b_roffset = asknum("  offset: ");
	min = getminor();
	b0.b_rootdev = b0.b_pipedev = makedev(getmajor(roottype), min);
	gettype("swap");
	strcpy(swaptype, inbuf);
	min = getminor();
	b0.b_swapdev = makedev(getmajor(swaptype), min);
	b0.b_nswap = asknum("  size (in blocks): ");
	do {
		printf("\nWould you like to change the location of the secondary bootstrapper (y or n)? ");
		ans[0] = '\0';
		answer(ans, sizeof ans);
	} while (!YES(ans) && !NO(ans));
	if (YES(ans)) {
		b0.b_bdrive = getdrive();
		b0.b_boffset = asknum("  offset where 'boot' resides: ");
	}
	do {
		printf("\nAre you using the 'root' filesystem for pipes (y or n)? ");
		ans[0] = '\0';
		answer(ans, sizeof ans);
	} while (!YES(ans) && !NO(ans));
	if (NO(ans)) {
		gettype("pipe");
		strcpy(pipetype, inbuf);
		min = getminor("pipe");
		b0.b_pipedev = makedev(getmajor(pipetype), min);
	}
}

getmajor(type)
char *type;
{
	if (strcmp(type, "md") == 0)
		return(10);
	else if (strcmp(type, "zd") == 0)
		return(0);
	else
		return(8);
}

getminor(what)
char *what;
{
	int n;
	char buf[10];

	for (;;) {
		printf("  minor device number (0-%d): ", NMINOR - 1);
		answer(buf, sizeof buf);
		n = num(buf);
		if (n >= 0 && n < NMINOR)
			return(n);
		printf("  Error: minor number out of range\n");
	}
}

/* the layout of the virtual disks */
getvd()
{
	int i, n;
	char buf[10];

	printf("\n\nDrive: %s   Unit: %d\n", newtype, newdrive);
	for (;;) {
		printf("\n    Number of virtual disks (1-%d): ", NVD);
		answer(buf, sizeof buf);
		n = num(buf);
		printf("\n");
		if (n >= 1 && n <= NVD)
			break;
		printf("    Error: Number of virtual disks must be ");
		printf("between 1 and %d\n", NVD);
	}
	for (i = 0; i < n; i++) {
		printf("%s%d\n", "    virtual disk number: ", i);
		b0.b_vd[i].v_size = asknum("                    size (in blocks): ");
		b0.b_vd[i].v_offset = voffset(i);
		printf("%s", "                    name (8 chars max): ");
		buf[0] = '\0';
		answer(buf, 9);
		strncpy(b0.b_vd[i].v_name, buf, 8);
	}
	do {
		printf("\nDo you wish to see the disk layout (y or n)? ");
		buf[0] = '\0';
		answer(buf, sizeof buf);
	} while (!YES(buf) && !NO(buf));
	if (YES(buf))
		showvd(n, &b0);
}

/* a virtual disk begins behind the one before it */
long
voffset(i)
int i;
{
	if (i == 0)
		return(0L);
	if (b0.b_vd[i].v_size == 0)
		return(0L);
	return(b0.b_vd[i - 1].v_offset + b0.b_vd[i - 1].v_size);
}

showhead(b)
struct block0 *b;
{
	printf("\nboot drive: %d     boot offset: %ld\n", b->b_bdrive, b->b_boffset);
	printf("root drive: %d     root offset: %ld\n", b->b_rdrive, b->b_roffset);
	printf("root device (maj/min): %d %d     pipe device (maj/min): %d %d\n",
	    major(b->b_rootdev), minor(b->b_rootdev), major(b->b_pipedev), minor(b->b_pipedev));
	printf("swap device (maj/min): %d %d     swap size (blocks): %ld\n",
	    major(b->b_swapdev), minor(b->b_swapdev), b->b_nswap);
}

showvd(n, b)
int n;
struct block0 *b;
{
	int i;
	char name[10];

	name[8] = '\0';
	printf("\n  Drive: %s     Unit: %d\n", newtype, newdrive);
	printf("  Disk    Offset            Size           Name\n");
	for (i = 0; i < n; i++) {
		strncpy(name, b->b_vd[i].v_name, 8);
		printf("  %2d     %7D         %7D       %8s\n", i, b->b_vd[i].v_offset, b->b_vd[i].v_size, name);
	}
}

opendrive(type, drive)
char *type;
int drive;
{
	char name[20];

	sprintf(name, "/dev/r%s%d", type, drive * 10);
	if ((fd = open(name, 2)) < 0) {
		printf("Error: Can't open %s\n", name);
		return(-1);
	}
	return(0);
}

rdblock(f, b)
int f;
struct block0 *b;
{
	int n;

	lseek(f, 0L, 0);
	n = read(f, b, BLOCK);
	if (n != BLOCK) {
		printf("Read error!\n");
		exit(-1);
	}
}

wrblock(f)
int f;
{
	int n;

	lseek(f, 0L, 0);
	n = write(f, &b0, BLOCK);
	if (n != BLOCK) {
		printf("Write error\n");
		exit(-1);
	} else
		printf("Block 0 of '%s%d' written ok\n", newtype, newdrive);
}

clearvd()
{
	int i, j;

	for (i = 0; i < NVD; i++) {
		b0.b_vd[i].v_offset = 0;
		b0.b_vd[i].v_size = 0;
		for (j = 0; j < 8; j++)
			b0.b_vd[i].v_name[j] = ' ';
	}
}

/* atol, but -1 for what is no number */
long
lnum(p)
register char *p;
{
	long n;
	char *q;
	register int f;

	n = 0;
	f = 0;
	q = p;
	for (;; p++) {
		switch (*p) {
		case ' ':
		case '\t':
			continue;
		case '-':
			f++;
		case '+':
			p++;
		}
		break;
	}
	do {
		if (*q)
			if (*q < '0' || *q > '9')
				return(-1L);
	} while (*q++);
	while (*p)
		n = n * 10 + *p++ - '0';
	return(f ? -n : n);
}

/* atoi, but -1 for what is no number */
num(p)
register char *p;
{
	char *q;
	register int n, f;

	n = 0;
	f = 0;
	q = p;
	for (;; p++) {
		switch (*p) {
		case ' ':
		case '\t':
			continue;
		case '-':
			f++;
		case '+':
			p++;
		}
		break;
	}
	do {
		if (*q)
			if (*q < '0' || *q > '9')
				return(-1);
	} while (*q++);
	while (*p)
		n = n * 10 + *p++ - '0';
	return(f ? -n : n);
}
