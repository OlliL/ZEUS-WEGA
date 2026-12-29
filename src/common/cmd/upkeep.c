static char sccsid[] = "@[$]upkeep.c\t1.6  11/22/83 09:38:12 - Zilog Inc";

#include <stdio.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/dir.h>

#define MODIFY	01
#define DIFF	02
#define FAST	04
#define LIST	010
#define INIT	020
#define SLOW	040

#define SEEN	010000		/* the file is in the directory (diff, update) */
#define DELETE	0100000		/* marked by modify, delete */

#define NADD	20
#define LINE	512		/* the longest line of the input */
#define CONTENTS	".contents"

struct entry {
	int	mode;
	int	uid;
	int	gid;
	char	name[16];
};

char *cmds[] = { "add", "change", "delete", "correct", 0 };
char *fields[] = { "mode", "uid", "gid", "done", 0 };
char *yesno[] = { "no", "yes", 0 };
char *tmpname = "/tmp/upk.aXXXXX";
char modname[30];		/* the new .contents of modify */

struct {
	FILE	*fp;
	char	name[30];
} tmp[3];
char *cfile;			/* DIR/.contents, for the messages */
struct entry *last;
int flags;
char *dir;
char *progname;
int nadd;
struct entry *start;
struct direct dbuf;

/*
 * The entries of .contents are malloc'ed with the room for NADD more, which modify adds, and readc keeps their end.
 */
struct entry *table;		/* what readc got from malloc */
struct entry *endc;
char *malloc();
struct entry *readc();
struct entry *find();
char *calloc();
int cmp();
int onintr();

main(argc, argv)
int argc;
char **argv;
{
	register int i;
	register char *p;
	struct stat st;

	progname = argv[0];
	for (i = 1; i < argc; i++) {
		if (argv[i][0] == '-') {
			p = &argv[i][1];
			do switch (*p) {
			case 'm':
				flags |= MODIFY;
				break;
			case 'd':
				flags |= DIFF;
				break;
			case 'f':
				flags |= FAST;
				break;
			case 's':
				flags |= SLOW;
				break;
			case 'l':
				flags |= LIST;
				break;
			case 'i':
				flags |= INIT;
				break;
			default:
				fatal("Unknown flag '%s'", argv[i]);
			} while (*++p);
		} else if (dir == 0)
			dir = argv[i];
		else
			fatal("Only one directory can be specified");
	}
	if (dir == 0)
		dir = ".";
	if (flags == 0)
		usage();
	if (stat(dir, &st) == -1)
		fatal("%s: does not exist", dir);
	if ((st.st_mode & S_IFDIR) != S_IFDIR)
		fatal("%s: is not a directory", dir);
	i = strlen(dir) + strlen(CONTENTS) + 2;
	if ((cfile = calloc(1, i)) == 0)
		fatal("cannot allocate memory");
	strcpy(cfile, dir);
	strcat(cfile, "/");
	strcat(cfile, CONTENTS);
	signal(SIGHUP, onintr);
	signal(SIGINT, onintr);
	signal(SIGQUIT, onintr);
	if (chdir(dir) == -1)
		fatal("cannot make '%s' the current directory", dir);
	if (flags & INIT)
		init();
	if (flags & MODIFY)
		modify();
	if (flags & DIFF)
		diff();
	if (flags & FAST)
		update(0);
	if (flags & SLOW)
		update(1);
	if (flags & LIST)
		list();
	exit(0);
}

list()
{
	register struct entry *ep;

	ep = readc(CONTENTS);
	last = endc;
	qsort(ep, last - ep, sizeof(struct entry), cmp);
	for (; ep < last; ep++) {
		printf("\nname %s\n", ep->name);
		printf("\tmode: %4o\tuid: %3d\tgid: %3d\n", ep->mode, ep->uid, ep->gid);
	}
}

init()
{
	register int fd, cfd, i;
	struct entry e;
	struct stat st;

	if ((fd = open(".", 0)) == -1)
		fatal("cannot open specified directory");
	if ((cfd = creat(CONTENTS, 0600)) == -1)
		fatal("cannot create .contents file");
	while (read(fd, &dbuf, sizeof(dbuf)) == sizeof(dbuf)) {
		if (dbuf.d_ino == 0)
			continue;
		if (dbuf.d_name[0] == '.' && (dbuf.d_name[1] == '.' || dbuf.d_name[1] == 0))
			continue;
		for (i = 0; i < DIRSIZ; i++)
			e.name[i] = dbuf.d_name[i];
		e.name[DIRSIZ] = 0;
		if (stat(dbuf.d_name, &st) == -1) {
			warn("cannot stat '%s'", dbuf.d_name);
			continue;
		}
		e.mode = st.st_mode & 07777;
		e.uid = st.st_uid;
		e.gid = st.st_gid;
		if (write(cfd, &e, sizeof(e)) != sizeof(e))
			fatal("write failed on .contents file");
	}
	close(fd);
	close(cfd);
}

modify()
{
	register int i;
	char *ans;
	char *name;
	int tfd;

	start = readc(CONTENTS);
	last = endc;
	nadd = 0;
	strcpy(modname, tmpname);
	mktemp(modname);
	if ((tfd = creat(modname, 0600)) == -1)
		fatal("Ouch, tmp file for modify creat failure");
	for (;;) {
		if (feof(stdin)) {
			printf("Exit\n");
			finish(tfd);
			return;
		}
		printf("\nenter file name:  ");
		if (getline(&name) == 0)
			continue;
		i = 0;
		do {
			if (feof(stdin)) {
				printf("Exit\n");
				finish(tfd);
				return;
			}
			if (i < 0) {
				cfree(ans);
				printf("Please enter the first two characters \n");
			}
			printf("add, change, delete or correct ?  ");
			getline(&ans);
			i = lookup(ans, cmds);
		} while (i < 0);
		switch (i) {
		case 0:
			add(name);
			break;
		case 1:
			change(name);
			break;
		case 2:
			delete(name);
			break;
		case 3:
			correct(name);
			break;
		default:
			printf("bye\n");
		}
		cfree(name);
	}
}

cmp(a, b)
struct entry *a, *b;
{
	register char *p, *q;

	p = a->name;
	q = b->name;
	for (; *p == *q; p++, q++)
		if (*p == 0)
			return (0);
	return (*p - *q);
}

usage()
{
	printf("\nusage: upkeep [-flags] [directory]\n");
	printf("flags:\ti = initialize .contents file\n");
	printf("\tm = modify .contents file\n");
	printf("\td = list difference between .contents file and directory\n");
	printf("\tf = fast (non interactive) directory update\n");
	printf("\ts = slow (interactive) directory update\n");
	printf("\tl = list .contents file\n");
	exit(1);
}

fatal(fmt, a, b, c)
char *fmt;
{
	fprintf(stderr, fmt, a, b, c);
	fprintf(stderr, "\n");
	exit(1);
}

warn(fmt, a, b, c)
char *fmt;
{
	fprintf(stderr, "warning: ");
	fprintf(stderr, fmt, a, b, c);
	fprintf(stderr, "\n");
}

struct entry *
readc(file)
char *file;
{
	register struct entry *p;
	register int fd;
	struct stat st;
	int n;

	if (stat(file, &st) == -1)
		fatal("%s: does not exist", cfile);
	if (st.st_size > 32767L - NADD * sizeof(struct entry))
		fatal("%s: too large", cfile);
	n = st.st_size;
	if (table)
		free(table);
	if ((p = (struct entry *)malloc(n + NADD * sizeof(struct entry))) == 0)
		fatal("cannot allocate memory");
	if ((fd = open(file, 0)) == -1)
		fatal("%s: cannot open", cfile);
	if (read(fd, p, n) != n)
		fatal("%s: cannot read", cfile);
	close(fd);
	table = p;
	endc = p + n / sizeof(struct entry);
	return (p);
}

diff()
{
	register struct entry *ep;
	register int fd, n;
	struct stat st;
	char changed;
	char name[15];
	int nlisted, nchanged, npresent;

	nlisted = nchanged = npresent = 0;
	mktmps();
	fd = setup();
	while ((n = read(fd, &dbuf, sizeof(dbuf))) == sizeof(dbuf)) {
		if (getname(name) == 0)
			continue;
		if (stat(name, &st) == -1)
			warn("%s: cannot stat", name);
		if ((ep = find(start, last, name)) == 0) {
			nlisted++;
			out(tmp[0].fp, "   %s", name);
			continue;
		}
		changed = 0;
		if ((st.st_mode & 07777) != ep->mode) {
			changed = 1;
			out(tmp[2].fp, "   %s: mode has changed\n   \tmode is: %04o, should be: %04o", name, st.st_mode & 07777, ep->mode);
		}
		if (ep->uid != st.st_uid) {
			changed = 1;
			out(tmp[2].fp, "   %s: uid has changed\n   \tuid is: %3u, should be: %3u", name, st.st_uid, ep->uid);
		}
		if (ep->gid != st.st_gid) {
			changed = 1;
			out(tmp[2].fp, "   %s: gid has changed\n   \tgid is: %3u, should be: %3u", name, st.st_gid, ep->gid);
		}
		if (changed == 1)
			nchanged++;
		ep->mode |= SEEN;
	}
	if (n == -1)
		fatal("read error on specified directory");
	close(fd);
	for (ep = start; ep < last; ep++)
		if ((ep->mode & SEEN) == 0) {
			npresent++;
			out(tmp[1].fp, "   %s", ep->name);
		}
	fclose(tmp[0].fp);
	fclose(tmp[1].fp);
	fclose(tmp[2].fp);
	if (nlisted)
		show(tmp[0].name, "Files not listed:");
	if (npresent)
		show(tmp[1].name, "Files not present:");
	if (nchanged)
		show(tmp[2].name, "Files that have been changed:");
	unlink(tmp[0].name);
	unlink(tmp[1].name);
	unlink(tmp[2].name);
}

struct entry *
find(lo, hi, name)
struct entry *lo, *hi;
char *name;
{
	register struct entry *ep;

	for (ep = lo; ep < hi; ep++)
		if (strcmp(ep->name, name) == 0)
			return (ep);
	return (0);
}

out(fp, fmt, a, b, c, d)
FILE *fp;
char *fmt;
{
	fprintf(fp, fmt, a, b, c, d);
	fprintf(fp, "\n");
}

show(file, title)
char *file, *title;
{
	register FILE *fp;
	char c;
	static int first = 0;

	if ((fp = fopen(file, "r")) == NULL)
		fatal("cannot open temporary file");
	if (first == 0)
		first = 1;
	else
		fprintf(stdout, "\n\n");
	fprintf(stdout, "%s\n", title);
	for (c = getc(fp); !feof(fp); c = getc(fp))
		putc(c, stdout);
	fclose(fp);
}

mktmps()
{
	register int i;

	for (i = 0; i < 3; i++) {
		strcpy(tmp[i].name, tmpname);
		mktemp(tmp[i].name);
		tmp[i].fp = fopen(tmp[i].name, "w");
		if (tmp[i].fp == NULL)
			fatal("cannot create temporary file");
	}
}

/* a line of the input without the blanks around it, backslash and newline go on in the next line; its length */
getline(pp)
char **pp;
{
	register char *p;
	register int c;

	if ((*pp = p = calloc(1, LINE + 1)) == 0)
		fatal("getline: cannot allocate memory");
	do
		c = getchar();
	while (c == ' ' || c == '\t');
	while (c != EOF) {
		if (c == '\n') {
			if (p == *pp || p[-1] != '\\')
				break;
			p--;
		} else {
			if (p >= *pp + LINE)
				fatal("getline: line too long");
			*p++ = c;
		}
		c = getchar();
	}
	while (p > *pp && (p[-1] == ' ' || p[-1] == '\t'))
		p--;
	*p = 0;
	return (p - *pp);
}

lookup(s, tab)
char *s;
char **tab;
{
	register int i, n, found;

	i = n = 0;
	for (; tab[i]; i++)
		if (prefix(s, tab[i])) {
			n++;
			found = i;
		}
	if (n == 0)
		found = -1;
	else if (n > 1)
		found = -2;
	return (found);
}

prefix(s, t)
register char *s, *t;
{
	if (*s == 0)
		return (0);
	while (*s)
		if (lower(*s++) != lower(*t++))
			return (0);
	return (1);
}

lower(c)
register int c;
{
	if (c >= 'A' && c <= 'Z')
		c += 'a' - 'A';
	return (c);
}

finish(tfd)
int tfd;
{
	register struct entry *ep;
	struct stat st;
	int nfd;
	char cmd[80];

	for (ep = start; ep < last; ep++) {
		if ((ep->mode & DELETE) != 0) {
			if (stat(ep->name, &st) != 0)
				continue;
			if (st.st_mode & S_IFDIR) {
				strcpy(cmd, "rm -rf ");
				strcat(cmd, ep->name);
				system(cmd);
				printf("%s DELETED\n\n", ep->name);
			} else {
				if (unlink(ep->name) == -1)
					fatal("%s: cannot unlink\n", ep->name);
				printf("%s DELETED\n\n", ep->name);
			}
		} else if (write(tfd, ep, sizeof(struct entry)) == -1)
			fatal("Ouch, write failed on .contents file");
	}
	if (close(tfd) == -1)
		fatal("Ouch, close failed on modify temp file");
	start = readc(modname);
	last = endc;
	signal(SIGINT, SIG_IGN);
	if ((nfd = creat(CONTENTS, 0600)) == -1)
		fatal("Ouch, creat of updated .contents file failure");
	if (write(nfd, start, (last - start) * sizeof(struct entry)) == -1)
		fatal("Ouch, write failed while making updated version of .contents file");
	close(nfd);
	if (unlink(modname) == -1)
		fatal("%s: cannot unlink", modname);
	signal(SIGINT, onintr);
}

add(name)
char *name;
{
	struct stat st;
	struct entry *ep;

	if ((ep = find(start, last, name)) != 0) {
		if ((ep->mode & DELETE) == 0) {
			printf("%s already exist in .contents file\n", name);
			return;
		}
		ep->mode &= ~DELETE;
		printf("%s delete action neutralized\n", name);
		return;
	}
	if (stat(name, &st) == -1) {
		printf("%s must be in directory before added to .contents file\n", name);
		return;
	}
	if (++nadd > NADD) {
		printf("max number of additions exceeded, no action taken on %s\n", name);
		return;
	}
	last->mode = st.st_mode & 07777;
	last->uid = st.st_uid;
	last->gid = st.st_gid;
	strcpy(last->name, name);
	last++;
	printf("%s ADDED\n", name);
}

delete(name)
char *name;
{
	register struct entry *ep;

	if ((ep = find(start, last, name)) == 0)
		printf("%s does not exist in the .contents file\n", name);
	else
		ep->mode |= DELETE;
}

change(name)
char *name;
{
	register int i;
	int val;
	char *ans;
	struct entry *ep;

	if ((ep = find(start, last, name)) == 0) {
		printf("%s ? there is no such file in the .contents file! $*+:@#)&%\n", name);
		return;
	}
	if ((ep->mode & DELETE) != 0) {
		printf("%s was marked DELETE\n", name);
		return;
	}
	i = 0;
	for (;;) {
		if (feof(stdin))
			return;
		if (i < 0)
			printf("huh ? what's that again ?\n");
		pentry(ep, name);
		printf("enter field(mode, uid, gid or done):  ");
		getline(&ans);
		if ((i = lookup(ans, fields)) < 0)
			continue;
		cfree(ans);
		switch (i) {
		case 0:
			printf("enter mode:  ");
			if (getline(&ans) == 0) {
				printf("Please re-enter\n");
				break;
			}
			val = -1;
			sscanf(ans, "%o", &val);
			if (val < 0 || val > 07777) {
				printf("%o: illegal mode\n", val);
				break;
			}
			if (chmod(name, val) == -1) {
				printf("%s cannot chmod\n", name);
				break;
			}
			ep->mode = val;
			break;
		case 1:
			printf("enter uid:  ");
			if (getline(&ans) == 0) {
				printf("Please re-enter\n");
				break;
			}
			if ((val = atoi(ans)) < 0) {
				printf("%s: illegal uid\n", ans);
				break;
			}
			if (chown(name, val, ep->gid) == -1) {
				printf("%s: cannot chown\n", name);
				break;
			}
			ep->uid = val;
			break;
		case 2:
			printf("enter gid:  ");
			if (getline(&ans) == 0) {
				printf("Please re-enter\n");
				break;
			}
			if ((val = atoi(ans)) < 0) {
				printf("%s: illegal gid\n", ans);
				break;
			}
			if (chown(name, ep->uid, val) == -1) {
				printf("%s: cannot chown\n", name);
				break;
			}
			ep->gid = val;
			break;
		case 3:
			return;
		default:
			printf("pray and try again\n");
		}
		cfree(ans);
		i = 0;
	}
}

correct(name)
char *name;
{
	register int i;
	char *ans;
	struct entry *ep;
	struct stat st;

	if ((ep = find(start, last, name)) == 0) {
		printf("%s ? but its not in the .contents file !!!\n", name);
		return;
	}
	if ((ep->mode & DELETE) != 0) {
		printf("%s was marked DELETE, why don't you think it over first\n", name);
		return;
	}
	if (stat(name, &st) == -1) {
		printf("%s : cannot stat\n", name);
		return;
	}
	if ((st.st_mode & 07777) == ep->mode && ep->uid == st.st_uid && ep->gid == st.st_gid) {
		printf("%s: same in both .contents and directory\n", name);
		return;
	}
	i = 0;
	do {
		if (feof(stdin)) {
			printf("no correction\n");
			return;
		}
		if (i < 0) {
			cfree(ans);
			printf("What ? Try again\n");
		}
		pentry(ep, name);
		printf("make correction (yes or no) ?  ");
		getline(&ans);
		i = lookup(ans, yesno);
	} while (i < 0);
	cfree(ans);
	if (i) {
		if (chmod(ep->name, ep->mode) == -1)
			warn("%s: cannot chmod", ep->name);
		if (chown(ep->name, ep->uid, ep->gid) == -1)
			warn("%s: cannot chown", ep->name);
		pentry(ep, name);
	} else
		printf("no correction\n");
}

pentry(ep, name)
struct entry *ep;
char *name;
{
	struct stat st;

	if (stat(name, &st) == -1) {
		printf("%s: cannot stat\n", name);
		return;
	}
	printf("name %s\n", name);
	printf("Directory:\tmode: %4o\tuid: %3d\tgid: %3d\n", st.st_mode & 07777, st.st_uid, st.st_gid);
	printf(".contents:\tmode: %4o\tuid: %3d\tgid: %3d\n", ep->mode, ep->uid, ep->gid);
}

/* the entries of .contents, and the directory open for reading */
setup()
{
	int fd;

	start = readc(CONTENTS);
	last = endc;
	if ((fd = open(".", 0)) == -1)
		fatal("cannot open specified directory");
	return (fd);
}

getname(name)
char *name;
{
	int i;

	if (dbuf.d_ino == 0 || dbuf.d_name[0] == '.' && (dbuf.d_name[1] == '.' || dbuf.d_name[1] == 0))
		return (0);
	for (i = 0; i < DIRSIZ; i++)
		name[i] = dbuf.d_name[i];
	name[DIRSIZ] = 0;
	return (1);
}

update(inter)
int inter;
{
	register struct entry *ep;
	register int fd, n;
	struct stat st;
	int updated, changed;
	char name[15];
	char cmd[80];

	fd = setup();
	while ((n = read(fd, &dbuf, sizeof(dbuf))) == sizeof(dbuf)) {
		if (getname(name) == 0)
			continue;
		if (stat(name, &st) == -1)
			warn("%s: cannot stat", name);
		if ((ep = find(start, last, name)) == 0) {
			printf("%s:\tshould not be in directory\n", name);
			if (inter == 1 && ask() == 0)
				printf("%s:\t[not updated]\n\n", name);
			else if (st.st_mode & S_IFDIR) {
				strcpy(cmd, "rm -rf ");
				strcat(cmd, name);
				system(cmd);
				printf("%s:\t[removed]\n\n", name);
			} else if (unlink(name) == -1)
				warn("%s: cannot remove", name);
			else
				printf("%s:\t[removed]\n\n", name);
			continue;
		}
		updated = changed = 0;
		if ((st.st_mode & 07777) != ep->mode) {
			changed = 1;
			printf("%s:\tmode is: %04o,  should be: %04o\n", name, st.st_mode & 07777, ep->mode);
			if (inter != 1 || ask() != 0) {
				if (chmod(name, ep->mode) == -1)
					printf("%s cannot chmod\n", name);
				else
					updated = 1;
			}
		}
		if (ep->uid != st.st_uid) {
			changed = 1;
			printf("%s:\tuid  is: %4u,  should be: %4u\n", name, st.st_uid, ep->uid);
			if (inter != 1 || ask() != 0) {
				if (chown(name, ep->uid, ep->gid) == -1)
					printf("%s cannot chown\n", name);
				else
					updated = 1;
			}
		}
		if (ep->gid != st.st_gid) {
			changed = 1;
			printf("%s:\tgid  is: %4u,  should be: %4u\n", name, st.st_gid, ep->gid);
			if (inter != 1 || ask() != 0) {
				if (chown(name, ep->uid, ep->gid) == -1)
					printf("%s cannot chown\n", name);
				else
					updated = 1;
			}
		}
		if (updated == 1) {
			if (stat(name, &st) == -1)
				warn("%s: cannot stat", name);
			printf("%s:\t[updated]\n\n", name);
		} else if (inter == 1 && changed == 1)
			printf("\n");
		ep->mode |= SEEN;
	}
	if (n == -1)
		fatal("read error on specified directory");
	for (ep = start; ep < last; ep++)
		if ((ep->mode & SEEN) == 0)
			printf("%s:\t[not in directory]\n", ep->name);
	close(fd);
}

ask()
{
	register int i;
	char *ans;

	i = 0;
	do {
		if (i < 0) {
			cfree(ans);
			printf("What ? Try again\n");
		}
		printf("Update directory (yes or no) ?  ");
		if (getline(&ans) == 0) {
			printf("\n");
			if (feof(stdin)) {		/* no more answers: no */
				cfree(ans);
				clearerr(stdin);
				return (0);
			}
		}
		i = lookup(ans, yesno);
	} while (i < 0);
	cfree(ans);
	return (i);
}

onintr()
{
	unlink(tmp[0].name);
	unlink(tmp[1].name);
	unlink(tmp[2].name);
	unlink(modname);
	exit(1);
}
