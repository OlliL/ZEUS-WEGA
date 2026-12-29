static char Zid[] = "@[$]dump.c	2.11  06/16/84 08:54:50 - Zilog Inc";
#define	NI	16
#define	DIRPB	(BSIZE/sizeof(struct direct))

#include <stdio.h>
#include <sys/param.h>
#include <sys/stat.h>
#include <errno.h>
#include <sys/inode.h>
#include <sys/ino.h>
#include <sys/fblk.h>
#include <sys/filsys.h>
#include <sys/dir.h>
#include <dumprestor.h>

#define	MAXREC	20		/* the largest blocking factor (b) */
#define	MAXCOM	394		/* the characters of a comment (h) that a label holds */

#define	CARTR	0		/* the kinds of the output: cartridge tape */
#define	REEL	1		/* tape 1/2 inch */
#define	FILEOUT	2		/* a file */

#define	MWORD(m,i) (m[(unsigned)(i-1)/MLEN])
#define	MBIT(i)	(1<<((unsigned)(i-1)%MLEN))
#define	BIS(i,w)	(MWORD(w,i) |=  MBIT(i))
#define	BIC(i,w)	(MWORD(w,i) &= ~MBIT(i))
#define	BIT(i,w)	(MWORD(w,i) & MBIT(i))

struct	filsys	sblock;
struct	dinode	itab[INOPB*NI];
struct	stat	stbuf;
short	clrmap[MSIZ];
short	dirmap[MSIZ];
short	nodmap[MSIZ];
daddr_t	zeroblk[NINDIR];

char	dumpdev[] = "/dev/dumpdev";
char	nul[] = "";
char	*disk;
char	*tape;
char	*increm;
char	incno;
int	uflag;
int	aflag;
int	wflag;
int	fi;
int	to;
ino_t	ino;
int	nsubdir;
int	ntape;
int	nadded;
int	dadded;
int	density = 160;
long	tsize = 440L;
int	ntrec = NTREC;
int	kind = CARTR;

extern int	errno;
extern int	deverr;	/* the error of the device: 3, 6 */
char	*index();
char	*strcpy();
char	*ctime();
char	*prdate();
long	atol();
long	feet;			/* the length of a tape as given */
long	esize;
long	asize;
int	reclen;			/* tape for a record and its gap */
long	nrec;
long	ntapes;
long	length;
int	mtdev;
int	rmtdev;
int	tdev;
int	sflag;
int	nadr;
int	nind;
char	device[30];
char	string[BSIZE-30];
int	mark();
int	add();
int	dump();
int	tapsrec();
int	dmpspc();
int	dsrch();
int	nullf();

#define	HOUR	(60L*60L)
#define	DAY	(24L*HOUR)
#define	YEAR	(365L*DAY)

main(argc, argv)
char *argv[];
{
	char *arg;
	register i;

	clrlabel();
	time(&spcl.c_date);

	stat("/dev/mt0", &stbuf);
	mtdev = major(stbuf.st_rdev);
	stat("/dev/rmt0", &stbuf);
	rmtdev = major(stbuf.st_rdev);
	feet = 450L;
	tape = dumpdev;
	if(stat(dumpdev, &stbuf) == -1)
		tape = "/dev/rct0";
	disk = "/dev/zd4";
	increm = "/etc/ddate";
	incno = '9';
	uflag = 0;
	arg = "u";
	if(argc > 1) {
		argv++;
		argc--;
		arg = *argv;
	}
next:
	while(*arg)
	switch (*arg++) {

	case '-':
		break;

	case 'f':
		if(argc > 1) {
			argv++;
			argc--;
			tape = *argv;
		}
		break;

	case 'b':
		if(argc > 1) {
			argv++;
			argc--;
			ntrec = atoi(*argv);
			if(ntrec < 1 || ntrec > MAXREC) {
				printf("dump: blocking factor %s, not 1 to %d\n", *argv, MAXREC);
				exit(1);
			}
		}
		break;

	case 'n':
		if(argc > 1) {
			argv++;
			argc--;
			strncpy(device, *argv, sizeof(device)-1);
		}
		break;

	case 'h':
		if(argc > 1) {
			argv++;
			argc--;
			strncpy(string, *argv, MAXCOM);
		}
		break;

	case 'd':
		if (argc > 1) {
			argv++;
			argc--;
			density = atoi(*argv) / 10;
			if(density < 1) {
				printf("dump: bad density %s\n", *argv);
				exit(1);
			}
		}
		break;

	case 's':
		if(argc > 1) {
			sflag++;
			argv++;
			argc--;
			tsize = atol(*argv);
			feet = tsize;
		}
		break;

	case '0':
	case '1':
	case '2':
	case '3':
	case '4':
	case '5':
	case '6':
	case '7':
	case '8':
	case '9':
		incno = arg[-1];
		break;

	case 'u':
		uflag++;
		break;

	case 'a':
		aflag++;
		break;

	case 'w':
		wflag++;
		break;

	default:
		printf("bad key '%c'\n", arg[-1]);
		exit(1);
	}
	if(argc > 1) {
		argv++;
		argc--;
		if(**argv == '-')
			arg = *argv;
		else
			disk = *argv;
		goto next;
	}

	if(stat(tape, &stbuf) == -1 || (stbuf.st_mode & S_IFMT) == S_IFREG)
		kind = FILEOUT;		/* one that is not there will be a file */
	else {
		tdev = major(stbuf.st_rdev);
		if(tdev == mtdev || tdev == rmtdev)
			kind = REEL;
	}
	if(kind == CARTR) {
		reclen = (ntrec*BSIZE + 799)/800 + 1;
		tsize *= 48L;
	}
	if(kind == REEL) {
		if(sflag == 0)
			tsize = 2400L;
		feet = tsize;
		reclen = (ntrec*BSIZE + 10*density-1)/(10*density) + 1;
		tsize *= 12L;
	}
	getitime();
	printf("     date = %s\n", prdate(spcl.c_date));
	printf("dump date = %s\n", prdate(spcl.c_ddate));
	printf("dumping %s to %s\n", disk, tape);
	fi = open(disk, 0);
	if(fi < 0) {
		printf("dump: cannot open %s. ", disk);
		perror(nul);
		exit(1);
	}
	otape();
	printf("I:   Tape and disk files successfully opened\n");
	esize = 0;
	CLR(clrmap);
	CLR(dirmap);
	CLR(nodmap);

	pass(mark, (short *)NULL);
	do {
		printf("II:  Estimating amount of tape needed.\n");
		printf("     Deciding which files to dump.\n");
		nadded = 0;
		pass(add, dirmap);
	} while(nadded);

	bmapest(clrmap);
	bmapest(nodmap);
	nrec = (esize + (ntrec - 1)) / ntrec;
	length = nrec * reclen;
	if(length < tsize)
		ntapes = 1;
	else
		ntapes = (length + (tsize - 1)) / tsize;
	if(kind == CARTR || kind == REEL)
		printf("Estimated %ld tape blocks on %ld %D ft. tape(s)\n",
			esize, ntapes, feet);
	if(kind == FILEOUT)
		printf("Estimated %ld tape blocks\n", esize);
	if(aflag && ntapes > 1) {
		printf("dump: More than one tape needed, dump aborts.\n");
		exit(1);
	}

	printf("III: Dumping the directories of %s.\n", disk);
	bitmap(clrmap, TS_CLRI);
	pass(dump, dirmap);
	printf("IV:  Dumping the files of %s.\n", disk);
	pass(dump, nodmap);
	putitime();
	printf("DONE\n");
	spcl.c_type = TS_END;
	for(i=0; i<ntrec; i++)
		spclrec();
	printf("%ld tape blocks on %d tape(s)\n",
		spcl.c_tapea, spcl.c_volume);
	close(to);
	if(wflag)
		while(open(tape, 2) < 0 && errno == EIO && deverr == 3)
			;
	exit(0);
}

pass(fn, map)
int (*fn)();
short *map;
{
	register i, j;
	int bits;
	ino_t mino;
	daddr_t d;

	sync();
	bread((daddr_t)1, (char *)&sblock, sizeof(sblock));
	mino = (sblock.s_isize-2) * INOPB;
	ino = 0;
	for(i=2;; i+=NI) {
		if(ino >= mino)
			break;
		d = (unsigned)i;
		for(j=0; j<INOPB*NI; j++) {
			if(ino >= mino)
				break;
			if((ino % MLEN) == 0) {
				bits = ~0;
				if(map != NULL)
					bits = *map++;
			}
			ino++;
			if(bits & 1) {
				if(d != 0) {
					bread(d, (char *)itab, sizeof(itab));
					d = 0;
				}
				(*fn)(&itab[j]);
			}
			bits >>= 1;
		}
	}
}

icat(ip, fn1, fn2)
struct	dinode	*ip;
int (*fn1)(), (*fn2)();
{
	int i;
	daddr_t d[NADDR];

	l3tol(&d[0], &ip->di_addr[0], NADDR);
	(*fn2)(d, NADDR-3);
	for(i=0; i<NADDR; i++)
		if(d[NADDR-i-1] != 0)
			break;
	nadr = NADDR-i;
	for(i=0; i<nadr; i++) {
		if(i < NADDR-3) {
			if(d[i] != 0)
				(*fn1)(d[i]);
		} else {
			if(d[i] != 0)
				indir(d[i], fn1, fn2, i-(NADDR-3));
			else
				indblk(zeroblk, fn1, fn2, i-(NADDR-3));
		}
	}
}

indir(d, fn1, fn2, n)
daddr_t d;
int (*fn1)(), (*fn2)();
{
	daddr_t	idblk[NINDIR];

	bread(d, (char *)idblk, sizeof(idblk));
	indblk(idblk, fn1, fn2, n);
}

/* the blocks of an indirect block; one that is missing in the file counts as a block of zeros */
indblk(idblk, fn1, fn2, n)
daddr_t *idblk;
int (*fn1)(), (*fn2)();
{
	int i;
	daddr_t d;

	if(n <= 0) {
		spcl.c_type = TS_ADDR;
		(*fn2)(idblk, NINDIR);
		for(i=0; i<NINDIR; i++) {
			d = idblk[i];
			if(d != 0)
				(*fn1)(d);
		}
	} else {
		n--;
		for(i=0; i<NINDIR; i++)
			if(idblk[NINDIR-i-1] != 0)
				break;
		if(i == NINDIR)
			nind = NINDIR;
		else
			nind = NINDIR-i;
		for(i=0; i<nind; i++) {
			d = idblk[i];
			if(d != 0)
				indir(d, fn1, fn2, n);
			else
				indblk(zeroblk, fn1, fn2, n);
		}
	}
}

mark(ip)
struct dinode *ip;
{
	register f;

	f = ip->di_mode & IFMT;
	if(f == 0)
		return;
	BIS(ino, clrmap);
	if(f == IFDIR)
		BIS(ino, dirmap);
	if(ip->di_mtime >= spcl.c_ddate ||
	   ip->di_ctime >= spcl.c_ddate) {
		BIS(ino, nodmap);
		if (f != IFREG)
			return;
		est(ip);
	}
}

add(ip)
struct dinode *ip;
{

	if(BIT(ino, nodmap))
		return;
	nsubdir = 0;
	dadded = 0;
	icat(ip, dsrch, nullf);
	if(dadded) {
		BIS(ino, nodmap);
		est(ip);
		nadded++;
	}
	if(nsubdir == 0)
		if(!BIT(ino, nodmap))
			BIC(ino, dirmap);
}

dump(ip)
struct dinode *ip;
{
	register i;

	if(ntape) {
		ntape = 0;
		bitmap(nodmap, TS_BITS);
	}
	BIC(ino, nodmap);
	spcl.c_dinode = *ip;
	spcl.c_type = TS_INODE;
	spcl.c_count = 0;
	i = ip->di_mode & IFMT;
	if(i != IFDIR && i != IFREG) {
		spclrec();
		return;
	}
	icat(ip, tapsrec, dmpspc);
}

dmpspc(dp, n)
daddr_t *dp;
{
	register i, t;

	spcl.c_count = n;
	for(i=0; i<n; i++) {
		t = 0;
		if(dp[i] != 0)
			t++;
		spcl.c_block.c_addr[i] = t;
	}
	spclrec();
}

bitmap(map, typ)
short *map;
{
	register i, n;
	char *cp;

	n = -1;
	for(i=0; i<MSIZ; i++)
		if(map[i])
			n = i;
	if(n < 0)
		return;
	spcl.c_type = typ;
	spcl.c_count = (n*sizeof(map[0]) + BSIZE)/BSIZE;
	spclrec();
	cp = (char *)map;
	for(i=0; i<spcl.c_count; i++) {
		taprec(cp);
		cp += BSIZE;
	}
}

spclrec()
{
	register i, *ip, s;

	spcl.c_inumber = ino;
	spcl.c_magic = MAGIC;
	spcl.c_checksum = 0;
	ip = (int *)&spcl;
	s = 0;
	for(i=0; i<BSIZE/sizeof(*ip); i++)
		s += *ip++;
	spcl.c_checksum = CHECKSUM - s;
	taprec((char *)&spcl);
}

dsrch(d)
daddr_t d;
{
	register char *cp;
	register i;
	register ino_t in;
	struct direct dblk[DIRPB];

	if(dadded)
		return;
	bread(d, (char *)dblk, sizeof(dblk));
	for(i=0; i<DIRPB; i++) {
		in = dblk[i].d_ino;
		if(in == 0)
			continue;
		cp = dblk[i].d_name;
		if(cp[0] == '.') {
			if(cp[1] == '\0')
				continue;
			if(cp[1] == '.' && cp[2] == '\0')
				continue;
		}
		if(BIT(in, nodmap)) {
			dadded++;
			return;
		}
		if(BIT(in, dirmap))
			nsubdir++;
	}
}

nullf()
{
}

bread(da, ba, c)
daddr_t da;
char *ba;
{
	register n;

	n = lseek(fi, da*512, 0);
	if(n == -1) {
		printf("Tried to seek %d bytes at disk address %D.\n", c, da);
		printf("Value returned from disk seek = %d, errno = %d.\n", n, errno);
		exit(1);
	}
	n = read(fi, ba, c);
	if(n != c) {
		printf("Tried to read %d bytes at disk address %D.\n", c, da);
		printf("Value returned from disk read = %d, errno = %d.\n", n, errno);
		exit(1);
	}
}

CLR(map)
register short *map;
{
	register n;

	n = MSIZ;
	do
		*map++ = 0;
	while(--n);
}


char	tblock[MAXREC+1][BSIZE];	/* the first one: the label of the next tape */
daddr_t	tdaddr[MAXREC];
int	trecno;
int	newtape = 0;

taprec(dp)
char *dp;
{
	register i;
	int n;

	n = newtape ? 0 : trecno+1;
	for(i=0; i<BSIZE; i++)
		tblock[n][i] = *dp++;
	tdaddr[trecno] = 0;
	trecno++;
	spcl.c_tapea++;
	if(trecno >= ntrec)
		flusht();
}

tapsrec(d)
daddr_t d;
{

	if(d == 0)
		return;
	tdaddr[trecno] = d;
	trecno++;
	spcl.c_tapea++;
	if(trecno >= ntrec)
		flusht();
}

flusht()
{
	char place[100];
	int n;
	register i, si;
	daddr_t d;

	n = 0;
	for(i=0; i<sizeof(place); i++)
		place[i] = 0;
	while(trecno < ntrec)
		tdaddr[trecno++] = 1;

loop:
	d = 0;
	for(i=0; i<ntrec; i++)
		if(tdaddr[i] != 0)
		if(d == 0 || tdaddr[i] < d) {
			si = i;
			d = tdaddr[i];
		}
	if(d != 0) {
		bread(d, tblock[si+1], BSIZE);
		tdaddr[si] = 0;
		goto loop;
	}
	trecno = 0;
again:
	n = write(to, tblock[1], ntrec*BSIZE);
	asize += reclen;
	if(n != -1 && n != ntrec*BSIZE) {	/* the file system of a file is full */
		lseek(to, -(long)n, 1);
		errno = ENOSPC;
		n = -1;
	}
	if(n == -1) {
		if(isatty(0)) {
			if(errno == EIO && deverr == 6)
				chtape();
			else {
				perror(nul);
				printf("Please correct error and hit RETURN.\n");
				read(0, place, sizeof(place));
				printf("V:   Dump continues.\n");
				errno = 0;
				goto again;
			}
		} else {
			perror(nul);
			printf("V:   Dump aborts.\n");
			errno = 0;
			exit(1);
		}
	}
}

/* the end of the tape: the next one, its label, and the record that did not fit */
chtape()
{
	char *cp;
	char place[50];
	static char newname[50];
	int n;
	register i;

	close(to);
	printf("Please change tapes or enter a new destination for dump.\n");
	printf("Hit RETURN to continue dumping of %s.\n", disk);
	if(read(0, place, sizeof(place)) <= 0) {
		printf("dump: input error, dump aborted.\n");
		exit(1);
	}
	if((cp = index(place, '\n')) == NULL) {
		printf("dump: name too long, dump aborted.\n");
		exit(1);
	}
	*cp = '\0';
	if(place[0])
		tape = strcpy(newname, place);
	spcl.c_tapea--;
	newtape = 1;
	errno = 0;
	trecno = 0;
	printf("V:   Dumping of %s, volume %d, continues on %s.\n",
		disk, spcl.c_volume+1, tape);
	otape();
	n = write(to, tblock[0], ntrec*BSIZE);
	if(n == -1) {
		perror(nul);
		exit(1);
	}
	for(i=0; i<BSIZE; i++)
		tblock[1][i] = tblock[ntrec][i];
	trecno = 1;
	newtape = 0;
}

otape()
{
	to = creat(tape, 0666);
	if(to < 0) {
		perror(nul);
		openerr(tape);
		exit(1);
	}
	asize = 0;
	ntape++;
	clrlabel();
	strcpy(spcl.c_block.c_dinfo.c_dev, device);
	strcpy(spcl.c_block.c_dinfo.c_string, string);
	spcl.c_volume++;
	spcl.c_type = TS_TAPE;
	spclrec();
}

char *
prdate(d)
time_t d;
{
	char *p;

	if(d == 0)
		return("the epoch");
	p = ctime(&d);
	p[24] = 0;
	return(p);
}

getitime()
{
	register i, df;
	struct idates idbuf;
	char *fname;

	fname = disk;
l1:
	for(i=0; fname[i]; i++)
		if(fname[i] == '/') {
			fname += i+1;
			goto l1;
		}

	spcl.c_ddate = 0;
	df = open(increm, 0);
	if(df < 0) {
		printf("cannot open %s. ", increm);
		perror(nul);
		exit(1);
	}

l2:
	i = read(df, (char *)&idbuf, sizeof(idbuf));
	if(i != sizeof(idbuf)) {
		close(df);
		return;
	}
	if(strncmp(fname, idbuf.id_name, sizeof(idbuf.id_name)-1) != 0)
		goto l2;
	if(idbuf.id_incno >= incno)
		goto l2;
	if(idbuf.id_ddate <= spcl.c_ddate)
		goto l2;
	spcl.c_ddate = idbuf.id_ddate;
	goto l2;
}

putitime()
{
	register i, n, df;
	struct idates idbuf;
	char *fname;

	if(uflag == 0)
		return;
	fname = disk;
l1:
	for(i=0; fname[i]; i++)
		if(fname[i] == '/') {
			fname += i+1;
			goto l1;
		}

	spcl.c_ddate = 0;
	df = open(increm, 2);
	if(df < 0) {
		printf("cannot open %s. ", increm);
		perror(nul);
		exit(1);
	}
	n = 0;
l2:
	i = read(df, (char *)&idbuf, sizeof(idbuf));
	if(i != sizeof(idbuf))
		goto l3;
	n++;
	if(strncmp(fname, idbuf.id_name, sizeof(idbuf.id_name)-1) != 0)
		goto l2;
	if(idbuf.id_incno != incno)
		goto l2;
	n--;			/* this entry is replaced */
l3:
	lseek(df, (long)n*sizeof(idbuf), 0);
	for(i=0; i<sizeof(idbuf); i++)
		((char *)&idbuf)[i] = 0;
	strncpy(idbuf.id_name, fname, sizeof(idbuf.id_name)-1);
	idbuf.id_incno = incno;
	idbuf.id_ddate = spcl.c_date;
	write(df, (char *)&idbuf, sizeof(idbuf));
	close(df);
	printf("level %c dump on %s\n", incno, prdate(spcl.c_date));
}

est(ip)
struct dinode *ip;
{
	long s;

	esize++;
	s = (ip->di_size + BSIZE-1) / BSIZE;
	esize += s;
	if(s > NADDR-3) {
		s -= NADDR-3;
		s = (s + (BSIZE/sizeof(daddr_t))-1) / (BSIZE/sizeof(daddr_t));
		esize += s;
	}
}

bmapest(map)
short *map;
{
	register i, n;

	n = -1;
	for(i=0; i<MSIZ; i++)
		if(map[i])
			n = i;
	if(n < 0)
		return;
	esize++;
	esize += (n + (BSIZE/sizeof(short))-1) / (BSIZE/sizeof(short));
}

clrlabel()
{
	int i;

	for(i=0; i<30; i++)
		spcl.c_block.c_dinfo.c_dev[i] = '\0';
	for(i=0; i<BSIZE-30; i++)
		spcl.c_block.c_dinfo.c_string[i] = '\0';
}

openerr(name)
char *name;
{
	if(stat(name, &stbuf) == -1) {
		perror(nul);
		exit(1);
	}
	if(stbuf.st_mode & S_IFCHR && (stbuf.st_mode & 0777) == 0)
		printf("dump: use reserv(1) and resubmit.\n");
}
