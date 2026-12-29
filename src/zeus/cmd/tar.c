static char Zid[] = "@[$]tar.c	2.9  05/28/84 20:37:34 - Zilog Inc";

#include <stdio.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/dir.h>
#include <signal.h>
#include <ct.h>

char	*sprintf();
char	*strcat();
daddr_t	bsrch();
#define TBLOCK	512
#define NBLOCK	20
#define NAMSIZ	100
#define WDSIZ	512		/* longest name of the working directory */
union hblock {
	char dummy[TBLOCK];
	struct header {
		char name[NAMSIZ];
		char mode[8];
		char uid[8];
		char gid[8];
		char size[12];
		char mtime[12];
		char chksum[8];
		char linkflag;
		char linkname[NAMSIZ];
	} dbuf;
} dblock, tbuf[NBLOCK];

#define NFILES	256
struct fname {			/* the names of the command line (x) */
	char	found;
	char	*name;
} fnames[NFILES];

struct linkbuf {
	ino_t	inum;
	dev_t	devnum;
	int	count;
	char	pathname[NAMSIZ];
	struct	linkbuf *nextp;
} *ihead;

struct stat stbuf;
struct stat devbuf;

int	rflag, xflag, vflag, tflag, mt, cflag, mflag, bflag, fflag;
int	blkdev, qflag;
int	term, chksum, wflag, recno, first, linkerrok;
int	freemem = 1;
int	nblock = 8;
int	nrec;			/* blocks in tbuf, when it is read */
int	tape;			/* the archive is a character device */
int	errs;			/* a file was not put into the archive */

daddr_t	low;
daddr_t	high;

FILE	*tfile;
char	tname[] = "/tmp/tarXXXXXX";


char	newname[NFILES];		/* the name given behind the answer to w */

char	*usefile;
char	**names;
char	magtape[]	= "/dev/rct0";
char	tardev[]	= "/dev/tardev";
char	nul[]	= "";

char	*malloc();

main(argc, argv)
int	argc;
char	*argv[];
{
	char *cp;
	int onintr(), onquit(), onhup(), onterm();

	if (argc < 2)
		usage();

	tfile = NULL;
	usefile = tardev;
	if (stat(usefile, &stbuf) == -1)
		usefile = magtape;
	argv[argc] = 0;
	argv++;
	for (cp = *argv++; *cp; cp++) 
		switch(*cp) {
		case 'f':
			fflag++;
			usefile = *argv++;
			break;
		case 'q':
			qflag++;
			break;
		case 'c':
			cflag++;
			rflag++;
			break;
		case 'u':
			mktemp(tname);
			if ((tfile = fopen(tname, "w")) == NULL) {
				fprintf(stderr, "Tar: cannot create temporary file (%s)\n", tname);
				done(1);
			}
			fprintf(tfile, "!!!!!/!/!/!/!/!/!/! 000\n");
			/* FALL THROUGH */
		case 'r':
			rflag++;
			break;
		case 'v':
			vflag++;
			break;
		case 'w':
			wflag++;
			break;
		case 'x':
			xflag++;
			break;
		case 't':
			tflag++;
			break;
		case 'm':
			mflag++;
			break;
		case '-':
			break;
		case '0':
		case '1':
		case '2':
		case '3':
		case '4':
		case '5':
		case '6':
		case '7':
			magtape[8] = *cp;
			usefile = magtape;
			break;
		case 'b':
			bflag++;
			nblock = atoi(*argv++);
			if (nblock > NBLOCK || nblock <= 0) {
				fprintf(stderr, "Invalid blocksize. (Max %d)\n", NBLOCK);
				done(1);
			}
			break;
		case 'l':
			linkerrok++;
			break;
		default:
			fprintf(stderr, "tar: %c: unknown option\n", *cp);
			usage();
		}

	blkcheck();
	if (qflag && *argv == 0)
		usage();
	if (!bflag && blkdev)
		nblock = 1;
	if (rflag) {
		if (cflag && tfile != NULL) {
			usage();
			done(1);
		}
		if (signal(SIGINT, SIG_IGN) != SIG_IGN)
			signal(SIGINT, onintr);
		if (signal(SIGHUP, SIG_IGN) != SIG_IGN)
			signal(SIGHUP, onhup);
		if (signal(SIGQUIT, SIG_IGN) != SIG_IGN)
			signal(SIGQUIT, onquit);
		if (signal(SIGTERM, SIG_IGN) != SIG_IGN)
			signal(SIGTERM, onterm);
		if (strcmp(usefile, "-") == 0) {
			if (cflag == 0) {
				fprintf(stderr, "Can only create standard output archives\n");
				done(1);
			}
			mt = dup(1);
			nblock = 1;
		}
		else if ((mt = open(usefile, 2)) < 0) {
			if (cflag == 0 || (mt =  creat(usefile, 0666)) < 0) {
				if ((mt = open(usefile, 0)) >= 0)
					fprintf(stderr, "tar: %s is write protected\n", usefile);
				close(mt);
				if ((mt = open(usefile, 0)) < 0) {
					fprintf(stderr, "tar: Cannot open %s. ", usefile);
					perror(nul);
				}
				openerr(usefile);
				done(1);
			}
		}
		if (cflag == 0 && nblock == 0)
			nblock = 1;
		dorep(argv);
	}
	else if (xflag)  {
		if (strcmp(usefile, "-") == 0) {
			mt = dup(0);
			nblock = 1;
		}
		else if ((mt = open(usefile, 0)) < 0) {
			fprintf(stderr, "tar: Cannot open %s, ", usefile);
			perror(nul);
			openerr(usefile);
			done(1);
		}
		doxtract(argv);
	}
	else if (tflag) {
		if (strcmp(usefile, "-") == 0) {
			mt = dup(0);
			nblock = 1;
		}
		else if ((mt = open(usefile, 0)) < 0) {
			fprintf(stderr, "tar: Cannot open %s. ", usefile);
			perror(nul);
			openerr(usefile);
			done(1);
		}
		names = argv;
		dotable();
	}
	else
		usage();
	if (term)
		done(1);
	else
		done(errs);
}

blkcheck()
{
	stat(usefile, &devbuf);
	if ((devbuf.st_mode & S_IFBLK) == S_IFBLK)
		blkdev++;
}

usage()
{
	fprintf(stderr, "tar: usage  tar -{txru}[cvfblmq] [tapefile] [blocksize] file1 file2...\n");
	done(1);
}

dorep(argv)
char	*argv[];
{
	register char *cp, *cp2;
	char wdir[WDSIZ];

	if (!cflag) {
		getdir();
		endtape();
		do {
			passtape();
			if (term)
				done(1);
			getdir();
		} while (!endtape());
		if (tfile != NULL) {
			char buf[200];

			sprintf(buf, "sort +0 -1 +1nr %s -o %s; awk '$1 != prev {print; prev=$1}' %s >%sX;mv %sX %s",
				tname, tname, tname, tname, tname, tname);
			fflush(tfile);
			system(buf);
			freopen(tname, "r", tfile);
			fstat(fileno(tfile), &stbuf);
			high = stbuf.st_size;
		}
	}

	getwdir(wdir);
	while (*argv && ! term) {
		cp2 = *argv;
		for (cp = *argv; *cp; cp++)
			if (*cp == '/')
				cp2 = cp;
		if (cp2 != *argv) {
			*cp2 = '\0';
			if (chdir(*argv) == -1) {
				fprintf(stderr, "tar: cannot change into %s. ", *argv);
				perror(nul);
				errs = 8;
				argv++;
				continue;
			}
			*cp2 = '/';
			cp2++;
		}
		if (putfile(*argv++, cp2) != 0)
			errs = 8;
		chdir(wdir);
	}
	putempty();
	putempty();
	flushtape();
	if (linkerrok == 1)
		for (; ihead != NULL; ihead = ihead->nextp)
			if (ihead->count != 0)
				fprintf(stderr, "Missing links to %s\n", ihead->pathname);
}

endtape()
{
	if (dblock.dbuf.name[0] == '\0') {
		backtape();
		return(1);
	}
	else
		return(0);
}

getdir()
{
	register struct stat *sp;
	int i;

	readtape( (char *) &dblock);
	if (dblock.dbuf.name[0] == '\0')
		return;
	sp = &stbuf;
	sscanf(dblock.dbuf.mode, "%o", &i);
	sp->st_mode = i;
	sscanf(dblock.dbuf.uid, "%o", &i);
	sp->st_uid = i;
	sscanf(dblock.dbuf.gid, "%o", &i);
	sp->st_gid = i;
	sscanf(dblock.dbuf.size, "%lo", &sp->st_size);
	sscanf(dblock.dbuf.mtime, "%lo", &sp->st_mtime);
	sscanf(dblock.dbuf.chksum, "%o", &chksum);
	if (chksum != checksum()) {
		fprintf(stderr, "directory checksum error\n");
		done(2);
	}
	if (tfile != NULL)
		fprintf(tfile, "%s %s\n", dblock.dbuf.name, dblock.dbuf.mtime);
}

passtape()
{
	long blocks;
	char buf[TBLOCK];

	if (dblock.dbuf.linkflag == '1')
		return;
	blocks = stbuf.st_size;
	blocks += TBLOCK-1;
	blocks /= TBLOCK;

	while (blocks-- > 0)
		readtape(buf);
}

putfile(longname, shortname)
char *longname;
char *shortname;
{
	int infile;
	long blocks;
	char buf[TBLOCK];
	register char *cp, *cp2;
	struct direct dbuf;
	int i, j;

	if (stat(shortname, &stbuf) == -1) {
		fprintf(stderr, "tar: cannot stat %s. ", longname);
		perror(nul);
		return(8);
	}
	if ((stbuf.st_mode & S_IFMT) == S_IFIFO) {
		fprintf(stderr, "tar: named pipe '%s' ignored.\n", longname);
		return(8);
	}

	infile = open(shortname, 0);
	if (infile < 0) {
		fprintf(stderr, "tar: cannot open %s. ", longname);
		perror(nul);
		return(8);
	}

	fstat(infile, &stbuf);

	if (tfile != NULL && checkupdate(longname) == 0) {
		close(infile);
		return(0);
	}
	if (checkw('r', longname) == 0) {
		close(infile);
		return(0);
	}

	if ((stbuf.st_mode & S_IFMT) == S_IFDIR) {
		for (i = 0, cp = buf; *cp++ = longname[i++];);
		*--cp = '/';
		cp++;
		i = 0;
		if (chdir(shortname) == -1) {
			fprintf(stderr, "tar: cannot change into %s. ", longname);
			perror(nul);
			close(infile);
			return(8);
		}
		while (read(infile, (char *)&dbuf, sizeof(dbuf)) > 0 && !term) {
			if (dbuf.d_ino == 0) {
				i++;
				continue;
			}
			if (strcmp(".", dbuf.d_name) == 0 || strcmp("..", dbuf.d_name) == 0) {
				i++;
				continue;
			}
			cp2 = cp;
			for (j=0; j < DIRSIZ; j++)
				*cp2++ = dbuf.d_name[j];
			*cp2 = '\0';
			close(infile);
			if (putfile(buf, cp) != 0)
				errs = 8;
			infile = open(".", 0);
			i++;
			lseek(infile, (long) (sizeof(dbuf) * i), 0);
		}
		close(infile);
		chdir("..");
		return(0);
	}
	if ((stbuf.st_mode & S_IFMT) != S_IFREG) {
		fprintf(stderr, "tar: %s is not a file. Not dumped\n", longname);
		close(infile);
		return(8);
	}

	tomodes(&stbuf);

	cp2 = longname;
	for (cp = dblock.dbuf.name, i=0; (*cp++ = *cp2++) && i < NAMSIZ; i++);
	if (i >= NAMSIZ) {
		fprintf(stderr, "%s: file name too long\n", longname);
		close(infile);
		return(8);
	}

	if (stbuf.st_nlink > 1) {
		struct linkbuf *lp;
		int found = 0;

		for (lp = ihead; lp != NULL; lp = lp->nextp) {
			if (lp->inum == stbuf.st_ino && lp->devnum == stbuf.st_dev) {
				found++;
				break;
			}
		}
		if (found) {
			strcpy(dblock.dbuf.linkname, lp->pathname);
			dblock.dbuf.linkflag = '1';
			sprintf(dblock.dbuf.chksum, "%6o", checksum());
			writetape( (char *) &dblock);
			if (vflag) {
				fprintf(stderr, "a %s ", longname);
				fprintf(stderr, "link to %s\n", lp->pathname);
			}
			lp->count--;
			close(infile);
			return(0);
		}
		else {
			lp = (struct linkbuf *) malloc(sizeof(*lp));
			if (lp == NULL) {
				if (freemem) {
					fprintf(stderr, "Out of memory. Link information lost\n");
					freemem = 0;
				}
			}
			else {
				lp->nextp = ihead;
				ihead = lp;
				lp->inum = stbuf.st_ino;
				lp->devnum = stbuf.st_dev;
				lp->count = stbuf.st_nlink - 1;
				strcpy(lp->pathname, longname);
			}
		}
	}

	blocks = (stbuf.st_size + (TBLOCK-1)) / TBLOCK;
	if (vflag) {
		fprintf(stderr, "a %s ", longname);
		fprintf(stderr, "%ld blocks\n", blocks);
	}
	sprintf(dblock.dbuf.chksum, "%6o", checksum());
	writetape( (char *) &dblock);

	while ((i = read(infile, buf, TBLOCK)) > 0 && blocks > 0) {
		/* the rest of the last block: the original writes what the buffer held before (issue #553) */
		for (cp = &buf[i]; cp < &buf[TBLOCK]; cp++)
			*cp = 0;
		writetape(buf);
		blocks--;
	}
	close(infile);
	if (blocks != 0 || i != 0)
		fprintf(stderr, "%s: file changed size\n", longname);
	while (blocks-- >  0)
		putempty();
	return(0);
}



doxtract(argv)
char	*argv[];
{
	long blocks, bytes;
	char buf[TBLOCK];
	char **cp;
	char *name;
	int ofile;
	int i, n;
	int rc;
	int uid;

	for (i = 0; argv[i]; i++) {
		if (i >= NFILES-1) {
			fprintf(stderr, "tar: too many names\n");
			done(1);
		}
		fnames[i].name = argv[i];
	}
	for (;;) {
		getdir();
		if (endtape())
			break;

		if (*argv == 0)
			goto gotit;

		i = -1;
		for (cp = argv; *cp; cp++) {
			i++;
			if (prefix(*cp, dblock.dbuf.name)) {
				if (qflag && fnames[i].found)
					break;		/* only the first one */
				fnames[i].found++;
				goto gotit;
			}
		}
		passtape();
		continue;

gotit:
		if (checkw('x', dblock.dbuf.name) == 0) {
			passtape();
			continue;
		}

		if (newname[0])
			name = newname;
		else
			name = dblock.dbuf.name;
		checkdir(name);

		if (dblock.dbuf.linkflag == '1') {
			unlink(name);
			if (link(dblock.dbuf.linkname, name) < 0) {
				fprintf(stderr, "%s: cannot link\n", name);
				goto quick;
			}
			if (vflag)
				fprintf(stderr, "%s linked to %s\n", name, dblock.dbuf.linkname);
			goto quick;
		}
		if ((ofile = creat(name, stbuf.st_mode & 07777)) < 0) {
			fprintf(stderr, "tar: %s - cannot create\n", name);
			passtape();
			continue;
		}

		if ((uid = geteuid()) == 0)
			chown(name, stbuf.st_uid, stbuf.st_gid);

		blocks = ((bytes = stbuf.st_size) + TBLOCK-1)/TBLOCK;
		if (vflag)
			fprintf(stderr, "x %s, %ld bytes, %ld tape blocks\n", name, bytes, blocks);
		while (blocks-- > 0) {
			readtape(buf);
			if (bytes > TBLOCK) {
				if (write(ofile, buf, TBLOCK) < 0) {
					fprintf(stderr, "tar: %s: HELP - extract write error. ", name);
					perror(nul);
					done(2);
				}
			} else
				if (write(ofile, buf, (int) bytes) < 0) {
					fprintf(stderr, "tar: %s: HELP - extract write error", name);
					perror(nul);
					done(2);
				}
			bytes -= TBLOCK;
		}
		close(ofile);
		if (mflag == 0) {
			time_t timep[2];

			timep[0] = time(NULL);
			timep[1] = stbuf.st_mtime;
			utime(name, timep);
		}
quick:
		if (qflag) {
			i = 0;
			n = 0;
			while (fnames[i].name)
				if (fnames[i++].found)
					n++;
			if (n == i)
				if (term)
					done(1);
				else
					done(0);
		}
	}
	i = 0;
	rc = 0;
	while (fnames[i].name) {
		if (fnames[i].found == 0) {
			rc = 8;
			fprintf(stderr, "%s is not on this tape.\n", fnames[i].name);
		}
		i++;
	}
	if (term)
		done(1);
	else
		done(rc);
}

dotable()
{
	int last, rc, found;
	char **save;

	last = 0;
	found = 0;
	for (;;) {
		save = names;
		if (*names == 0)
			last = 1;
		getdir();
		if (endtape())
			break;
		while (*names || last == 1) {
			if (strcmp(*names++, dblock.dbuf.name) == 0 || last == 1) {
				found = 1;
				if (vflag)
					longt(&stbuf);
				printf("%s", dblock.dbuf.name);
				if (dblock.dbuf.linkflag == '1')
					printf(" linked to %s", dblock.dbuf.linkname);
				printf("\n");
				if (last == 1)
					break;
			}
			if (last == 1)
				break;
		}
		passtape();
		names = save;
	}
	rc = 0;
	if (found != 1)
		rc = 8;
	if (term)
		done(1);
	else
		done(rc);
}

putempty()
{
	char buf[TBLOCK];
	char *cp;

	for (cp = buf; cp < &buf[TBLOCK]; )
		*cp++ = '\0';
	writetape(buf);
}

longt(st)
register struct stat *st;
{
	register char *cp;
	char *ctime();

	pmode(st);
	printf("%3d/%1d", st->st_uid, st->st_gid);
	printf("%7D", st->st_size);
	cp = ctime(&st->st_mtime);
	printf(" %-12.12s %-4.4s ", cp+4, cp+20);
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
int	m1[] = { 1, ROWN, 'r', '-' };
int	m2[] = { 1, WOWN, 'w', '-' };
int	m3[] = { 2, SUID, 's', XOWN, 'x', '-' };
int	m4[] = { 1, RGRP, 'r', '-' };
int	m5[] = { 1, WGRP, 'w', '-' };
int	m6[] = { 2, SGID, 's', XGRP, 'x', '-' };
int	m7[] = { 1, ROTH, 'r', '-' };
int	m8[] = { 1, WOTH, 'w', '-' };
int	m9[] = { 2, STXT, 't', XOTH, 'x', '-' };

int	*m[] = { m1, m2, m3, m4, m5, m6, m7, m8, m9};

pmode(st)
register struct stat *st;
{
	register int **mp;

	for (mp = &m[0]; mp < &m[9];)
		select(*mp++, st);
}

select(pairp, st)
int *pairp;
struct stat *st;
{
	register int n, *ap;

	ap = pairp;
	n = *ap++;
	while (--n>=0 && (st->st_mode&*ap++)==0)
		ap++;
	printf("%c", *ap);
}

checkdir(name)
register char *name;
{
	register char *cp;
	int i;
	int uid;

	for (cp = name; *cp; cp++) {
		if (*cp == '/') {
			*cp = '\0';
			if (access(name, 01) < 0) {
				if (fork() == 0) {
					execl("/bin/mkdir", "mkdir", name, 0);
					execl("/usr/bin/mkdir", "mkdir", name, 0);
					fprintf(stderr, "tar: cannot find mkdir!\n");
					done(0);
				}
				while (wait(&i) >= 0);
				if ((uid = geteuid()) == 0)
					chown(name, stbuf.st_uid, stbuf.st_gid);
			}
			*cp = '/';
		}
	}
}

onintr()
{
	signal(SIGINT, SIG_IGN);
	term++;
}

onquit()
{
	signal(SIGQUIT, SIG_IGN);
	term++;
}

onhup()
{
	signal(SIGHUP, SIG_IGN);
	term++;
}

onterm()
{
	signal(SIGTERM, SIG_IGN);
	term++;
}

tomodes(sp)
register struct stat *sp;
{
	register char *cp;

	for (cp = dblock.dummy; cp < &dblock.dummy[TBLOCK]; cp++)
		*cp = '\0';
	sprintf(dblock.dbuf.mode, "%6o ", sp->st_mode & 07777);
	sprintf(dblock.dbuf.uid, "%6o ", sp->st_uid);
	sprintf(dblock.dbuf.gid, "%6o ", sp->st_gid);
	sprintf(dblock.dbuf.size, "%11lo ", sp->st_size);
	sprintf(dblock.dbuf.mtime, "%11lo ", sp->st_mtime);
}

checksum()
{
	register i;
	register char *cp;

	for (cp = dblock.dbuf.chksum; cp < &dblock.dbuf.chksum[sizeof(dblock.dbuf.chksum)]; cp++)
		*cp = ' ';
	i = 0;
	for (cp = dblock.dummy; cp < &dblock.dummy[TBLOCK]; cp++)
		i += *cp;
	return(i);
}

/* the rest of a line of the answers; the end of the input ends it too */
skipline(ch)
register int ch;
{
	while (ch != '\n' && ch != EOF)
		ch = getchar();
}

checkw(c, name)
char *name;
{
	register int ch, i;

	newname[0] = '\0';
	if (!wflag)
		return(1);
	for (;;) {
		printf("%c ", c);
		if (vflag)
			longt(&stbuf);
		printf("%s: ", name);
		ch = getchar();
		if (ch != 'y' && ch != 'Y') {
			skipline(ch);
			return(0);
		}
		while (isalnum(ch))
			ch = getchar();
		if (ch == '\n' || ch == EOF || isspace(ch))
			break;
		printf("usage: 'n' or 'y' [filename]\n");
		skipline(ch);
	}
	while (ch == ' ' || ch == '\t')
		ch = getchar();
	for (i = 0; ch != '\n' && ch != EOF; ch = getchar())
		if (i < NFILES-1)
			newname[i++] = ch;
	newname[i] = '\0';
	return(1);
}

checkupdate(arg)
char	*arg;
{
	char name[100];
	long	mtime;
	daddr_t seekp;
	daddr_t	lookup();

	rewind(tfile);
	for (;;) {
		if ((seekp = lookup(arg)) < 0)
			return(1);
		fseek(tfile, seekp, 0);
		fscanf(tfile, "%s %lo", name, &mtime);
		if (stbuf.st_mtime > mtime)
			return(1);
		else
			return(0);
	}
}

done(n)
{
	unlink(tname);
	exit(n);
}

prefix(s1, s2)
register char *s1, *s2;
{
	while (*s1)
		if (*s1++ != *s2++)
			return(0);
	if (*s2)
		return(*s2 == '/');
	return(1);
}

getwdir(s)
char *s;
{
	register int i, n;
	int	pipdes[2];

	pipe(pipdes);
	if ((i = fork()) == 0) {
		close(1);
		dup(pipdes[1]);
		execl("/bin/pwd", "pwd", 0);
		execl("/usr/bin/pwd", "pwd", 0);
		fprintf(stderr, "pwd failed!\n");
		exit(1);
	}
	close(pipdes[1]);
	n = 0;
	while (n < WDSIZ-1 && (i = read(pipdes[0], &s[n], WDSIZ-1-n)) > 0)
		n += i;
	close(pipdes[0]);
	while (wait((int *)NULL) != -1)
			;
	if (n == 0 || s[n-1] != '\n') {
		fprintf(stderr, "tar: cannot find the working directory\n");
		done(1);
	}
	s[n-1] = '\0';
}

#define	N	200
int	njab;
daddr_t
lookup(s)
char *s;
{
	register i;
	daddr_t a;

	for(i=0; s[i]; i++)
		if(s[i] == ' ')
			break;
	a = bsrch(s, i, low, high);
	return(a);
}

daddr_t
bsrch(s, n, l, h)
daddr_t l, h;
char *s;
{
	register i, j;
	char b[N];
	daddr_t m, m1;

	njab = 0;

loop:
	if(l >= h)
		return(-1L);
	m = l + (h-l)/2 - N/2;
	if(m < l)
		m = l;
	fseek(tfile, m, 0);
	fread(b, 1, N, tfile);
	njab++;
	for(i=0; i<N; i++) {
		if(b[i] == '\n')
			break;
		m++;
	}
	if(m >= h)
		return(-1L);
	m1 = m;
	j = i;
	for(i++; i<N; i++) {
		m1++;
		if(b[i] == '\n')
			break;
	}
	i = cmp(b+j, s, n);
	if(i < 0) {
		h = m;
		goto loop;
	}
	if(i > 0) {
		l = m1;
		goto loop;
	}
	return(m);
}

cmp(b, s, n)
char *b, *s;
{
	register i;

	if(b[0] != '\n')
		exit(2);
	for(i=0; i<n; i++) {
		if(b[i+1] > s[i])
			return(-1);
		if(b[i+1] < s[i])
			return(1);
	}
	return(b[i+1] == ' '? 0 : -1);
}

readtape(buffer)
char *buffer;
{
	register int i, j, n;

	if (recno >= nrec || first == 0) {
		if (first == 0 && bflag == 0 && !blkdev)
			j = NBLOCK;
		else
			j = nblock;
		if (first == 0) {
			fstat(mt, &devbuf);
			tape = (devbuf.st_mode & S_IFMT) == S_IFCHR;
		}
		/* a tape gives a record; a pipe may give less than is there */
		i = 0;
		do {
			if ((n = read(mt, (char *)tbuf + i, TBLOCK*j - i)) < 0) {
				fprintf(stderr, "Tar: tape read error");
				if (bflag)
					fprintf(stderr, ", blocksize of %d too small.\n", j);
				else
					fprintf(stderr, "\n");
				done(3);
			}
			i += n;
		} while (!tape && n > 0 && i < TBLOCK*j);
		if (i == 0) {
			fprintf(stderr, "Tar: the archive has no end\n");
			done(3);
		}
		if ((i % TBLOCK) != 0) {
			fprintf(stderr, "Tar: tape blocksize error\n");
			done(3);
		}
		nrec = i / TBLOCK;
		if (first == 0) {
			if (bflag == 0)
				nblock = nrec;
			else if (tape && nrec != nblock) {
				fprintf(stderr, "Tar warning: actual tape blocksize = %d, you entered %d\n", nrec, nblock);
				nblock = nrec;
			}
		}
		recno = 0;
	}
	first = 1;
	copy(buffer, &tbuf[recno++]);
	return(TBLOCK);
}

writetape(buffer)
char *buffer;
{
	first = 1;
	if (nblock == 0)
		nblock = 1;
	if (recno >= nblock) {
		if (write(mt, tbuf, TBLOCK*nblock) < 0) {
			fprintf(stderr, "Tar: tape write error. ");
			perror(nul);
			done(2);
		}
		recno = 0;
	}
	copy(&tbuf[recno++], buffer);
	if (recno >= nblock) {
		if (write(mt, tbuf, TBLOCK*nblock) < 0) {
			fprintf(stderr, "Tar: tape write error. ");
			perror(nul);
			done(2);
		}
		recno = 0;
	}
	return(TBLOCK);
}

/* back in front of the block read last: the record it is in stays in tbuf */
backtape()
{
	if (tape)
		ioctl(mt, CTIOBR, 1);
	else
		lseek(mt, -(long)TBLOCK*nrec, 1);
	recno--;
}

/* the last record is filled with empty blocks */
flushtape()
{
	while (recno != 0)
		putempty();
}

copy(to, from)
register char *to, *from;
{
	register i;

	i = TBLOCK;
	do {
		*to++ = *from++;
	} while (--i);
}

openerr(name)
char *name;
{
	if (stat(name, &stbuf) == -1) {
		perror(nul);
		exit(1);
	}
	if (stbuf.st_mode & S_IFCHR && (stbuf.st_mode & 0777) == 0)
		fprintf(stderr, "tar: use reserv(1) and resubmit.\n");
}
