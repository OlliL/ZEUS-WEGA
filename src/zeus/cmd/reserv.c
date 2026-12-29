/*
 * reserv, taper - reserve a tape drive
 *
 *	reserv [ -fqrNmNiN ]
 *
 * No source is known: written from the binary of ZEUS 3.21.  A drive is reserved when its nodes in /dev belong to the user (0600); a
 * child waits until the drive was idle for the interval and gives it back.  /usr/spool/reserv/q[cm]tN holds the pid of the child that
 * waits and the queue; its bytes are the locks the waiting ones wait for.
 */
#include <sys/param.h>
#include <sys/stat.h>
#include <sys/dir.h>
#include <sys/lockblk.h>
#include <signal.h>
#include <pwd.h>

char	sccsid[] = "@[$]reserv.c	1.12  05/27/84 09:55:21 - Zilog Inc";

#define	NQ	10		/* places in the queue */

extern int errno;
extern char *who();
extern long nblock();
extern long lseek();
extern long time();

int	drive = 0;
int	interval = 5;
char	qct[] = "/usr/spool/reserv/qct0";
char	qmt[] = "/usr/spool/reserv/qmt0";
int	told = 0;

int	resflg;
int	iflag;
int	nflag;
int	fflag;
int	qflag;
int	rflag;
int	mflag;
int	place;
int	fd;
int	qfd;
int	mask;
char	name[8];
char	prog[8];
int	tmaj;
struct	stat st;
struct	direct dir;
int	uid;
int	gid;
char	dev[30];
char	devs[30][30];
char	*qfile;
int	ppid;
struct queue {
	int	q_pid;
	char	q_first;
	char	q_count;
	char	q_place[12];
} q;
struct	lockblk lk;
int	rmtmaj;
int	mtmaj;
int	ctmaj;
int	btmaj;
char	*tdev;

main(argc, argv)
int argc;
char **argv;
{
	register char *p;

	strcpy(name, argv[0]);
	strcpy(prog, *argv);
	stat("/dev/rmt0", &st);
	rmtmaj = major(st.st_rdev);
	stat("/dev/mt0", &st);
	mtmaj = major(st.st_rdev);
	stat("/dev/ct0", &st);
	ctmaj = major(st.st_rdev);
	argv++;
	qfile = qct;
	if (argc >= 2)
		argc -= 2;
	else {
		resflg++;
		doit();
		exit(0);
	}
	for (p = *argv++; *p; p++)
		switch (*p) {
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
		case '8':
		case '9':
			drive = *p - '0';
			nflag++;
			resflg++;
			if (nflag > 1)
				printf("%s: More than one drive has been specified, #%d will be used.\n", prog, drive);
			break;
		case 'i':
			if (argc > 0) {
				interval = atoi(*argv++);
				iflag++;
			} else
				printf("%s: No interval has been specified, %d minutes will be used.\n", prog, interval);
			resflg++;
			break;
		case 'f':
			fflag++;
			if (qflag || rflag)
				usage();
			break;
		case 'q':
			qflag++;
			if (fflag || rflag)
				usage();
			break;
		case 'r':
			rflag++;
			resflg++;
			if (fflag || qflag)
				usage();
			break;
		case 'm':
			mflag++;
			qfile = qmt;
			break;
		default:
			printf("%s: Bad key character %c\n", prog, *p);
			break;
		}
	if (fflag)
		resflg = 0;
	doit();
	exit(0);
}

usage()
{
	printf("%s: Use only one of '-r' '-f' or '-q' options.  More than one has been specified\n", prog);
	exit(1);
}

int	ndev = 0;

extern intr(), quit(), term(), hup();

doit()
{
	int n, r, i, fmt;
	int x;
	int status;
	int freed = 0;		/* a device was reserved */

	if (!mflag && stat("/dev/resdev", &st) != -1 && major(st.st_rdev) != ctmaj) {
		mflag++;
		qfile = qmt;
	}
	if (signal(SIGINT, SIG_IGN) != SIG_IGN)
		signal(SIGINT, intr);
	signal(SIGHUP, hup);
	if (signal(SIGQUIT, SIG_IGN) != SIG_IGN)
		signal(SIGQUIT, quit);
	signal(SIGTERM, term);
	if ((r = stat("/usr/spool/reserv", &st)) < 0) {
		printf("reserv: /usr/spool/reserv directory doesn't exist.\n");
		printf("       Run reservrc and resubmit.\n");
		exit(1);
	}
	if (nflag)
		qfile[21] = drive + '0';
	if ((r = stat(qfile, &st)) < 0) {
		fd = creat(qfile, 0600);
		q.q_pid = -1;
		q.q_count = 0;
		q.q_first = 0;
		for (i = 0; i < 11; i++)
			q.q_place[i] = 0;
		write(fd, &q, 14);
		close(fd);
	}
	uid = getuid();
	gid = getgid();
	tape();
	if (!mflag)
		mask = drive << 3;
	if (mflag)
		mask = drive << 2;
	if ((fd = open("/dev", 0)) < 0) {
		printf("%s: Cannot open /dev.\n", prog);
		perror(name);
		exit(3);
	}
	for (;;) {
		if ((n = read(fd, &dir, sizeof dir)) < 0) {
			perror(name);
			exit(3);
		}
		if (n == 0) {
			close(fd);
			break;
		}
		if (dir.d_ino == 0)
			continue;
		if (strcmp(dir.d_name, "lp") == 0)
			continue;
		strcpy(dev, "/dev/");
		strcat(dev, dir.d_name);
		if (stat(dev, &st) == -1) {
			perror(name);
			exit(3);
		}
		fmt = st.st_mode & S_IFMT;
		if (!(st.st_mode & S_IFCHR))
			continue;
		if (!mflag) {
			if (major(st.st_rdev) != tmaj)
				continue;
			if ((st.st_rdev & 030) != mask)
				continue;
			if (qflag)
				query();
			if (fflag) {
				if (st.st_mode & 0600)
					freed++;
				r = give();
				if (r)
					exit(1);
			}
			if (!resflg)
				continue;
			strcpy(devs[ndev], dev);
			ndev++;
			if (told)
				continue;
			if (!(st.st_mode & 0600))
				continue;
			told = 1;
			x = who();
			printf("%s: %s is using tape drive %d.\n", prog, x, drive);
			if (!rflag)
				exit(1);
		} else {
			if ((major(st.st_rdev) != tmaj || fmt != S_IFCHR) && (major(st.st_rdev) != btmaj || fmt != S_IFBLK))
				continue;
			if ((st.st_rdev & 034) != mask)
				continue;
			if (qflag)
				query();
			if (fflag) {
				if (st.st_mode & 0600)
					freed++;
				r = give();
				if (r)
					exit(1);
			}
			if (!resflg)
				continue;
			strcpy(devs[ndev], dev);
			ndev++;
			if (told)
				continue;
			if (!(st.st_mode & 0600))
				continue;
			told = 1;
			x = who();
			printf("%s: %s is using tape drive %d.\n", prog, x, drive);
			if (!rflag)
				exit(1);
		}
	}
	if (resflg) {
		ppid = getpid();
		if ((x = fork()) == -1)
			exit(3);
		if (x)
			if (wait(&status) != -1)
				exit(status & 0377 ? 1 : (status >> 8) & 0377);
		if (x == 0)
			reserve();
	}
	if (fflag) {
		if (!freed)
			exit(1);
		if ((qfd = open(qfile, 2)) < 0) {
			perror(qfile);
			exit(3);
		}
		lockpid();
		get(0L, &q.q_pid, 2);
		if (q.q_pid > 1)
			kill(q.q_pid, SIGKILL);
		q.q_pid = -1;
		put(0L, &q.q_pid, 2);
		ulpid();
		ulfirst();
	}
}

intr()
{
	signal(SIGINT, SIG_IGN);
}

quit()
{
	signal(SIGQUIT, SIG_IGN);
}

term()
{
	signal(SIGTERM, term);
	exit(0);
}

/* the user has logged out: the drive is given back, or the place in the queue */
hup()
{
	int pid, i, r;

	signal(SIGHUP, hup);
	pid = getpid();
	lockpid();
	get(0L, &q.q_pid, 2);
	ulpid();
	if (pid == q.q_pid) {
		for (i = 0; devs[i][0]; i++) {
			strcpy(dev, devs[i]);
			stat(dev, &st);
			r = give();
			if (r)
				exit(1);
		}
		lockpid();
		ulfirst();
	} else {
		lockpid();
		get(3L, &q.q_count, 1);
		q.q_count--;
		put(3L, &q.q_count, 1);
		ulpid();
	}
	exit(0);
}

tape()
{
	struct stat sb;

	if (mflag)
		tdev = "/dev/rmt0";
	else
		tdev = "/dev/rct0";
	if (drive > 0)
		tdev[8] = drive + '0';
	if (stat(tdev, &sb) == -1) {
		printf("Tape device %s does not exist\n", tdev);
		exit(3);
	}
	tmaj = major(sb.st_rdev);
	if (mflag)
		btmaj = mtmaj;
}

query()
{
	char *p;

	if (!(st.st_mode & 0600)) {
		printf("%s: Tape drive %d is free.\n", prog, drive);
		exit(0);
	} else {
		p = who();
		printf("%s: %s is using tape drive %d.\n", prog, p, drive);
		exit(1);
	}
}

give()
{
	if (!(st.st_mode & 0600))
		return(0);
	if (st.st_uid == uid || uid == 0) {
		if (chown(dev, 3, 0) == -1) {
			perror(name);
			exit(3);
		}
		if (chmod(dev, 0) == -1) {
			perror(name);
			exit(3);
		}
		return(0);
	}
	printf("%s: Can't free tape drive %d, currently reserved by %s.\n", prog, drive, who());
	return(1);
}

reserve()
{
	if ((qfd = open(qfile, 2)) < 0) {
		printf("%s: Can't open %s\n", prog, qfile);
		perror(name);
		exit(1);
	}
	lockpid();
	get(3L, &q.q_count, 1);
	if (q.q_count > 0)
		rflag ? enqueue() : exit(1);
	if (nblock() == -1L && errno == 13)
		rflag ? enqueue() : exit(1);
	take();
}

enqueue()
{
	if (q.q_count >= NQ) {
		ulpid();
		printf("%s: Queue is full.\n", prog);
		exit(3);
	}
	printf("%s: You have been put on queue for drive %d\n", prog, drive);
	printf("       %d process(es) are ahead of you.\n", q.q_count + 1);
	kill(ppid, SIGTERM);
	lkplace(q.q_count);
	place = q.q_count;
	q.q_count++;
	put(3L, &q.q_count, 1);
	ulpid();
	get(2L, &q.q_first, 1);
	place = 0;
	while (place) {
		waitplace(place - 1);
		ulplace(place);
		place--;
		get(3L, &q.q_count, 1);
	}
	get(2L, &q.q_first, 1);
	next();
}

next()
{
	lockpid();
	lkcount();
	ulplace(0);
	get((long)(q.q_count + 3), &q.q_place[q.q_count - 1], 1);
	nblock();
	get(3L, &q.q_count, 1);
	q.q_count--;
	put(3L, &q.q_count, 1);
	ulcount();
	take();
}

take()
{
	int i;
	char *p;

	q.q_pid = getpid();
	put(0L, &q.q_pid, 2);
	ulpid();
	for (i = 0; devs[i][0]; i++) {
		if (chmod(devs[i], 0600) == -1) {
			perror(name);
			exit(3);
		}
		if (chown(devs[i], uid, gid) == -1) {
			perror(name);
			exit(3);
		}
	}
	st.st_uid = uid;
	p = who();
	printf("%s: Tape drive %d is now reserved for %s\n", prog, drive, p);
	kill(ppid, SIGTERM);
	watch();
}

char *
who()
{
	struct passwd *pw;

	pw = getpwuid(st.st_uid);
	return(pw->pw_name);
}

/* wait until the drive was idle for the interval, then give it back */
watch()
{
	long now, last, t;
	int secs, i, r;

	last = 0;
	sleep(secs = interval * 60);
	for (;;) {
		now = time((long *)0);
		for (i = 0; devs[i][0]; i++) {
			stat(devs[i], &st);
			t = st.st_atime > st.st_mtime ? st.st_atime : st.st_mtime;
			if (t > last)
				last = t;
		}
		if (now - last >= secs) {
			for (i = 0; devs[i][0]; i++) {
				strcpy(dev, devs[i]);
				r = give();
				if (r)
					exit(1);
			}
			lockpid();
			ulfirst();
			exit(0);
		}
		sleep(60);
	}
}

#define	OFF(m)	((char *)(m) - (char *)&q)

lockpid()
{
	long r;

	lk.lklen = 2;
	lk.lkoff = OFF(&q.q_pid);
	lk.lkwhnce = 0;
	r = lkdata(qfd, LKEXCLUSIVE|LKEXP, &lk);
}

long
nblock()
{
	long r;

	lk.lklen = 1;
	lk.lkoff = OFF(&q.q_first);
	lk.lkwhnce = 0;
	r = lkdata(qfd, LKEXCLUSIVE|LKEXP|LKNOBLOCK, &lk);
	return(r);
}

ulpid()
{
	long r;

	lk.lklen = 2;
	lk.lkoff = OFF(&q.q_pid);
	lk.lkwhnce = 0;
	r = unlk(qfd, LKEXP|LKNOBLOCK, &lk);
}

lkplace(n)
int n;
{
	long r;

	lk.lklen = 1;
	lk.lkoff = OFF(&q.q_place[n]);
	lk.lkwhnce = 0;
	r = lkdata(qfd, LKEXCLUSIVE|LKEXP|LKNOBLOCK, &lk);
}

lkcount()
{
	long r;

	lk.lklen = 1;
	lk.lkoff = OFF(&q.q_count);
	lk.lkwhnce = 0;
	r = lkdata(qfd, LKEXCLUSIVE|LKEXP|LKNOBLOCK, &lk);
}

ulplace(n)
int n;
{
	long r;

	lk.lklen = 1;
	lk.lkoff = OFF(&q.q_place[n]);
	lk.lkwhnce = 0;
	r = unlk(qfd, LKEXCLUSIVE|LKEXP|LKNOBLOCK, &lk);
}

ulcount()
{
	long r;

	lk.lklen = 1;
	lk.lkoff = OFF(&q.q_count);
	lk.lkwhnce = 0;
	r = unlk(qfd, LKEXP|LKNOBLOCK, &lk);
}

waitplace(n)
int n;
{
	long r;

	lk.lklen = 1;
	lk.lkoff = OFF(&q.q_place[n]);
	lk.lkwhnce = 0;
	r = lkdata(qfd, LKEXCLUSIVE|LKEXP, &lk);
}

ulfirst()
{
	long r;

	lk.lklen = 1;
	lk.lkoff = OFF(&q.q_first);
	lk.lkwhnce = 0;
	r = unlk(qfd, LKEXP|LKNOBLOCK, &lk);
}

get(off, buf, n)
long off;
char *buf;
int n;
{
	lseek(qfd, off, 0);
	read(qfd, buf, n);
}

put(off, buf, n)
long off;
char *buf;
int n;
{
	lseek(qfd, off, 0);
	write(qfd, buf, n);
}
