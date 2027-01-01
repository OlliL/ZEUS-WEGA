static char sccsid[] = "@[$]flow.c\t2.4  05/27/84 09:25:36 - Zilog Inc";

/*
 * flow - the call graph of C programs (CALLS, CALLEDBY, RESIDES).
 * No source known: written from the binary (/usr/bin/flow of WEGA, a program of Zilog).
 * The names are guessed. <sys/param.h> is not used: its entries in the symbol table of the compiler place the unused
 * frame words of the register locals, as does the static of mktrace behind its register locals.
 */

#include <stdio.h>
#include <signal.h>

#define MAXF	100
#define LSIZE	512
#define MAXI	8

struct tlist {
	char *name;
	struct tlist *next;
};

struct tlist *thead = NULL;
struct tlist *ttail = NULL;
struct tlist *fhead = NULL;
struct tlist *ftail = NULL;

struct tfile {
	FILE *fp;
	char *tmpl;
	char *name;
} tf[3] = {
	{ NULL, "/tmp/flowA.XXXXXX", "" },
	{ NULL, "/tmp/flowB.XXXXXX", "" },
	{ NULL, "/tmp/flowC.XXXXXX", "" },
};

char *sortcmd = "sort -bu %s >> %s";
char *prefix = "flow";
int cflag = 0;
int bflag = 0;
int rflag = 0;
int sflag = 0;

char *csrc[MAXF];
char *tsrc[MAXF];
int ncsrc;
int ntsrc;
char *incv[MAXI];

char *tmpadd();
char *newname();
char suffix();
int cleanup();

main(argc, argv)
int argc;
char **argv;
{
	register int i;

	getargs(argc, argv);
	if (signal(SIGHUP, SIG_IGN) != SIG_IGN)
		signal(SIGHUP, cleanup);
	if (signal(SIGINT, SIG_IGN) != SIG_IGN)
		signal(SIGINT, cleanup);
	if (signal(SIGQUIT, SIG_IGN) != SIG_IGN)
		signal(SIGQUIT, cleanup);
	if (ncsrc > 0)
		printf("flow: creating trace files\n");
	for (i = 0; i < ncsrc; i++)
		mktrace(csrc[i]);
	printf("%sprocessing trace files\n", ncsrc > 0 ? "      " : "flow: ");
	for (i = 0; i < 3; i++) {
		tf[i].name = tmpadd(tf[i].tmpl, &thead, &ttail, 0);
		tf[i].fp = fopen(tf[i].name, "w");
		if (tf[i].fp == NULL)
			fatal("Cannot create temporary file");
	}
	for (i = 0; i < ntsrc; i++)
		readtrace(tsrc[i]);
	for (i = 0; i < 3; i++)
		fclose(tf[i].fp);
	if (cflag)
		gencalls(tf[0].name);
	tmprm(tf[0].name, &thead, &ttail);
	if (bflag)
		gencalled(tf[1].name);
	tmprm(tf[1].name, &thead, &ttail);
	if (rflag)
		genresides(tf[2].name);
	tmprm(tf[2].name, &thead, &ttail);
	tmprm("all", &thead, &ttail);
	exit(0);
}

int ninc = 0;

/* an option -I for cpp */
addinc(p)
char *p;
{
	if (ninc >= MAXI)
		fatal(" Too many -I options ");
	incv[ninc++] = p;
}

getargs(argc, argv)
int argc;
char **argv;
{
	register int i;
	register char *p;
	char c;

	argc--;
	argv++;
	while (argc > 0 && **argv == '-') {
		for (p = *argv + 1; *p; p++) {
			switch (*p) {
			case 'c':
				cflag = 1;
				break;
			case 'b':
				bflag = 1;
				break;
			case 'r':
				rflag = 1;
				break;
			case 's':
				sflag = 1;
				break;
			case 'o':
				if (*++argv == NULL) {
					fprintf(stderr, "Missing output prefix for `-o' option\n");
					fatal("Usage: flow [-cbrso ] [ output prefix ] files");
				}
				prefix = *argv;
				argc--;
				break;
			case 'I':
				p[-1] = '-';		/* the rest of the word is the directory */
				addinc(p - 1);
				p += strlen(p) - 1;
				break;
			default:
				fprintf(stderr, "-%c: Invalid option\n", *p);
				fatal("Usage: flow [-cbrso ] [ output prefix ] files");
				break;
			}
		}
		argc--;
		argv++;
	}
	for (i = 0; i < argc; i++) {
		p = argv[i];
		c = suffix(p);
		if (c == 'c') {
			if (ncsrc >= MAXF)
				fatal("Too many C source files.  Limit is %d", MAXF);
			csrc[ncsrc++] = p;
			p = newname(p, 't');
			c = 't';
		}
		if (c == 't') {
			if (ntsrc >= MAXF)
				fatal("Too many trace files.  Limit is %d", MAXF);
			tsrc[ntsrc++] = p;
		} else if (argv[i][0] == '-' && argv[i][1] == 'I')
			addinc(argv[i]);
		else
			warning("`%s' Not a C or trace file - file ignored", argv[i]);
	}
	if (ncsrc == 0 && ntsrc == 0)
		fatal("Usage: flow [-cbrso ] [ output prefix ] files");
	if (!cflag && !bflag && !rflag)
		cflag = bflag = rflag = 1;
}

readtrace(name)
char *name;
{
	register int n;
	char line[LSIZE];
	char file[LSIZE];
	char func[LSIZE];
	FILE *fp;

	n = 0;
	file[0] = func[0] = '\0';
	if (!sflag)
		tmpadd(name, &thead, &ttail, 1);
	if ((fp = fopen(name, "r")) == NULL)
		fatal("'%s': Cannot open trace file", name);
	while (fgets(line, LSIZE, fp)) {
		line[strlen(line) - 1] = '\0';
		if (line[0] == '+') {
			if (rflag)
				strcpy(file, line + 1);
		} else if (line[0] == '-') {
			if (n == 1)
				fprintf(tf[0].fp, "%s *nobody\n", func);
			n = 1;
			strcpy(func, line + 1);
			if (rflag) {
				fprintf(tf[2].fp, "%s %s\n", file, func);
				if (ferror(tf[2].fp))
					fatal("Error on output to RESIDES temporary file");
			}
		} else {
			if (strcmp(line, "*???*") == 0)
				strcpy(line, "(*func)()");
			if (cflag)
				fprintf(tf[0].fp, "%s %s\n", func, line);
			if (bflag) {
				fprintf(tf[1].fp, "%s %s\n", line, func);
				if (ferror(tf[1].fp))
					fatal("Error on output to CALLED temporary file");
			}
			n++;
		}
	}
	if (n == 1)
		fprintf(tf[0].fp, "%s *nobody\n", func);
	if (n == 0 && rflag)
		fprintf(tf[2].fp, "%s *nobody\n", file);
	fclose(fp);
	if (!sflag)
		tmprm(name, &thead, &ttail);
}

gencalls(name)
char *name;
{
	static char *tmpl = "/tmp/flowF.XXXXXX";
	char *tmp;
	char cmd[LSIZE];

	printf("      generating CALLS file\n");
	sprintf(cmd, "sort -bu %s -o %s", name, name);
	if (system(cmd))
		fatal("Error while sorting CALLEDBY data");
	tmp = tmpadd(tmpl, &thead, &ttail, 0);
	format(name, tmp, "FUNCTION CALLS", "function\tcalls", "CALLS");
}

gencalled(name)
char *name;
{
	static char *tmpl = "/tmp/flowD.XXXXXX";
	char *tmp;
	char a[128];
	char b[128];
	char line[LSIZE];
	FILE *in;
	FILE *out;

	printf("      generating CALLED file\n");
	if ((in = fopen(name, "r")) == NULL)
		fatal("Cannot open intermediate input file");
	tmp = tmpadd(tmpl, &thead, &ttail, 0);
	if ((out = fopen(tmp, "w")) == NULL)
		fatal("Cannot open temporary output file");
	while (fgets(line, LSIZE, in)) {
		sscanf(line, "%s %s", a, b);
		if (!lookup(a, fhead))
			tmpadd(a, &fhead, &ftail, 1);
	}
	lseek(fileno(in), 0L, 0);
	while (fgets(line, LSIZE, in)) {
		sscanf(line, "%s %s", a, b);
		if (!lookup(b, fhead))
			fprintf(out, "%s *nobody\n", b);
	}
	fclose(in);
	fclose(out);
	sprintf(line, "sort -bu %s %s -o %s", name, tmp, name);
	if (system(line))
		fatal("Error while sorting CALLEDBY data");
	tmprm(tmp, &thead, &ttail);
	tmp = tmpadd(tmpl, &thead, &ttail, 0);
	format(name, tmp, "FUNCTION IS CALLED BY", "called\tis called by", "CALLEDBY");
}

genresides(name)
char *name;
{
	static char *tmpl = "/tmp/flowE.XXXXXX";
	char *tmp;
	char a[128];
	char b[128];
	char last[128];
	char line[LSIZE];
	FILE *in;
	FILE *out;
	int cnt = 0;

	printf("      generating RESIDES file\n");
	sprintf(line, "sort -bu %s -o %s", name, name);
	if (system(line))
		fatal("Error while sorting RESIDES data");
	tmp = tmpadd(tmpl, &thead, &ttail, 0);
	if ((out = fopen(tmp, "w")) == NULL)
		fatal("Cannot create temporary file");
	if ((in = fopen(name, "r")) == NULL)
		fatal("Cannot open intermediate file");
	last[0] = '\0';
	header(out, "FILE CONTAINS FUNCTION", "file name\tfunction");
	while (fgets(line, LSIZE, in)) {
		sscanf(line, "%s %s", a, b);
		if (strcmp(a, last)) {
			strcpy(last, a);
			cnt = 0;
			entry(out, a, &cnt);
		}
		entry(out, b, &cnt);
	}
	fprintf(out, "\n.sp\n.TE\n.bp");
	cnt = 0;
	last[0] = '\0';
	header(out, "FUNCTION RESIDES IN FILE", "function\tfile name");
	fclose(in);
	sprintf(line, "sort -bu +1 %s -o %s", name, name);
	if (system(line))
		fatal("Error while sorting RESIDES data");
	if ((in = fopen(name, "r")) == NULL)
		fatal("Cannot open intermediate file");
	while (fgets(line, LSIZE, in)) {
		sscanf(line, "%s %s", a, b);
		if (strcmp(b, last)) {
			strcpy(last, b);
			cnt = 0;
			entry(out, b, &cnt);
		}
		entry(out, a, &cnt);
	}
	fprintf(out, "\n.sp\n.TE\n");
	fclose(in);
	fclose(out);
	tmprm(name, &thead, &ttail);
	sprintf(line, "tbl %s | nroff -ms | col > %5s.RESIDES", tmp, prefix);
	if (system(line))
		fatal("Error while formatting RESIDES data");
	tmprm(tmp, &thead, &ttail);
}

header(fp, title, hdr)
FILE *fp;
char *title;
char *hdr;
{
	fprintf(fp, ".nr LL 7i\n");
	fprintf(fp, ".LP\n");
	fprintf(fp, ".TS H\n");
	fprintf(fp, "expand, box;\n");
	fprintf(fp, "c s s s s s\n");
	fprintf(fp, "c | c s s s s\n");
	fprintf(fp, "l | l | l | l | l | l.\n");
	fprintf(fp, "%s\n", title);
	fprintf(fp, ".sp\n");
	fprintf(fp, "=\n");
	fprintf(fp, "%s\n", hdr);
	fprintf(fp, "=\n");
	fprintf(fp, ".TH");
	if (ferror(fp))
		fatal("Error on output to temporary file");
}

entry(fp, name, cnt)
FILE *fp;
char *name;
int *cnt;
{
	if (*cnt == 0)
		fprintf(fp, "\n");
	(*cnt)++;
	if (*cnt > 6) {
		fprintf(fp, "\n\t");
		*cnt = 2;
	}
	fprintf(fp, "%s\t", name);
	if (ferror(fp))
		fatal("Error on output to temporary file");
}

mktrace(src)
char *src;
{
	register int first, n;
	register int i, j;
	static char *tmpl = "/tmp/flow.XXXXXX";
	char line[LSIZE];
	char cmd[LSIZE];
	char tmpname[26];
	char *t1;
	char *t2;
	char *av[10 + MAXI];
	char *ifile;
	FILE *in;
	FILE *o1;
	FILE *o2;

	first = 1;
	av[0] = "/lib/cpp";
	av[1] = "-P";
	av[2] = src;
	av[3] = ifile = newname(src, 'i');
	if (ninc) {
		for (i = 4, j = 0; j < ninc; i++, j++)
			av[i] = incv[j];
		av[i] = NULL;
	} else
		av[4] = NULL;
	if (run(av, 0, NULL, NULL) == -1)
		fatal("C preprocessing failure");
	strcpy(tmpname, tmpl);
	mktemp(tmpname);
	av[0] = "/lib/cparse";
	av[1] = "-f";
	av[2] = src;
	av[3] = "-E";
	av[4] = tmpname;
	av[5] = "-F";
	av[6] = t1 = tmpadd(tmpl, &thead, &ttail, 0);
	av[7] = NULL;
	tmpadd(ifile, &thead, &ttail, 1);
	if (run(av, 3, ifile, "/dev/null") == -1)
		fatal("C compiler pass 1 failure");
	tmprm(ifile, &thead, &ttail);
	free(ifile);
	strcat(tmpname, ".I");
	unlink(tmpname);
	n = strlen(tmpname) - 1;
	tmpname[n] = 'D';
	unlink(tmpname);
	tmpname[n] = 'S';
	unlink(tmpname);
	if ((in = fopen(t1, "r")) == NULL)
		fatal("Cannot open input file");
	t2 = tmpadd(tmpl, &thead, &ttail, 0);
	if ((o1 = fopen(t2, "w")) == NULL)
		fatal("Cannot open temporary file");
	ifile = newname(src, 't');
	sprintf(cmd, sortcmd, t2, ifile);
	if (!sflag)
		tmpadd(ifile, &thead, &ttail, 1);
	if ((o2 = fopen(ifile, "a")) == NULL)
		fatal("Cannot open temporary file");
	if (fgets(line, LSIZE, in) != NULL)
		fprintf(o2, "+%s\n", src);	/* cparse names its input, which is a temporary file */
	while (fgets(line, LSIZE, in)) {
		if (line[0] == '-') {
			if (!first) {
				fclose(o1);
				fclose(o2);
				if (system(cmd))
					fatal("Error while sorting for trace file");
				o1 = fopen(t2, "w");
				o2 = fopen(ifile, "a");
			} else
				first = 0;
			fputs(line, o2);
		} else
			fputs(line, o1);
	}
	fclose(in);
	fclose(o1);
	fclose(o2);
	tmprm(t1, &thead, &ttail);
	if (system(cmd))
		fatal("Error while sorting for trace file");
	tmprm(t2, &thead, &ttail);
}

char
suffix(name)
char *name;
{
	register int n;
	register char *s;
	register int c;

	s = name;
	n = 0;
	while (c = *s++)
		if (c == '/')
			n = 0;
		else
			n++;
	s -= 3;
	if (n <= 14 && n > 2 && *s++ == '.')
		return (*s);
	return (0);
}

char *
newname(s, c)
char *s;
char c;
{
	register char *p;
	register int n, last;

	p = s;
	n = last = 0;
	while (*p) {
		n++;
		if (*p++ == '/')
			last = n;
	}
	if ((p = calloc(n - last + 1, 1)) == NULL)
		fatal("Not enough space for strings");
	strcpy(p, s + last);
	p[n - last - 1] = c;
	return (p);
}

fatal(fmt, a, b, c, d)
char *fmt;
{
	fprintf(stderr, "flow: ");
	fprintf(stderr, fmt, a, b, c, d);
	fprintf(stderr, "\n");
	cleanup();
}

warning(fmt, a, b, c, d)
char *fmt;
{
	fprintf(stderr, "Warning: ");
	fprintf(stderr, fmt, a, b, c, d);
	fprintf(stderr, "\n");
}

run(av, mode, in, out)
char **av;
int mode;
char *in;
char *out;
{
	int pid;
	int status;

	fflush(stdout);

	if ((pid = fork()) == -1)
		fatal("Cannot fork, try a spoon");
	else if (pid) {
		while (wait(&status) != pid)
			;
		if (status)
			return (-1);
		return (1);
	}
	if (mode == 1 || mode == 3) {
		fclose(stdin);
		if (open(in, 0) == -1)
			lost("'%s':  Cannot open for input", in);
	}
	if (mode == 2 || mode == 3) {
		fclose(stdout);
		if (open(out, 1) == -1)
			lost("'%s': Cannot open for output", out);
	}
	execv(av[0], av);
	lost("'%s': Cannot find program", av[0]);
}

/* an error of the child: the temporary files are those of the parent */
lost(fmt, a)
char *fmt;
{
	fprintf(stderr, "flow: ");
	fprintf(stderr, fmt, a);
	fprintf(stderr, "\n");
	_exit(1);
}

char *
tmpadd(name, head, tail, flag)
char *name;
struct tlist **head;
struct tlist **tail;
int flag;
{
	char *s;
	struct tlist *p;

	if ((p = (struct tlist *)calloc(4, 1)) == NULL)
		fatal("Cannot allocate space for temporary file name");
	if (*head == NULL)
		*head = *tail = p;
	if ((s = calloc(strlen(name) + 1, 1)) == NULL)
		fatal("Cannot allocate space for temporary file name");
	strcpy(s, name);
	if (!flag)
		mktemp(s);
	p->name = s;
	(*tail)->next = p;
	p->next = NULL;
	*tail = p;
	return (s);
}

tmprm(name, head, tail)
char *name;
struct tlist **head;
struct tlist **tail;
{
	register struct tlist *p, *q;
	register int all;
	struct tlist *next;

	all = strcmp("all", name) == 0;
	q = NULL;
	for (p = *head; p; p = next) {
		next = p->next;
		if (!all && strcmp(name, p->name)) {
			q = p;
			continue;
		}
		if (q)
			q->next = next;
		else
			*head = next;
		if (next == NULL)
			*tail = q;
		unlink(p->name);
		free(p->name);
		free(p);
		if (!all)
			break;
	}
}

lookup(name, list)
char *name;
struct tlist *list;
{
	register struct tlist *p;

	for (p = list; p; p = p->next)
		if (strcmp(name, p->name) == 0)
			return (1);
	return (0);
}

cleanup()
{
	signal(SIGHUP, SIG_IGN);
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	tmprm("all", &thead, &ttail);
	exit(1);
}

format(name, tmp, title, hdr, suf)
char *name;
char *tmp;
char *title;
char *hdr;
char *suf;
{
	char a[128];
	char b[128];
	char last[128];
	char line[LSIZE];
	FILE *in;
	FILE *out;
	int cnt = 0;

	if ((in = fopen(name, "r")) == NULL)
		fatal("Cannot open intermediate input file");
	if ((out = fopen(tmp, "w")) == NULL)
		fatal("Cannot open intermediate output file");
	last[0] = '\0';
	header(out, title, hdr);
	while (fgets(line, LSIZE, in)) {
		sscanf(line, "%s %s", a, b);
		if (strcmp(a, last)) {
			strcpy(last, a);
			cnt = 0;
			entry(out, a, &cnt);
		}
		entry(out, b, &cnt);
	}
	fprintf(out, "\n.sp\n.TE\n");
	fclose(in);
	fclose(out);
	tmprm(name, &thead, &ttail);
	sprintf(line, "tbl %s | nroff -ms | col > %5s.%s", tmp, prefix, suf);
	if (system(line))
		fatal("Error while formatting %s data", suf);
	tmprm(tmp, &thead, &ttail);
}
