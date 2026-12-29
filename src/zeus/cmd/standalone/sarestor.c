static char sccsid[] = "@[$]sarestor.c\t4.12  07/27/84 19:59:45 - Zilog Inc";

/*
 * sarestor: the stand-alone restor (ZEUS 3.21, file 4 of the installation tape): the dumps of the root and of /usr from the tape
 * onto the disk, with the questions for it.
 *
 * No source is known: written from the binary, whose symbols give the names of the functions and the global variables, and from
 * ../restor.c, which has the functions from getfile on.
 */
#define BITS	8
#define NCACHE	3
#define MAXREC	20		/* the largest blocking factor */

#include <sys/param.h>
#include <sys/inode.h>
#include <sys/ino.h>
#include <sys/fblk.h>
#include <sys/filsys.h>
#include <sys/dir.h>
#include <sys/conf.h>
#include <sys/block0.h>
#include <dumprestor.h>

#define	MWORD(m,i) (m[(unsigned)(i-1)/MLEN])
#define	MBIT(i)	(1<<((unsigned)(i-1)%MLEN))
#define	BIS(i,w)	(MWORD(w,i) |=  MBIT(i))
#define	BIC(i,w)	(MWORD(w,i) &= ~MBIT(i))
#undef	BIT			/* of block0.h */
#define	BIT(i,w)	(MWORD(w,i) & MBIT(i))

#define	CTFMF	6		/* ioctl of the tape: over file marks */
#define	NDEV	7
#define	SMD	1		/* d_type, as the switches of the CPU board */
#define	MD	2
#define	ZD	3

struct	filsys	sblock;

int	first_time_read = 1;	/* the first read tells the blocking factor */
int	blockfactor = MAXREC;

int	fi;
ino_t	ino, maxi, curino;

int	mt;
char	*magtape = "tape";
char	mbuf[20] = "ct(0,5)";	/* the first dump of the tape */
char	place[30];
int	eflag;

int	volno = 1;

struct dinode tino, dino;
daddr_t	taddr[NADDR];

daddr_t	curbno;

short	dumpmap[MSIZ];
short	clrimap[MSIZ];

int bct = MAXREC+1;
char tbf[MAXREC*BSIZE];

struct	cache {
	daddr_t	c_bno;
	int	c_time;
	char	c_block[BSIZE];
} cache[NCACHE];
int	curcache;

struct {
	char	*d_name;
	char	d_type;
	int	d_size;		/* what the driver says: megabytes */
	char	*d_off;		/* the offset of the root */
	int	d_root;		/* the root has a second dump */
	int	d_usr;		/* /usr has a second dump */
} dev_tbl[NDEV] = {
	{ "md",  MD,   15,  "7000", 0, 0 },
	{ "md",  MD,   14,  "7000", 0, 0 },
	{ "md",  MD,   26, "15200", 1, 1 },
	{ "md",  MD,   41, "15200", 1, 1 },
	{ "smd", SMD,  64, "15200", 1, 1 },
	{ "smd", SMD, 128, "15200", 1, 1 },
	{ "zd",  ZD,    0, "15200", 1, 1 }
};

union	block0 blk0;

/* block 0 for the standard places */
struct {
	struct b0_info info;
	char	pad[BSIZE - sizeof(struct b0_info)];
} std_blk0 = {
	{ BLK0MAGIC, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0,
	{ { 0, 0, "usr" }, { 0, 0, "swap" }, { 0, 0, "root" }, { 0, 0, "tmp" }, { 0, 0, "z" } } }
};

/* the sizes of the virtual disks, in the order of dev_tbl */
struct {
	int	s_usr, s_swap, s_root, s_tmp;
	long	s_z;
} std_tbl[NDEV] = {
	{  5000, 2000, 6000, 4000,  11968 },
	{  5000, 2000, 6000, 4000,  11968 },
	{ 12000, 3200, 8000, 4000,  26520 },
	{ 12000, 3200, 8000, 4000,  57154 },
	{ 12000, 3200, 8000, 4000, 104736 },
	{ 12000, 3200, 8000, 4000, 234944 },
	{ 12000, 3200, 8000, 4000,  30400 }
};

int	blk0flag = 0;		/* the places are those of block 0 */
int	root_flag = 0;
int	usr_flag = 0;
char	boot_dev[4];
char	root_dev[4];
char	root_unit[2] = "0";
char	root_off[8];
char	usr_dev[4];
char	usr_unit[2] = "0";
char	usr_off[8] = "0";
char	usr_disk[20] = "";
char	root_disk[20] = "";
char	sysbuf[10];
unsigned syscon = 3;
int	found = 0;
int	fd, size;
int	index;			/* the disk in dev_tbl */

char	*itoa(), *ltoa(), *get_type();
long	lseek();
daddr_t	balloc(), bmap();

#define	YES	(sysbuf[0] == 'y')
#define	NO	(sysbuf[0] == 'n')

main(argc, argv)
char *argv[];
{
	register i;
	char unit[2];
	char *p;

	do
		printf("\nWill you be restoring from a factory-supplied Zilog release tape (y or n)? ");
	while (get_answer() == 0);
	if (NO)
		custom();
	do
		printf("\nDo you want instructions (y or n)? ");
	while (get_answer() == 0);
	if (YES) {
		printf("\nThis program builds filesystems from a release tape. It asks a series of \n");
		printf("questions to find out which filesystems you want to restor from what cartridge\n");
		printf("tape drive.\n\n");
		printf("The program displays its information for the drive type, unit number and\n");
		printf("offset for building each filesystem.  It will wait for a response\n");
		printf("from you.  A RETURN means that the display is correct; otherwise the\n");
		printf("program will change the parameter to the one you enter.\n\n");
		printf("The program reads some switches on the cpu board to determine the type\n");
		printf("of disk to which it will be restoring.\n");
		printf("When a yes/no answer is required, the only acceptable 'yes' answer is\n");
		printf("a 'y' as the first character.  A definite 'no' is given by an 'n'\n");
		printf("as the first character.  On any other response, the question repeats.\n\n");
	}
	get_sys();
	syscon = (syscon & 0xC0) >> 6;
	switch (syscon) {
	case ZD:
		for (i = 0; i < NDEV; i++)
			if (dev_tbl[i].d_type == ZD) {
				index = i;
				found++;
				break;
			}
		if (found == 0) {
			printf("sarestor: Can't find this type of ZD disk in table\n");
			exit(-1);
		}
		break;
	case MD:
		fd = open("md(0,0)", 0);
		size = ioctl(fd, 0);
		for (i = 0; i < NDEV; i++)
			if (dev_tbl[i].d_type == MD && dev_tbl[i].d_size == size) {
				index = i;
				found++;
				close(fd);
				break;
			}
		if (found == 0) {
			printf("sarestor: Can't find this type of MD disk in table\n");
			exit(-1);
		}
		break;
	case SMD:
		fd = open("smd(0,0)", 0);
		size = ioctl(fd, 0);
		for (i = 0; i < NDEV; i++)
			if (dev_tbl[i].d_type == SMD && dev_tbl[i].d_size == size) {
				index = i;
				found++;
				close(fd);
				break;
			}
		if (found == 0) {
			printf("sarestor: Can't find this type of SMD disk in table\n");
			exit(-1);
		}
		break;
	default:
		printf("sarestor: CPU switches don't match any supported disk type\n");
		exit(-1);
	}
	strcpy(root_dev, dev_tbl[index].d_name);
	strcpy(usr_dev, dev_tbl[index].d_name);
	strcpy(root_off, dev_tbl[index].d_off);
	do
		printf("Do you want to use the configuration information in block 0 (y or n)? ");
	while (get_answer() == 0);
	if (YES) {
		blk0flag = 1;
		strcpy(boot_dev, usr_dev);
		read_blk(boot_dev, &blk0);
		if (blk0.info.b0_MAGIC != BLK0MAGIC) {
			printf("Error: Configuration info on %s0 is INVALID!!\n", boot_dev);
			printf("\nStandalone wbz must be run BEFORE you can use the configuration information\n");
			exit(-1);
		}
		p = get_type(major(blk0.info.b0_rdev));
		strcpy(root_dev, p);
		p = itoa(blk0.info.b0_rdrv);
		strcpy(root_unit, p);
		p = ltoa(blk0.info.b0_roff);
		strcpy(root_off, p);
	}
	do
		printf("Do you want to restor the root filesystem (y or n)? ");
	while (get_answer() == 0);
	if (YES)
		root_flag++;
	do
		printf("Do you want to restor the /usr filesystem (y or n)? ");
	while (get_answer() == 0);
	if (YES)
		usr_flag++;
	if (root_flag == 0 && usr_flag == 0)
		exit(0);
	if (root_flag) {
		printf("Restoring the root filesystem onto\n");
		do
			printf("                           %s type disk: ", root_dev);
		while (change(root_dev, sizeof root_dev, 1) == 0);
		do
			printf("                              disk unit %s: ", root_unit);
		while (change(root_unit, sizeof root_unit, 0) == 0);
		do
			printf("                              offset %s: ", root_off);
		while (change(root_off, sizeof root_off, 0) == 0);
	}
	if (usr_flag) {
		if (blk0flag)
			find_usroff();
		printf("Restoring the /usr filesystem onto\n");
		do
			printf("                           %s type disk: ", usr_dev);
		while (change(usr_dev, sizeof usr_dev, 1) == 0);
		do
			printf("                              disk unit %s: ", usr_unit);
		while (change(usr_unit, sizeof usr_unit, 0) == 0);
		do
			printf("                              offset %s: ", usr_off);
		while (change(usr_off, sizeof usr_off, 0) == 0);
	}
	strcat(root_disk, root_dev);
	strcat(root_disk, "(");
	strcat(root_disk, root_unit);
	strcat(root_disk, ",");
	strcat(root_disk, root_off);
	strcat(root_disk, ")");
	strcat(usr_disk, usr_dev);
	strcat(usr_disk, "(");
	strcat(usr_disk, usr_unit);
	strcat(usr_disk, ",");
	strcat(usr_disk, usr_off);
	strcat(usr_disk, ")");
	do {
		do {
			printf("Tape unit number? ");
			gets(sysbuf, sizeof sysbuf);
		} while (sysbuf[0] < '0' || sysbuf[0] > '3');
		mbuf[3] = sysbuf[0];
	} while ((mt = open(mbuf, 0)) == -1);
	unit[0] = mbuf[3];
	unit[1] = '\0';
	printf("\nRestoring from tape drive #%s\n", unit);
	if (root_flag) {
		printf("Onto device %s:\n", root_disk);
		printf("   Common / filesystem\n");
		if (dev_tbl[index].d_root)
			printf("   Special / for %s type disk\n", root_dev);
	}
	if (usr_flag) {
		printf("Onto device %s:\n", usr_disk);
		printf("   Common /usr filesystem\n");
		if (dev_tbl[index].d_usr)
			printf("   Special /usr for %s type disk\n", usr_dev);
	}
	for (;;) {
		do
			printf("OK to restor (y or n)? ");
		while (get_answer() == 0);
		if (!NO)
			break;
		printf("Restor aborted\n");
		exit(1);
	}
	if (root_flag) {
		volno = 1;
		if ((fi = open(root_disk, 2)) < 0) {
			printf("Can't open disk device %s, restor aborts.\n", root_disk);
			exit(1);
		}
		printf("Restoring / filesystem.\n");
		doit('r', 1, 0);
		if (dev_tbl[index].d_root) {
			/* odd form: a for loop has its test at another place */
			i = 1;
			goto test;
skip:
			ioctl(mt, CTFMF, 1);
			i++;
test:
			if (i <= dev_tbl[index].d_root)
				goto skip;
			doit('r', 1, 0);
			if (usr_flag)
				for (i = 1; i <= 1 - dev_tbl[index].d_root + 1; i++)
					ioctl(mt, CTFMF, 1);
		} else if (usr_flag)
			for (i = 1; i <= 2; i++)
				ioctl(mt, CTFMF, 1);
		close(fi);
		printf("Done.\n");
	} else if (usr_flag)
		for (i = 1; i <= 2; i++)
			ioctl(mt, CTFMF, 1);
	if (usr_flag) {
		if ((fi = open(usr_disk, 2)) < 0) {
			printf("Can't open disk device %s, restor aborts.\n", usr_disk);
			exit(1);
		}
		printf("Restoring /usr filesystem.\n");
		doit('r', 1, 0);
		if (dev_tbl[index].d_usr) {
			for (i = 1; i <= dev_tbl[index].d_usr; i++)
				ioctl(mt, CTFMF, 1);
			doit('r', 1, 0);
		}
		close(fi);
		printf("Done.\n");
	}
	if (blk0flag == 0) {
		if (strcmp(root_unit, "0") == 0 && strcmp(root_off, dev_tbl[index].d_off) == 0 &&
		    strcmp(usr_unit, "0") == 0 && strcmp(usr_off, "0") == 0) {
			do
				printf("Do you want the configuration information written in block 0 (y or n)? ");
			while (get_answer() == 0);
			if (YES)
				write_blk0();
		} else {
			printf("Be sure to run standalone wbz for your configuration\n");
			exit(0);
		}
	}
}

/* the name of a disk from its major number */
char *
get_type(dev)
register dev;
{
	if (dev == 0)
		return("zd");
	if (dev == 10)
		return("md");
	if (dev == 8)
		return("smd");
	printf("Error: Invalid device!\n");
	exit(-1);
}

/* an answer in the place of the value p of n bytes, nothing typed: it stays. 0: no type of a disk, no number */
change(p, n, type)
char *p;
int n, type;
{
	register char *q;

	gets(place, sizeof place);
	if (place[0] == '\0')
		return(1);
	if (type) {
		if (get_major(place) == -1)
			return(0);
	} else
		for (q = place; *q; q++)
			if (*q < '0' || *q > '9' || q - place >= n - 1)
				return(0);
	strcpy(p, place);
	return(1);
}

/* 1: the answer in sysbuf is y or n */
get_answer()
{
	gets(sysbuf, sizeof sysbuf);
	if (YES || NO)
		return(1);
	return(0);
}


/* the dump at the place of the tape into the file system fi */
doit(command, argc, argv)
char	command;
int	argc;
char	*argv[];
{
	register i;
	int	rstrfile(), rstrskip();
	register struct dinode *ip, *ip1;

	magtape = mbuf;
	switch(command) {
	case 'r':
	case 'R':
		dread((daddr_t)1, (char *)&sblock, sizeof(sblock));
		maxi = (sblock.s_isize-2)*INOPB;
		if (readhdr(&spcl) == 0) {
			printf("Missing volume record\n");
			exit(1);
		}
		if (checkvol(&spcl, volno) == 0) {
			printf("Tape is not volume %d\n", volno);
			exit(1);
		}
		gethead(&spcl);
		for (;;) {
ragain:
			if (ishead(&spcl) == 0) {
				printf("Missing header block\n");
				while (gethead(&spcl) == 0)
					;
				eflag++;
			}
			if (checktype(&spcl, TS_END) == 1) {
				upkeep(&sblock, fi);
				dwrite( (daddr_t) 1, (char *) &sblock);
				flsht();
				return;
			}
			if (checktype(&spcl, TS_CLRI) == 1) {
				readbits(clrimap);
				for (ino = 1; ino <= maxi; ino++)
					if (BIT(ino, clrimap) == 0) {
						getdino(ino, &tino);
						if (tino.di_mode == 0)
							continue;
						itrunc(&tino);
						clri(&tino);
						putdino(ino, &tino);
					}
				upkeep(&sblock, fi);
				dwrite( (daddr_t) 1, (char *) &sblock);
				goto ragain;
			}
			if (checktype(&spcl, TS_BITS) == 1) {
				readbits(dumpmap);
				goto ragain;
			}
			if (checktype(&spcl, TS_INODE) == 0) {
				printf("Unknown header type\n");
				eflag++;
				gethead(&spcl);
				goto ragain;
			}
			ino = spcl.c_inumber;
			if (eflag)
				printf("Resynced at inode %u\n", ino);
			eflag = 0;
			if (ino > maxi) {
				printf("%u: ilist too small\n", ino);
				gethead(&spcl);
				goto ragain;
			}
			dino = spcl.c_dinode;
			getdino(ino, &tino);
			curbno = 0;
			itrunc(&tino);
			clri(&tino);
			for (i = 0; i < NADDR; i++)
				taddr[i] = 0;
			l3tol(taddr, dino.di_addr, 1);
			getfile(ino, rstrfile, rstrskip, dino.di_size);
			ip = &tino;
			ltol3(ip->di_addr, taddr, NADDR);
			ip1 = &dino;
			ip->di_mode = ip1->di_mode;
			ip->di_nlink = ip1->di_nlink;
			ip->di_uid = ip1->di_uid;
			ip->di_gid = ip1->di_gid;
			ip->di_size = ip1->di_size;
			ip->di_atime = ip1->di_atime;
			ip->di_mtime = ip1->di_mtime;
			ip->di_ctime = ip1->di_ctime;
			putdino(ino, &tino);
		}
	}
}

/*
 * Do the file extraction, calling the supplied functions
 * with the blocks
 */
getfile(n, f1, f2, size)
ino_t	n;
int	(*f2)(), (*f1)();
long	size;
{
	register i, notfirst;
	struct spcl addrblock;
	char buf[BSIZE];

	addrblock = spcl;
	curino = n;
	notfirst = 0;
	for (;;) {
		if (notfirst) {
			if (gethead(&addrblock) == 0) {
				printf("Missing address (header) block\n");
				goto eloop;
			}
			if (checktype(&addrblock, TS_ADDR) == 0) {
				spcl = addrblock;
				curino = 0;
				return;
			}
		}
		notfirst = 1;
		for (i = 0; i < addrblock.c_count; i++) {
			if (addrblock.c_block.c_addr[i]) {
				readtape(buf);
				(*f1)(buf, size > BSIZE ? (long) BSIZE : size);
			}
			else {
				clearbuf(buf);
				(*f2)(buf, size > BSIZE ? (long) BSIZE : size);
			}
			if ((size -= BSIZE) <= 0) {
eloop:
				while (gethead(&spcl) == 0)
					;
				if (checktype(&spcl, TS_ADDR) == 1)
					goto eloop;
				curino = 0;
				return;
			}
		}
	}
}

/* block 0 of unit 0 */
read_blk(dev, buf)
char *dev;
char *buf;
{
	int fd, n;
	char name[10];

	strcpy(name, dev);
	strcat(name, "(0,0)");
	if ((fd = open(name, 0)) < 0) {
		printf("Can't open default boot device\n");
		exit(-1);
	}
	lseek(fd, 0L, 0);
	if ((n = read(fd, buf, BSIZE)) != BSIZE) {
		printf("Read error on default boot device\n");
		exit(-1);
	}
}

/*
 * Read the tape
 */
readtape(b)
char *b;
{
	register i;

	if (bct >= blockfactor) {
		for (i = 0; i < blockfactor; i++)
			((struct spcl *)&tbf[i*BSIZE])->c_magic = 0;
		bct = 0;
		i = read(mt, tbf, blockfactor*BSIZE);
		if (first_time_read && i >= BSIZE) {
			blockfactor = i/BSIZE;
			first_time_read = 0;
		}
		if (i < 0) {
			printf("Tape read error: inode %u\n", curino);
			eflag++;
			for (i = 0; i < blockfactor; i++)
				clearbuf(&tbf[i*BSIZE]);
		}
	}
	copy(&tbf[(bct++*BSIZE)], b, BSIZE);
}

flsht()
{
	bct = blockfactor+1;
}

copy(f, t, s)
register char *f, *t;
{
	register i;

	i = s;
	do
		*t++ = *f++;
	while (--i);
}

clearbuf(cp)
register char *cp;
{
	register i;

	i = BSIZE;
	do
		*cp++ = 0;
	while (--i);
}

/*
 * read/write a disk block, be sure to update the buffer
 * cache if needed.
 */
dwrite(bno, b)
daddr_t	bno;
char	*b;
{
	register i;

	for (i = 0; i < NCACHE; i++) {
		if (cache[i].c_bno == bno) {
			copy(b, cache[i].c_block, BSIZE);
			cache[i].c_time = 0;
			break;
		}
		else
			cache[i].c_time++;
	}
	lseek(fi, bno*BSIZE, 0);
	if(write(fi, b, BSIZE) != BSIZE) {
		printf("disk write error %D\n", bno);
		exit(1);
	}
}

dread(bno, buf, cnt)
daddr_t bno;
char *buf;
{
	register i, j;

	j = 0;
	for (i = 0; i < NCACHE; i++) {
		if (++curcache >= NCACHE)
			curcache = 0;
		if (cache[curcache].c_bno == bno) {
			copy(cache[curcache].c_block, buf, cnt);
			cache[curcache].c_time = 0;
			return;
		}
		else {
			cache[curcache].c_time++;
			if (cache[j].c_time < cache[curcache].c_time)
				j = curcache;
		}
	}

	lseek(fi, bno*BSIZE, 0);
	if (read(fi, cache[j].c_block, BSIZE) != BSIZE) {
		printf("read error %D\n", bno);
		exit(1);
	}
	copy(cache[j].c_block, buf, cnt);
	cache[j].c_time = 0;
	cache[j].c_bno = bno;
}

/*
 * the inode manipulation routines. Like the system.
 *
 * clri zeros the inode
 */
clri(ip)
struct dinode *ip;
{
	int i, *p;
	i = sizeof(struct dinode)/sizeof(int);
	p = (int *)ip;
	do
		*p++ = 0;
	while(--i);
}

/*
 * itrunc/tloop/bfree free all of the blocks pointed at by the inode
 */
itrunc(ip)
register struct dinode *ip;
{
	register i;
	daddr_t bn, iaddr[NADDR];

	if (ip->di_mode == 0)
		return;
	i = ip->di_mode & IFMT;
	if (i != IFDIR && i != IFREG)
		return;
	l3tol(iaddr, ip->di_addr, NADDR);
	for(i=NADDR-1;i>=0;i--) {
		bn = iaddr[i];
		if(bn == 0) continue;
		switch(i) {

		default:
			bfree(bn);
			break;

		case NADDR-3:
			tloop(bn, 0, 0);
			break;

		case NADDR-2:
			tloop(bn, 1, 0);
			break;

		case NADDR-1:
			tloop(bn, 1, 1);
		}
	}
	ip->di_size = 0;
}

tloop(bn, f1, f2)
daddr_t	bn;
int	f1, f2;
{
	register i;
	daddr_t nb;
	union {
		char	data[BSIZE];
		daddr_t	indir[NINDIR];
	} ibuf;

	dread(bn, ibuf.data, BSIZE);
	for(i=NINDIR-1;i>=0;i--) {
		nb = ibuf.indir[i];
		if(nb) {
			if(f1)
				tloop(nb, f2, 0);
			else
				bfree(nb);
		}
	}
	bfree(bn);
}

bfree(bn)
daddr_t	bn;
{
	register i;
	union {
		char	data[BSIZE];
		struct	fblk frees;
	} fbuf;

	if(sblock.s_nfree >= NICFREE) {
		fbuf.frees.df_nfree = sblock.s_nfree;
		for(i=0;i<NICFREE;i++)
			fbuf.frees.df_free[i] = sblock.s_free[i];
		sblock.s_nfree = 0;
		dwrite(bn, fbuf.data);
	}
	sblock.s_free[sblock.s_nfree++] = bn;
}

/*
 * allocate a block off the free list.
 */
daddr_t
balloc()
{
	daddr_t	bno;
	register i;
	static char zeroes[BSIZE];
	union {
		char	data[BSIZE];
		struct	fblk frees;
	} fbuf;

	if(sblock.s_nfree == 0 || (bno=sblock.s_free[--sblock.s_nfree]) == 0) {
		printf("Out of space\n");
		exit(1);
	}
	if(sblock.s_nfree == 0) {
		dread(bno, fbuf.data, BSIZE);
		sblock.s_nfree = fbuf.frees.df_nfree;
		for(i=0;i<NICFREE;i++)
			sblock.s_free[i] = fbuf.frees.df_free[i];
	}
	dwrite(bno, zeroes);
	return(bno);
}

/*
 * map a block number into a block address, ensuring
 * all of the correct indirect blocks are around. Allocate
 * the block requested.
 */
daddr_t
bmap(iaddr, bn)
daddr_t	iaddr[NADDR];
daddr_t	bn;
{
	register i;
	int j, sh;
	daddr_t nb, nnb;
	daddr_t indir[NINDIR];

	/*
	 * blocks 0..NADDR-4 are direct blocks
	 */
	if(bn < NADDR-3) {
		iaddr[bn] = nb = balloc();
		return(nb);
	}

	/*
	 * addresses NADDR-3, NADDR-2, and NADDR-1
	 * have single, double, triple indirect blocks.
	 * the first step is to determine
	 * how many levels of indirection.
	 */
	sh = 0;
	nb = 1;
	bn -= NADDR-3;
	for(j=3; j>0; j--) {
		sh += NSHIFT;
		nb <<= NSHIFT;
		if(bn < nb)
			break;
		bn -= nb;
	}
	if(j == 0) {
		return((daddr_t)0);
	}

	/*
	 * fetch the address from the inode
	 */
	if((nb = iaddr[NADDR-j]) == 0) {
		iaddr[NADDR-j] = nb = balloc();
	}

	/*
	 * fetch through the indirect blocks
	 */
	for(; j<=3; j++) {
		dread(nb, (char *)indir, BSIZE);
		sh -= NSHIFT;
		i = (bn>>sh) & NMASK;
		nnb = indir[i];
		if(nnb == 0) {
			nnb = balloc();
			indir[i] = nnb;
			dwrite(nb, (char *)indir);
		}
		nb = nnb;
	}
	return(nb);
}

/*
 * read the tape into buf, then return whether or
 * or not it is a header block.
 */
gethead(buf)
struct spcl *buf;
{
	readtape((char *)buf);
	if (buf->c_magic != MAGIC || checksum((int *) buf) == 0)
		return(0);
	return(1);
}

/*
 * return whether or not the buffer contains a header block
 */
ishead(buf)
struct spcl *buf;
{
	if (buf->c_magic != MAGIC || checksum((int *) buf) == 0)
		return(0);
	return(1);
}

checktype(b, t)
struct	spcl *b;
int	t;
{
	return(b->c_type == t);
}

checksum(b)
int *b;
{
	register i, j;

	j = BSIZE/sizeof(int);
	i = 0;
	do
		i += *b++;
	while (--j);
	if (i != CHECKSUM) {
		printf("Checksum error %o\n", i);
		return(0);
	}
	return(1);
}

checkvol(b, t)
struct spcl *b;
int t;
{
	if (b->c_volume == t)
		return(1);
	return(0);
}

readhdr(b)
struct	spcl *b;
{
	if (gethead(b) == 0)
		return(0);
	if (checktype(b, TS_TAPE) == 0)
		return(0);
	return(1);
}

/*
 * put the data of a file into the file system
 */
rstrfile(b, s)
char *b;
long s;
{
	daddr_t d;

	d = bmap(taddr, curbno);
	dwrite(d, b);
	curbno += 1;
}

rstrskip(b, s)
char *b;
long s;
{
	curbno += 1;
}

/*
 * read/write an inode from the disk
 */
getdino(inum, b)
ino_t	inum;
struct	dinode *b;
{
	daddr_t	bno;
	char buf[BSIZE];

	bno = (ino - 1)/INOPB;
	bno += 2;
	dread(bno, buf, BSIZE);
	copy(&buf[((inum-1)%INOPB)*sizeof(struct dinode)], (char *) b, sizeof(struct dinode));
}

putdino(inum, b)
ino_t	inum;
struct	dinode *b;
{
	daddr_t bno;
	char buf[BSIZE];

	bno = ((ino - 1)/INOPB) + 2;
	dread(bno, buf, BSIZE);
	copy((char *) b, &buf[((inum-1)%INOPB)*sizeof(struct dinode)], sizeof(struct dinode));
	dwrite(bno, buf);
}

/*
 * read a bit mask from the tape into m.
 */
readbits(m)
short	*m;
{
	register i;

	i = spcl.c_count;

	while (i--) {
		readtape((char *) m);
		m += (BSIZE/(MLEN/BITS));
	}
	while (gethead(&spcl) == 0)
		;
}

/* a tape that is not of Zilog: one dump, from and to what is typed */
custom()
{
	char disk[50];

	do {
		printf("Tape? ");
		gets(mbuf, sizeof mbuf);
	} while ((mt = open(mbuf, 0)) == -1);
	magtape = mbuf;
	do {
		printf("Disk? ");
		gets(disk, sizeof disk);
	} while ((fi = open(disk, 2)) == -1);
	printf("Last chance before scribbling on disk ");
	while (getchar() != '\n');
	doit('r', 1, 0);
	printf("Be sure to run standalone wbz for your configuration\n");
	exit(0);
}

/* the offset of /usr from block 0 */
find_usroff()
{
	int i;
	char *p;

	for (i = 0; i < MAXFS; i++)
		if (strcmp(blk0.info.b0_vfs[i].vd_nam, "usr") == 0) {
			p = ltoa(blk0.info.b0_vfs[i].vd_blkoff);
			strcpy(usr_off, p);
			break;
		}
}

get_major(type)
char *type;
{
	if (strcmp(type, "md") == 0)
		return(10);
	if (strcmp(type, "zd") == 0)
		return(0);
	if (strcmp(type, "smd") == 0)
		return(8);
	return(-1);
}

/* block 0 for the standard places: usr, swap, root, tmp, z behind each other */
write_blk0()
{
	register struct b0_info *bp;
	register root, rsize, tmp, f;

	root = std_tbl[index].s_usr + std_tbl[index].s_swap;
	rsize = std_tbl[index].s_root;
	tmp = root + rsize;
	bp = &std_blk0.info;
	bp->b0_roff = bp->b0_vfs[2].vd_blkoff = root;
	bp->b0_rdev = get_major(root_dev) << 8 | 2;
	bp->b0_sdev = get_major(root_dev) << 8 | 1;
	bp->b0_pdev = get_major(root_dev) << 8 | 2;
	bp->b0_ssz = bp->b0_vfs[1].vd_nblocks = std_tbl[index].s_swap;
	bp->b0_vfs[0].vd_nblocks = bp->b0_vfs[1].vd_blkoff = std_tbl[index].s_usr;
	bp->b0_vfs[2].vd_nblocks = rsize;
	bp->b0_vfs[3].vd_blkoff = root + rsize;
	bp->b0_vfs[3].vd_nblocks = std_tbl[index].s_tmp;
	bp->b0_vfs[4].vd_blkoff = tmp + std_tbl[index].s_tmp;
	bp->b0_vfs[4].vd_nblocks = std_tbl[index].s_z;
	if ((f = open(usr_disk, 2)) < 0) {
		printf("Can't open disk device %s\n", usr_disk);
		exit(-1);
	}
	lseek(f, 0L, 0);
	if (write(f, bp, BSIZE) != BSIZE) {
		printf("Can't write block 0\n");
		exit(-1);
	}
	printf("Block 0 of '%s0' written ok\n", usr_dev);
	close(f);
}

/*
 * the counts of the free blocks and inodes in the super block, from the inodes
 */
upkeep(sp, fd)
struct filsys *sp;
{
	char buf[BSIZE];
	struct dinode *ip;
	long used;
	int nino, i, j;
	long off;

	used = 0;
	nino = 0;
	for (i = 0; i < sp->s_isize-2; i++) {
		off = (long)i*BSIZE + 2*BSIZE;
		lseek(fd, off, 0);
		read(fd, buf, BSIZE);
		ip = (struct dinode *)buf;
		used++;
		for (j = 0; j < INOPB; j++, ip++) {
			if (ip->di_nlink) {
				used += (ip->di_size + BSIZE-1) / BSIZE;
				if (ip->di_size > (long)(NADDR-3)*BSIZE)
					calc(ip, &used, fd);
				nino++;
			}
		}
	}
	nino++;
	used += 2;
	sp->s_tfree = sp->s_fsize - used;
	sp->s_tinode = (sp->s_isize-2)*INOPB - nino;
}

/* the indirect blocks of an inode */
calc(ip, used, fd)
struct dinode *ip;
long *used;
{
	char *cp;
	daddr_t bn;

	cp = &ip->di_addr[3*(NADDR-3)];
	l3tol(&bn, cp, 1);
	if (bn)
		indirect(bn, 1, used, fd);
	cp += 3;
	l3tol(&bn, cp, 1, used);
	if (bn)
		indirect(bn, 2, used, fd);
	cp += 3;
	l3tol(&bn, cp, 1);
	if (bn)
		indirect(bn, 3, used, fd);
}

indirect(bn, level, used, fd)
daddr_t bn;
long *used;
{
	daddr_t indir[NINDIR];
	int n, i;

	n = 0;
	lseek(fd, bn*BSIZE, 0);
	read(fd, (char *)indir, BSIZE);
	(*used)++;
	if (level != 1)
		for (i = 0; i < NINDIR; i++)
			if (indir[i])
				indirect(indir[i], level-1, used, fd);
}
