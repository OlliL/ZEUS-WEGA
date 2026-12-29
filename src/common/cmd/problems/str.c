/*
 * str - the input of a software trouble report (str(M), strfile(5)).
 * No source known: written from the binary (/usr/bin/str of ZEUS 3.21: str.c 1.5, getfield.c 1.2 05/27/84);
 * the names are guessed (the binary is stripped).
 */

#include <stdio.h>
#include <sys/types.h>
#include <ctype.h>
#include <signal.h>
#include <time.h>
#include <sys/lockblk.h>
#include <sys/utsname.h>

#ifdef ZEUS
#define SYSNAME	"ZEUS"
#define OSVERS	"\nOperating System Version: zeus "
#else
#define SYSNAME	"WEGA"
#define OSVERS	"\nOperating System Version: wega "
#endif

static char sccsid[] = "@[$]str.c\t1.5  05/27/84 10:07:20 - Zilog Inc";
char	tmpname[] = "/tmp/t.XXXXXX";		/* the report */
char	desname[] = "/tmp/t.XXXXXX";		/* the description, what the editor gets */
char	strdir[] = "/usr/lib/problems/";
char	scrbdate[] = "/usr/lib/problems/scrb_date";
char	strseq[] = "/usr/lib/problems/seqno";
char	strsum[] = "/usr/lib/problems/strfile";

int	(*osig[3])();
int	(*csig[3])();
char	opendate[6];
char	*seqfile;
char	*dir;
char	*sumfile;
char	*sum[9];
char	fname[64];
struct	utsname un;
char	*osvers;
char	*delims;
FILE	*tmpfp;
FILE	*desfp;
char	**labels;
char	**prompts;
int	last;
int	mflag;
int	lflag;
int	cflag;
int	sflag;
int	maxprompt;
int	maxfield;
char	*seqno;

char	*malloc(), *mktemp(), *getlogin(), *getseq(), *fmttime(), *getdate(), *parse();
struct tm *localtime();
int	quit();

/*
 * a line of the summary file that is still open: its date into opendate (not called)
 */
isopen(line, unused)
char *line;
{
	register char *p;
	register int i;

	if (strncmp(line, "open", 4))
		return (0);
	p = line + 6;
	while (*p++ != ':')
		;
	for (i = 0; *p != ':'; p++, i++)
		opendate[i] = *p;
	opendate[i] = '\0';
	return (1);
}

fatal(msg, code)
char *msg;
{
	fprintf(stderr, "%s\n", msg);
	unlink(tmpname);
	unlink(desname);
	exit(code);
}

quit()
{
	signal(SIGHUP, SIG_IGN);
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	unlink(tmpname);
	unlink(desname);
	signal(SIGHUP, csig[0]);
	signal(SIGINT, csig[1]);
	signal(SIGQUIT, csig[2]);
	exit(-1);
}

char	editor[] = "/bin/vi";
char	sdelim[] = "\n\n\n\n\n\n\n\n\n\177\n\n\n\n";
char	*keys[] = {
	"Title:",
	"Program(s) Affected:",
	"Document(s) Affected:",
	"Problem Severity:",
	0
};
char	*slabels[] = {
	"User Name: ",
	"Business Name: ",
	"Business Address: ",
	"City, State, ZIP: ",
	"Business Phone: ",
	"\n\nTitle: ",
	"Program(s) Affected: ",
	"Document(s) Requiring Change: ",
	"\n\nProblem Severity: ",
	"Problem Description:\n",
	"\nblank",
	"\nResponse: ",
	"\nAssigned To: ",
	"\nStatus: ",
	0
};
char	*sprompts[] = {
	"User Name: ",
	"Business Name: ",
	"Business Address: ",
	"City, State, ZIP: ",
	"Business Phone: ",
	"Title: (brief one-line description) ",
	"Program Affected: (cr if not known) ",
	"Documents Affected By STR Solution: ",
	"Type of problem: (? for help) ",
	"Problem description: (end with ctrl-d, !e [editor] to edit, VI default )\n",
	"What now? (s to submit, !e [editor name] to edit, or q to quit) ",
	0
};
char	*months[] = {
	"January", "February", "March", "April", "May", "June", "July",
	"August", "September", "October", "November", "December", 0
};
char	*days[] = {
	"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday", 0
};
int	again = 0;
int	field = 0;

main(argc, argv)
char **argv;
{
	register char *p;
	register int c;
	register int unused;

	init(argv);
	printf("Would you like a copy of this trouble\nreport sent to you via mail(1)? (y/anything) ");
	if (yes())
		mflag = 1;
	else
		mflag = 0;
	printf("\t\t%s %s Trouble Report.\n", SYSNAME, "Software");
	while (field <= maxfield) {
		p = malloc(8182);
		if ((c = getfield(prompts[field], delims[field], p)) && field < maxprompt) {
			if (strlen(p) > 0) {
				last = field;
				putfield(tmpfp, labels[field++], p);
			}
			free(p);
			fprintf(stderr, "Editor available during DESCRIPTION field \n");
			continue;
		}
		switch (field) {
		case 0:
		case 1:
		case 2:
		case 3:
			putfield(tmpfp, labels[field], p);
			free(p);
			last = field;
			field++;
			break;
		case 4:
			putfield(tmpfp, labels[field], p);
			free(p);
			last = field;
			field++;
			uname(&un);
			osvers = un.version;
			putfield(tmpfp, OSVERS, osvers);
			break;
		case 5:
		case 6:
		case 7:
			putfield(tmpfp, labels[field], p);
			free(p);
			last = field;
			field++;
			break;
		case 8:
			while (!chktype(p)) {
				if (*p != '?')
					invalid(p);
				c = getfield(prompts[field], delims[field], p);
			}
			putfield(tmpfp, labels[field], p);
			putfield(tmpfp, "\n", 0);
			free(p);
			last = field;
			field++;
			break;
		case 9:
			nextfile();
			if (strlen(p))
				putfield(tmpfp, labels[field], p);
			else
				putfield(tmpfp, labels[field], 0);
			putfield(tmpfp, 0, " ");
			edit(c);
			free(p);
			last = field;
			field++;
			break;
		case 10:
			edit(c);
			if (c)
				break;
			if (*p == 'q')
				quit();
			if (*p == 's') {
				last = field;
				field++;
				free(p);
				submit();
			}
			break;
		default:
			fatal("fatal error: unable to complete", -29);
		}
	}
	if (lflag)
		listing();
	if (mflag)
		mailcopy();
}

init(argv)
char **argv;
{
	register char *p;
	register char *q;

	options(argv);
	p = mktemp(tmpname);
	catch();
	if ((tmpfp = fopen(p, "a")) == NULL)
		fatal("creation of temp file failed\n", -7);
	q = mktemp(desname);
	if ((desfp = fopen(q, "a")) == NULL)
		fatal("creation of temp file failed\n", -7);
	if (sflag) {
		prompts = sprompts;
		labels = slabels;
		maxfield = 13;
		maxprompt = 9;
		delims = sdelim;
		dir = strdir;
		seqfile = strseq;
		sumfile = strsum;
	}
	last = field - 1;
	initsum();
}

putfield(fp, label, val)
FILE *fp;
char *label, *val;
{
	if (strcmp(label, 0))
		fprintf(fp, "%s", label);
	if (strcmp(val, 0))
		fprintf(fp, "%s\n", val);
}

runedit()
{
	int status;
	int pid;

	ignsig();
	if ((pid = fork()) == -1)
		fatal("bad fork", -4);
	if (pid == 0) {
		execl(editor, editor, desname, 0);
		fprintf(stderr, "Unknown editor %s: starting the default editor\n", editor[5]);
		execl("/bin/vi", "vi", desname, 0);
		fatal("Unable to start editor \n", -9);
	}
	wait(&status);
	catch();
}

report(in, out, seq)
FILE *in, *out;
char *seq;
{
	register char *buf;
	long t;
	struct tm *tm;
	char *cp;

	buf = malloc(256);
	cp = getlogin();
	fprintf(out, "\t%s# %s\n\tSubmitted By: %s\n", "STR", seq, cp);
	time(&t);
	tm = localtime(&t);
	cp = fmttime(tm);
	fprintf(out, "\tFiled On: %s, %s %d, 19%d at %s\n", days[tm->tm_wday], months[tm->tm_mon], tm->tm_mday,
	    tm->tm_year, cp);
	fprintf(out, "\n\n");
	rewind(in);
	while (fgets(buf, 256, in) != NULL) {
		parse(buf);
		fputs(buf, out);
	}
	fclose(out);
	fclose(in);
	chmod(fname, 0666);
	unlink(desname);
	unlink(tmpname);
}

neweditor()
{
	register char *p;
	register char *buf;

	buf = malloc(256);
	p = buf;
	gets(buf);
	for (; *p == ' '; p++)
		if (*p == '\0')
			break;
	if (strlen(p) > 0)
		strcpy(&editor[5], p);
	free(buf);
	return (0);
}

options(argv)
char **argv;
{
	register char **ap;

	lflag = 0;
	cflag = 0;
	ap = argv;
	sflag++;
	while (*++ap) {
		switch ((*ap)[1]) {
		case 'c':
			cflag++;
			break;
		case 'l':
			lflag++;
			break;
		default:
			fprintf(stderr, "Unknown option %c\n", (*ap)[1]);
			fatal("USAGE: [str] [-c]\n", -13);
			break;
		}
	}
}

submit()
{
	fclose(tmpfp);
	append();
	if ((tmpfp = fopen(tmpname, "a")) == NULL)
		fatal("Unable to read temp file", -32);
	flush(tmpfp);
	file();
}

file()
{
	FILE *fp;

	fclose(tmpfp);
	ignsig();
	seqno = getseq(seqfile);
	strcpy(fname, dir);
	strcat(fname, seqno);
	strcat(fname, ".prob");
	if ((fp = fopen(fname, "w")) == NULL)
		fatal("cannot create output file", -17);
	if ((tmpfp = fopen(tmpname, "r")) == NULL)
		fatal("can't read temp file", -23);
	report(tmpfp, fp, seqno);
	printf("\n\t\tThank you for your submission.\n\t\tIt has been assigned sequence number %s\n", seqno);
	summary(sumfile);
	free(seqno);
	restsig();
}

flush(fp)
FILE *fp;
{
	while (labels[field])
		putfield(fp, labels[field++], " ");
	fclose(fp);
}

char *
getseq(file)
char *file;
{
	register FILE *fp;
	struct lockblk lk;
	int unused;
	long r;
	int seq;
	char *s;

	s = malloc(16);
	lk.lkwhnce = 0;
	lk.lklen = 0;
	lk.lkoff = 0;
	if ((fp = fopen(file, "r")) == NULL)
		fatal("no sequence number file", -21);
	if ((r = lkdata(fileno(fp), 3, &lk)) < 0)
		fatal("unable to lock sequence number", -37);
	fscanf(fp, " %d\n ", &seq);
	fp = freopen(file, "w", fp);
	fprintf(fp, "%d     \n", ++seq);
	if ((r = unlk(fileno(fp), 3, &lk)) < 0)
		fatal("unable to unlock sequence number", -47);
	fclose(fp);
	sprintf(s, "%d", seq);
	strcpy(sum[2], s);
	return (s);
}

restsig()
{
	signal(SIGHUP, osig[0]);
	signal(SIGINT, osig[1]);
	signal(SIGQUIT, osig[2]);
}

ignsig()
{
	osig[0] = signal(SIGHUP, SIG_IGN);
	osig[1] = signal(SIGINT, SIG_IGN);
	osig[2] = signal(SIGQUIT, SIG_IGN);
}

summary(file)
char *file;
{
	register FILE *fp;

	if ((fp = fopen(file, "a")) == NULL)
		fatal("failed to update summary file", -25);
	getdate(scrbdate, sum[1]);
	fprintf(fp, "%s:%s:%s:%s:%s:%s:%s:%s:%s\n", sum[0], sum[1], sum[2], sum[3], sum[4], sum[5], sum[6], sum[7], sum[8]);
	fclose(fp);
}

char *
fmttime(tm)
struct tm *tm;
{
	register char *s;
	register int pm;

	s = malloc(32);
	pm = tm->tm_hour >= 12 ? 1 : 0;
	if (tm->tm_hour >= 13)
		tm->tm_hour -= 12;
	sprintf(s, "%d:%02d %s", tm->tm_hour == 0 ? tm->tm_hour + 12 : tm->tm_hour, tm->tm_min, pm ? "pm" : "am");
	sprintf(sum[4], "%d/%d/%d %d%d", tm->tm_mon + 1, tm->tm_mday, tm->tm_year,
	    tm->tm_hour == 0 ? tm->tm_hour + 12 : tm->tm_hour, tm->tm_min);
	return (s);
}

initsum()
{
	sum[0] = malloc(128);
	strcpy(sum[0], "open");
	sum[1] = malloc(128);
	sum[2] = malloc(128);
	sum[3] = malloc(128);
	sum[4] = malloc(128);
	sum[5] = malloc(128);
	sum[6] = malloc(128);
	sum[7] = malloc(128);
	strcpy(sum[7], "no one");
	sum[8] = malloc(128);
	strcpy(sum[8], "schedule review");
}

edit(c)
register int c;
{
	if (c) {
		fclose(tmpfp);
		runedit();
		if ((tmpfp = fopen(tmpname, "a")) == NULL)
			fatal("can't reopen temp file\n", -17);
	}
}

char *
getdate(file, buf)
char *file, *buf;
{
	register FILE *fp;

	if ((fp = fopen(file, "r")) == NULL)
		fatal("can't find review date", -31);
	fscanf(fp, "%s", buf);
	fclose(fp);
	return (buf);
}

/*
 * a line of the report: the title, the program or document and the severity into the summary
 */
char *
parse(line)
char *line;
{
	register int i;

	for (i = 0; keys[i]; i++) {
		if (strncmp(keys[i], line, strlen(keys[i])) == 0)
			break;
	}
	if (keys[i]) {
		line += strlen(keys[i]);
		while (*line == ' ' || *line == '\t')
			line++;
	}
	switch (i) {
	case 0:
		strncpy(sum[3], line, strlen(line) - 1);
		return (line);
	case 1:
	case 2:
		strncpy(sum[5], line, strlen(line) - 1);
		return (line);
	case 3:
		strncpy(sum[6], line, strlen(line) - 1);
		return (line);
	default:
		return (0);
	}
}

/*
 * copy up to the newline (not called)
 */
copyline(to, from)
char *to, *from;
{
	while (*to != '\n') {
		if (*to == '\0')
			break;
		*to++ = *from++;
	}
	*to = '\0';
}

listing()
{
	register int pid;
	int status;
	int unused2;

	if ((pid = fork()) == -1)
		fatal("unable to start process", -31);
	if (pid == 0) {
		execl("/usr/bin/nq", "nq", fname, 0);
		fatal("failed in attempt to produce listing", -37);
	} else
		wait(&status);
}

catch()
{
	csig[0] = signal(SIGHUP, quit);
	csig[1] = signal(SIGINT, quit);
	csig[2] = signal(SIGQUIT, quit);
}

/*
 * the description goes into the second temporary file
 */
nextfile()
{
	fclose(tmpfp);
	tmpfp = desfp;
}

invalid(s)
char *s;
{
	if (*s == '\0') {
		printf("<cr> is an invalid response.\n");
		return;
	}
	for (; *s; s++) {
		switch (*s) {
		case '\n':
		case '\r':
			printf("<cr>");
			break;
		default:
			if (!isprint(*s))
				printf("^%c", *s + '@');
			else
				putchar(*s);
			break;
		}
	}
	printf(" is an invalid response.\n");
}

/*
 * the description behind the report
 */
append()
{
	register int n;
	register char *buf;
	register int out;
	register int in;

	if ((out = open(tmpname, 2)) == -1)
		fatal("Failed in reading temp file", -3);
	if ((in = open(desname, 0)) == -1)
		fatal("Failed in reading temp file", -3);
	lseek(out, 0L, 2);
	buf = malloc(512);
	while (n = read(in, buf, 512))
		write(out, buf, n);
	close(out);
	close(in);
	free(buf);
}

yes()
{
	register char *p;

	p = malloc(256);
	fgets(p, 256, stdin);
	if (*p == 'y' || *p == 'Y') {
		free(p);
		return (1);
	} else {
		free(p);
		return (0);
	}
}

mailcopy()
{
	register int pid;
	int status;
	int unused;
	char *cp;

	if ((pid = fork()) == -1)
		fatal("unable to start process", -31);
	if (pid == 0) {
		freopen(fname, "r", stdin);
		cp = getlogin();
		execl("/bin/mail", "mail", cp, 0);
		fatal("failed in attempt to mail ", -37);
	} else
		wait(&status);
}
