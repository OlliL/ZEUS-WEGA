static char Zid[] = "@[$]restor.c	2.9  08/23/84 14:13:24 - Zilog Inc";
#define MAXINO	3000
#define BITS	8
#define MAXXTR	200
#define NCACHE	3
#define MAXREC	20		/* the largest blocking factor */
#define NFILES	256

#include <stdio.h>
#include <signal.h>
#include <ctype.h>
#include <sys/param.h>
#include <sys/inode.h>
#include <sys/ino.h>
#include <sys/fblk.h>
#include <sys/filsys.h>
#include <sys/dir.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <dumprestor.h>

#define	MWORD(m,i) (m[(unsigned)(i-1)/MLEN])
#define	MBIT(i)	(1<<((unsigned)(i-1)%MLEN))
#define	BIS(i,w)	(MWORD(w,i) |=  MBIT(i))
#define	BIC(i,w)	(MWORD(w,i) &= ~MBIT(i))
#define	BIT(i,w)	(MWORD(w,i) & MBIT(i))

extern int	errno;
extern int	deverr;		/* the error of the device: 6, the end of the tape */

struct	stat	stbuf;
union {
	struct	filsys	fs;
	char	data[BSIZE];	/* it is written as a block */
} super;
#define	sblock	super.fs
int	fi;
ino_t	ino, maxi, curino;

int	mt;
int	ret;
int	nbad = 0;		/* blocks that are no header, one behind the other */
int	first = 1;		/* the first read tells the blocking factor */
int	ntrec = MAXREC;
daddr_t	base = 0;		/* place of drblock in the directory file */
int	dcnt = 0;
char	cartridge[] = "/dev/rct0";
char	tapename[] = "/dev/dumpdev";
char	*magtape = tapename;
int	filenr = 1;		/* which dump of the tape (d) */
char	prog[] = "restor";

char	dirfile[] = "/tmp/rstXXXXXX";

struct {
	ino_t	t_ino;
	daddr_t	t_seekpt;
} inotab[MAXINO];
char	reply[30];
char	line[NFILES];		/* an answer to w */
int	status = 0;
int	badfile;		/* a write to the file failed */
int	hole;			/* the last block of the file is a hole */
long	fsize;
int	ipos;
int	lflag;
int	vflag;
int	wflag;
int	sawino;			/* an inode came where the bit map was expected */
char	newname[NFILES];
int	df, ofile;
daddr_t	seekpt;

#define ONTAPE	1
#define XTRACTD	2
#define XINUSE	4
struct xtrlist {
	ino_t	x_ino;
	char	x_flags;
	char	*x_name;
} xtrlist[MAXXTR];
int	nfiles = 0;

char	name[12];

char	drblock[BSIZE];
int	bpt;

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
char	prefix[BSIZE];

char	*ctime();
char	*index();
char	*mktemp();
long	lseek();
daddr_t	dtell();
long	blocks(), indcnt();
char	*strcpy();
main(argc, argv)
char *argv[];
{
	register char *cp;
	char command = 0;
	int done();

	if (stat(tapename, &stbuf) == -1)
		magtape = cartridge;
	if (argc < 2) {
usage:
		printf("Usage: restor x file file..., restor r filesys, or restor t\n");
		exit(1);
	}
	argv++;
	argc -= 2;
	for (cp = *argv++; *cp; cp++) {
		switch (*cp) {
		case '-':
			break;
		case 'd':
			if (argc < 1)
				goto usage;
			filenr = atoi(*argv++);
			if (filenr < 1) {
				printf("Can't restor from #%d filesystem on the tape!\n", filenr);
				exit(1);
			}
			argc--;
			break;
		case 'f':
			if (argc < 1)
				goto usage;
			magtape = *argv++;
			argc--;
			break;
		case 'l':
			lflag++;
		case 'r':
		case 'R':
		case 't':
		case 'x':
			command = *cp;
			break;
		case 'v':
			vflag++;
			break;
		case 'w':
			wflag++;
			break;
		default:
			printf("Bad key character %c\n", *cp);
			goto usage;
		}
	}
	if (command == 0 || ((command == 'r' || command == 'R') && argc < 1))
		goto usage;

	if (vflag && lflag == 0)
		printf("restor: -l key not specified, verbose option ignored.\n");
	if (command == 'x' || command == 'l') {
		mktemp(dirfile);
		if (signal(SIGINT, done) == SIG_IGN)
			signal(SIGINT, SIG_IGN);
		if (signal(SIGTERM, done) == SIG_IGN)
			signal(SIGTERM, SIG_IGN);

		df = creat(dirfile, 0666);
		if (df < 0) {
			printf("restor: %s - cannot create directory temporary\n", dirfile);
			unlink(dirfile);
			exit(1);
		}
		close(df);
		df = open(dirfile, 2);
	}
	doit(command, argc, argv);
	if (command == 'x' || command == 'l')
		unlink(dirfile);
	exit(status);
}

doit(command, argc, argv)
char	command;
int	argc;
char	*argv[];
{
	extern char *ctime();
	register i, k;
	static int asked = 0;
	char	*np;
	ino_t	d;
	int	xtrfile(), skip();
	int	rstrfile(), rstrskip();
	struct dinode *ip, *ip1;

	if ((mt = open(magtape, 0)) < 0) {
		printf("%s: cannot open tape\n", magtape);
		openerr(magtape);
		if (command == 'x' || command == 'l')
			unlink(dirfile);
		exit(1);
	}
	skipdump();
	switch(command) {
	case 't':
	case 'l':
header:
		if (readhdr(&spcl) == 0) {
			printf("Tape is not a dump tape\n");
			unlink(dirfile);
			exit(1);
		}
		printf("File system: %s\n", spcl.c_block.c_dinfo.c_dev);
		printf("Comments:    %s\n", spcl.c_block.c_dinfo.c_string);
		printf("Dump   date: %s", ctime(&spcl.c_date));
		printf("Dumped from: %s", ctime(&spcl.c_ddate));
		printf("Volume:      %d\n", spcl.c_volume);
		if (command == 't')
			return;
		if (checkvol(&spcl, 1) == 0) {
			flsht();
			close(mt);
			printf("Please insert volume 1 and hit RETURN.\n");
			getans(reply, sizeof(reply));
			if ((mt = open(magtape, 0)) == -1) {
				perror(prog);
				printf("Restor aborts, resubmit.\n");
				quit();
			}
			skipdump();
			command = 'l';
			goto header;
		}
		pass1();
		mseek((daddr_t)0);
		strcpy(prefix, "/");
		printem(prefix, 2);
		if (vflag) {
			int n;

			flsht();
			for (;;) {
				while ((n = gethead(&spcl)) == 0)
					;
				if (checktype(&spcl, TS_INODE) == 1)
					longt(&spcl);
				else if (checktype(&spcl, TS_END) == 1)
					break;
			}
		}
		unlink(dirfile);
		return;
	case 'x':
		if (readhdr(&spcl) == 0) {
			printf("Tape is not a dump tape\n");
			unlink(dirfile);
			exit(1);
		}
		if (checkvol(&spcl, 1) == 0) {
			printf("Please insert volume 1 of the dump and resubmit.\n");
			unlink(dirfile);
			exit(1);
		}
		pass1();  /* This sets the various maps on the way by */
		i = 0;
		printf("Files to be restored:\n");
		while (i < MAXXTR-1 && argc--) {
			int j, found;

			found = 0;
			if ((d = psearch(*argv)) == 0 || BIT(d, dumpmap) == 0) {
				printf("%s: not on this dump\n", *argv++);
				continue;
			}
			nfiles++;
			for (j = 0; i > j; j++) {
				found = 0;
				if (xtrlist[j].x_ino == d) {
					printf("%s is just a link to %s\n", *argv, xtrlist[j].x_name);
					argv++;
					found++;
					break;
				}
			}
			if (!found) {
			xtrlist[i].x_ino = d;
			xtrlist[i].x_flags |= XINUSE;
			if (**argv == '/')
				(*argv)++;
			xtrlist[i].x_name = *argv;
			printf("   %s: inode %u\n", *argv, d);
			argv++;
			i++;
			}
		}
newvol:
		flsht();
		close(mt);
		if (nfiles == 0)
			quit();
		if (asked == 0) {
			printf("\nMount desired volume that contains file or \n");
			printf("the last volume if you aren't sure.\n\n");
			asked = 1;
		} else
			printf("\nFile not found on this tape; please mount another.\n\n");
		printf("Enter volume number (default 1) and hit RETURN when ready to continue: ");
		getans(reply, sizeof(reply));
		if (reply[0] == '\0')
			volno = 1;
		else
			volno = atoi(reply);
		mt = open(magtape, 0);
		printf("\nSearching volume %d\n\n", volno);
		if (volno == 1)
			skipdump();
		if (readhdr(&spcl) == 0) {
			printf("Tape is not dump tape.\n");
			printf("Please mount another tape.\n");
			goto newvol;
		}
rbits:
		sawino = 0;
nextbits:
		while (gethead(&spcl) == 0)
			;
		if (checktype(&spcl, TS_INODE) == 1) {
			sawino = 1;
			goto files;
		}
		if (checktype(&spcl, TS_BITS) == 0)
			goto nextbits;
		readbits(dumpmap);
files:
		i = 0;
		for (k = 0; xtrlist[k].x_flags; k++) {
			if (BIT(xtrlist[k].x_ino, dumpmap)) {
				xtrlist[k].x_flags |= ONTAPE;
				i++;
			}
		}
		while (i > 0) {
again:
			if (ishead(&spcl) == 0)
				while(gethead(&spcl) == 0)
					;
			if (checktype(&spcl, TS_END) == 1) {
				printf("end of tape\n");
checkdone:
				for (k = 0; xtrlist[k].x_flags; k++)
					if ((xtrlist[k].x_flags&XTRACTD) == 0) {
						if (sawino == 1)
							goto rbits;
						goto newvol;
					}
				return;
			}
			if (checktype(&spcl, TS_INODE) == 0) {
				gethead(&spcl);
				goto again;
			}
			d = spcl.c_inumber;
			for (k = 0; xtrlist[k].x_flags; k++) {
				if (d == xtrlist[k].x_ino) {
					printf("Extracting file %s\n", xtrlist[k].x_name);
					if (checkw('x', xtrlist[k].x_name) == 0) {
						i--;
						xtrlist[k].x_flags |= XTRACTD;
						continue;
					}
					if (newname[0])
						np = newname;
					else
						np = xtrlist[k].x_name;
					checkdir(np);
					if ((ofile = creat(np, 0666)) < 0) {
						printf("%s: cannot create file\n", np);
						status = 1;
						xtrlist[k].x_flags |= XTRACTD;
						i--;
						continue;
					}
					chmod(np, spcl.c_dinode.di_mode);
					chown(np, spcl.c_dinode.di_uid, spcl.c_dinode.di_gid);
					fsize = spcl.c_dinode.di_size;
					hole = badfile = 0;
					getfile(d, xtrfile, skip, fsize);
					if (hole && fsize > 0) {	/* the file ends with a hole */
						lseek(ofile, fsize-1, 0);
						if (write(ofile, "", 1) != 1)
							status = 1;
					}
					i--;
					xtrlist[k].x_flags |= XTRACTD;
					close(ofile);
					goto done;
				}
			}
			gethead(&spcl);
done:
			;
		}
		goto checkdone;
	case 'r':
	case 'R':
		if ((fi = open(*argv, 2)) < 0) {
			printf("%s: cannot open\n", *argv);
			exit(1);
		}
		if (command == 'R') {
			printf("Enter starting volume number: ");
			getans(tbf, 20);
			volno = atoi(tbf);
		}
		else
			volno = 1;
		printf("Last chance before scribbling on %s. ", *argv);
		getans(tbf, 20);
		dread((daddr_t)1, super.data, BSIZE);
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
				printf("End of tape\n");
				close(mt);
				setfree(&sblock, fi);
				dwrite( (daddr_t) 1, (char *) &sblock);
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
 * the dump of the tape that d names: the file marks in front of it
 */
skipdump()
{
	if (filenr > 1) {
		ret = ioctl(mt, CTIOFF, filenr-1);
		if (ret < 1) {
			perror(prog);
			printf("There aren't %d filesystems on this tape!\n", filenr);
			quit();
		}
	}
}

/*
 * is the dump on a block device or in a file (lseek), not on a tape?
 */
isblk()
{
	stat(magtape, &stbuf);
	if ((stbuf.st_mode & S_IFMT) == S_IFBLK || (stbuf.st_mode & S_IFMT) == S_IFREG)
		return(1);
	return(0);
}

longt(sp)
struct spcl *sp;
{
	char *cp;

	if (sp->c_dinode.di_nlink == 0)
		return;
	{
		printf("%5d ", sp->c_inumber);
		pmode(sp->c_dinode.di_mode);
		cp = ctime(&sp->c_dinode.di_mtime);
		printf("%3d  %3d/%1d %7D b  %16s", sp->c_dinode.di_nlink,
			sp->c_dinode.di_uid, sp->c_dinode.di_gid, sp->c_dinode.di_size, cp);
	}
}

#define	SUID	04000
#define	SGID	02000
#define	ROWN	0400
#define	WOWN	0200
#define	XOWN	0100
#define	RGRP	040
#define	WGRP	020
#define	XGRP	010
#define	ROTH	04
#define	WOTH	02
#define	XOTH	01
#define	STXT	01000
int	m0[] = { 3, S_IFDIR, 'd', S_IFCHR, 'c', S_IFBLK, 'b', '-' };
int	m1[] = { 1, ROWN, 'r', '-' };
int	m2[] = { 1, WOWN, 'w', '-' };
int	m3[] = { 2, SUID, 's', XOWN, 'x', '-' };
int	m4[] = { 1, RGRP, 'r', '-' };
int	m5[] = { 1, WGRP, 'w', '-' };
int	m6[] = { 2, SGID, 's', XGRP, 'x', '-' };
int	m7[] = { 1, ROTH, 'r', '-' };
int	m8[] = { 1, WOTH, 'w', '-' };
int	m9[] = { 2, STXT, 't', XOTH, 'x', '-' };

int	*m[] = { m0, m1, m2, m3, m4, m5, m6, m7, m8, m9};

pmode(mode)
register mode;
{
	register int **mp;

	for (mp = &m[0]; mp < &m[10];)
		select(*mp++, mode);
}

select(pairp, mode)
int *pairp;
{
	register int n, *ap;

	ap = pairp;
	n = *ap++;
	while (--n>=0 && (mode&*ap++)==0)
		ap++;
	printf("%c", *ap);
}

/*
 * Read the tape, bulding up a directory structure for extraction
 * by name
 */
pass1()
{
	register i;
	struct dinode *ip;
	int	putdir(), null();

	while (gethead(&spcl) == 0) {
		printf("Can't find directory header!\n");
	}
	for (;;) {
		if (checktype(&spcl, TS_BITS) == 1) {
			readbits(dumpmap);
			continue;
		}
		if (checktype(&spcl, TS_CLRI) == 1) {
			readbits(clrimap);
			continue;
		}
		if (checktype(&spcl, TS_INODE) == 0) {
finish:
			flsh();
			flsht();
			if (isblk())
				lseek(mt, 0L, 0);
			else if ((ret = ioctl(mt, CTIOFR, 1)) < 1) {
				perror("ioctl");
				quit();
			}
			return;
		}
		ip = &spcl.c_dinode;
		i = ip->di_mode & IFMT;
		if (i != IFDIR) {
			goto finish;
		}
		if (ipos >= MAXINO) {
			printf("restor: more than %d directories\n", MAXINO);
			quit();
		}
		inotab[ipos].t_ino = spcl.c_inumber;
		inotab[ipos++].t_seekpt = seekpt;
		getfile(spcl.c_inumber, putdir, null, spcl.c_dinode.di_size);
		putent("\000\000/");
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
	register i;
	struct spcl addrblock;
	char buf[BSIZE];
	int notfirst;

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

/*
 * Do the tape i\/o, dealling with volume changes
 * etc..
 */
readtape(b)
char *b;
{
	register i;
	struct spcl tmpbuf;
	static char newsrc[sizeof(reply)];
	if (bct >= ntrec) {
		for (i = 0; i < ntrec; i++)
			((struct spcl *)&tbf[i*BSIZE])->c_magic = 0;
		bct = 0;
		if (first) {
			i = read(mt, tbf, ntrec*BSIZE);
			ntrec = i/BSIZE;
			first = 0;
		} else
			i = read(mt, tbf, ntrec*BSIZE);
		if ((errno == EIO && deverr == 6) || i == 0) {
			errno = 0;
			bct = ntrec + 1;
			volno++;
loop:
			flsht();
			close(mt);
			printf("Mount volume %d on %s or enter new source.\n", volno, magtape);
			printf("Hit RETURN to continue restor.\n");
			getans(reply, sizeof(reply));
			if (reply[0])
				magtape = strcpy(newsrc, reply);
			if ((mt = open(magtape, 0)) == -1) {
				printf("Cannot open tape!\n");
				goto loop;
			}
			if (readhdr(&tmpbuf) == 0) {
				printf("Not a dump tape.Try again\n");
				goto loop;
			}
			if (checkvol(&tmpbuf, volno) == 0) {
				printf("Wrong tape. Try again\n");
				goto loop;
			}
			printf("Restore continues on %s\n", magtape);
			readtape(b);
			return;
		}
		if (i < 0) {
			printf("Tape read error: inode %u\n", curino);
			perror(prog);
			eflag++;
			for (i = 0; i < ntrec; i++)
				clearbuf(&tbf[i*BSIZE]);
		}
	}
	copy(&tbf[(bct++*BSIZE)], b, BSIZE);
}

flsht()
{
	bct = ntrec+1;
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
 * Put and get the directory entries from the compressed
 * directory file
 */
getent(bf)
register char *bf;
{
	register i;

	for (i = 0; i < sizeof(ino_t); i++)
		*bf++ = readc();
	for (i = 0; i < DIRSIZ; i++)
		if ((*bf++ = readc()) == 0)
			return;
	return;
}

mseek(pt)
daddr_t pt;
{
	bpt = BSIZE;
	base = lseek(df, pt, 0) - BSIZE;
	dcnt = BSIZE;
}

/* the place in the directory file */
daddr_t
dtell()
{
	return(bpt + base);
}

readc()
{
	if (bpt >= BSIZE) {
		base += dcnt;
		dcnt = read(df, drblock, BSIZE);
		bpt = 0;
	}
	return(drblock[bpt++]);
}

putent(cp)
char	*cp;
{
	register i;

	for (i = 0; i < sizeof(ino_t); i++)
		writec(*cp++);
	for (i = 0; i < DIRSIZ; i++) {
		writec(*cp);
		if (*cp++ == 0)
			return;
	}
	return;
}

/*
 * read/write te directory file
 */
writec(c)
char c;
{
	drblock[bpt++] = c;
	seekpt++;
	if (bpt >= BSIZE) {
		bpt = 0;
		base += dcnt;
		dcnt = write(df, drblock, BSIZE);
	}
}

flsh()
{
	write(df, drblock, bpt+1);
}

/*
 * search the directory inode ino
 * looking for entry cp
 */
ino_t
search(inum, cp)
ino_t	inum;
char	*cp;
{
	register i;
	struct direct dir;

	for (i = 0; i < MAXINO; i++)
		if (inotab[i].t_ino == inum) {
			goto found;
		}
	return(0);
found:
	mseek(inotab[i].t_seekpt);
	do {
		getent((char *)&dir);
		if (direq(dir.d_name, "/"))
			return(0);
	} while (direq(dir.d_name, cp) == 0);
	return(dir.d_ino);
}

/*
 * Search the directory tree rooted at inode 2
 * for the path pointed at by n
 */
psearch(n)
char	*n;
{
	register char *cp, *cp1;
	char c;

	ino = 2;
	if (*(cp = n) == '/')
		cp++;
next:
	cp1 = cp + 1;
	while (*cp1 != '/' && *cp1)
		cp1++;
	c = *cp1;
	*cp1 = 0;
	ino = search(ino, cp);
	if (ino == 0) {
		*cp1 = c;
		return(0);
	}
	*cp1 = c;
	if (c == '/') {
		cp = cp1+1;
		goto next;
	}
	return(ino);
}

direq(s1, s2)
register char *s1, *s2;
{
	register i;

	for (i = 0; i < DIRSIZ; i++)
		if (*s1++ == *s2) {
			if (*s2++ == 0)
				return(1);
		} else
			return(0);
	return(1);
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
		fprintf(stderr, "disk write error %ld\n", bno);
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
		printf("read error %ld\n", bno);
		exit(1);
	}
	copy(cache[j].c_block, buf, cnt);
	cache[j].c_time = 0;
	cache[j].c_bno = bno;
}

/*
 * the inode manpulation routines. Like the system.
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

	clearbuf(fbuf.data);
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
		fprintf(stderr, "Out of space.\n");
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
	if (buf->c_magic != MAGIC || goodtype(buf) == 0 || checksum((int *) buf) == 0) {
		nbad++;
		return(0);
	}
	nbad = 0;
	return(1);
}

/*
 * return whether or not the buffer contains a header block
 */
ishead(buf)
struct spcl *buf;
{
	if (buf->c_magic != MAGIC)
		goto bad;
	if (goodtype(buf) == 0 || checksum((int *) buf) == 0) {
bad:
		return(0);
	}
	return(1);
}

checktype(b, t)
struct	spcl *b;
int	t;
{
	return(b->c_type == t);
}


goodtype(b)
struct	spcl *b;
{
	if (b->c_type < TS_TAPE || b->c_type > TS_CLRI)
		return(0);
	return(1);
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
 * The next routines are called during file extraction to
 * put the data into the right form and place.
 */
xtrfile(b, size)
char	*b;
long	size;
{
	if (write(ofile, b, (int) size) != (int) size && !badfile) {
		printf("restor: write error, file not complete\n");
		badfile = status = 1;
	}
	hole = 0;
}

null() {;}

skip()
{
	lseek(ofile, (long) BSIZE, 1);
	hole = 1;
}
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

putdir(b)
char *b;
{
	register struct direct *dp;
	register i;

	for (dp = (struct direct *) b, i = 0; i < BSIZE; dp++, i += sizeof(*dp)) {
		if (dp->d_ino == 0)
			continue;
		putent((char *) dp);
	}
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

/* an answer from the standard input; without one restor ends */
getans(s, n)
char *s;
{
	register i;
	char c;

	i = 0;
	for (;;) {
		if (read(0, &c, 1) <= 0) {
			printf("\nrestor: no answer\n");
			quit();
		}
		if (c == '\n')
			break;
		if (i < n-1)
			s[i++] = c;
	}
	s[i] = '\0';
}

quit()
{
	unlink(dirfile);
	exit(1);
}

done()
{
	unlink(dirfile);
	exit(0);
}

/*
 * the list of the names (l), from dumpdir
 */
printem(prefix, inum)
char *prefix;
ino_t	inum;
{
	struct direct dir;
	register int i;
	int len;
	daddr_t pos;

	for (i = 0; i < MAXINO; i++)
		if (inotab[i].t_ino == inum) goto found;
	printf("PANIC - can't find directory %d\n", inum);
	return;
found:
	mseek(inotab[i].t_seekpt);
	for (;;) {
		getent((char *) &dir);
		if (direq(dir.d_name, "/"))
			return;
		if (isdir(dir.d_ino) != 0 &&
		    direq(dir.d_name, ".") == 0 &&
		    direq(dir.d_name, "..") == 0) {
			pos = dtell();
			mseek((daddr_t)0);
			len = strlen(prefix);
			strncat(prefix, dir.d_name, sizeof(dir.d_name));
			strcat(prefix, "/");
			printem(prefix, dir.d_ino);
			prefix[len] = '\0';
			mseek(pos);
		}
		else
			if (BIT(dir.d_ino, dumpmap))
				printf("%5d	%s%-.14s\n", dir.d_ino, prefix, dir.d_name);
	}
}

isdir(inum)
ino_t	inum;
{
	register low, high, probe;

	low = 0;
	high = ipos-1;

	while (low != high) {
		probe = (high - low + 1)/2 + low;
		if (inum >= inotab[probe].t_ino)
			low = probe;
		else
			high = probe - 1;
	}
	return(inum == inotab[low].t_ino);
}

/*
 * the directories of a name, from tar
 */
checkdir(name)
register char *name;
{
	register char *cp;
	int i;

	for (cp = name; *cp; cp++) {
		if (*cp == '/') {
			*cp = '\0';
			if (access(name, 01) < 0) {
				if (fork() == 0) {
					execl("/bin/mkdir", "mkdir", name, 0);
					execl("/usr/bin/mkdir", "mkdir", name, 0);
					fprintf(stderr, "restor: cannot find mkdir!\n");
					done(0);
				}
				while (wait(&i) >= 0);
				chown(name, spcl.c_dinode.di_uid, spcl.c_dinode.di_gid);
			}
			*cp = '/';
		}
	}
}

/* the answer to w: 0 for no; a name behind the yes goes into newname */
checkw(c, name)
char *name;
{
	register char *cp;

	newname[0] = '\0';
	if (wflag == 0)
		return(1);
	for (;;) {
		printf("%c ", c);
		printf("%s: ", name);
		getans(line, sizeof(line));
		if (line[0] != 'y' && line[0] != 'Y')
			return(0);
		for (cp = line; isalnum(*cp); cp++)
			;
		if (*cp == '\0' || isspace(*cp))
			break;
		printf("usage: 'n' or 'y' [filename]\n");
	}
	while (isspace(*cp))
		cp++;
	strcpy(newname, cp);
	return(1);
}

openerr(name)
char *name;
{
	struct stat sb;

	if (stat(name, &sb) == -1) {
		perror("stat");
		exit(1);
	}
	if (sb.st_mode & S_IFCHR && (sb.st_mode & 0777) == 0)
		printf("restor: use reserv(1) and resubmit.\n");
}

/*
 * the counts of the free blocks and inodes in the super block, from the inodes
 */
setfree(sp, fd)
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
				used += blocks(ip, fd);
				nino++;
			}
		}
	}
	nino++;
	used += 2;
	sp->s_tfree = sp->s_fsize - used;
	sp->s_tinode = (sp->s_isize-2)*INOPB - nino;
}

/* the blocks of an inode, holes left out */
long
blocks(ip, fd)
struct dinode *ip;
{
	daddr_t addr[NADDR];
	long n;
	int i;

	i = ip->di_mode & IFMT;
	if (i != IFREG && i != IFDIR)
		return(0L);
	l3tol(addr, ip->di_addr, NADDR);
	n = 0;
	for (i = 0; i < NADDR; i++)
		if (addr[i])
			n += i < NADDR-3 ? 1L : indcnt(addr[i], i-(NADDR-3), fd);
	return(n);
}

/* an indirect block and the blocks below it */
long
indcnt(bn, level, fd)
daddr_t bn;
{
	daddr_t indir[NINDIR];
	long n;
	int i;

	lseek(fd, bn*BSIZE, 0);
	read(fd, (char *)indir, BSIZE);
	n = 1;
	for (i = 0; i < NINDIR; i++)
		if (indir[i])
			n += level ? indcnt(indir[i], level-1, fd) : 1L;
	return(n);
}
