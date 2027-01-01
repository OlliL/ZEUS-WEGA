#ifdef NF
static char sccsid[] = "@[$]backend.c\t2.8  07/23/84 14:11:14 - Zilog Inc";
#else
static char sccsid[] = "@[$]backend.c\t2.10  10/02/84 15:01:52 - Zilog Inc";
#endif
#include <stdio.h>
#include <ctype.h>
#include <spool.h>
#include <sys/stat.h>
#include <setret.h>

#ifdef ZEUS
#define	SPOOLER	"***** ZEUS PRINTER SPOOLER *****"
#define	LPS	"Zeus LPS"
#else
#define	SPOOLER	"***** wega PRINTER SPOOLER *****"
#define	LPS	"wega LPS"
#endif

static char	from[32] = "";
static char	file[32] = "";
static char	dest[32] = "";
static char	stime[32] = "";
static char	title[32] = "";
static int	copies = 1;
static int	bflag = 0;
static int	Bflag = 0;
static int	tabs = 8;
static int	changed = 0;
#ifdef TEXT
static char	sttyargs[64] = "";
#endif
static char	*progname;
static ret_buf	jb;
static long	pos;
static long	total = 0;
static int	line = 1;
static int	page = 0;
static int	savepage = 0;
static int	startpage = 0;
static long	chars = 1;
static long	savechars = 1;
static long	startchars = 1;
static FILE	*in;
static FILE	*out;

#ifndef TEXT
extern char	chrtab[][16];
#endif
char	*ctime();
long	ftell();
#ifdef TEXT
#define	SITE
#endif
#ifdef BANNER
#define	SITE
#endif

static	setopt(), dostty(), quit(), backsp(), restart();

main(argc, argv)
char **argv;
{
	int n;
	struct stat st;
	struct Dstat dummy;

	progname = *argv++;
	while (--argc) {
		if (n = setopt(*argv, argc == 1 ? 0 : argv[1])) {
			argv += n;
			argc -= n - 1;
		} else
			exit(-1);
	}
#ifdef TEXT
	if (sttyargs[0])
		dostty();
#endif
	signal(SIGHUP, SIG_IGN);
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	signal(SIGALRM, SIG_IGN);
	signal(SIGRES, SIG_IGN);
	signal(SIGBACK, SIG_IGN);
	signal(SIGTERM, quit);
	in = fdopen(RFFD, "r");
	out = fdopen(SFFD, "w");
	if (bflag)
		banner();
	if (Bflag) {
		fflush(out);
		fclose(in);
		exit(0);
	}
	dummy.Dpercentd = 0;
	dummy.Dpgsdone = 0;
	lseek(STATUSFD, OFFSET(dummy, Dpgsdone), 0);
	if (write(STATUSFD, &dummy.Dpgsdone, sizeof(int)) != sizeof(int))
		;
	fstat(RFFD, &st);
	total = copies * st.st_size;
	if (total == 0)
		total = -1L;
	while (copies--)
		bsopt();
	fflush(out);
	fclose(in);
	exit(0);
}

static
setopt(arg, next)
char *arg, *next;
{
	int n;
	char *p;
#ifdef TEXT
	char *q;
#endif

	p = arg;
	while (*arg == ' ' || *arg == '\t' || *arg == '\n' || *arg == '\r')
		arg++;
	if (*arg == '-') {
		arg++;
		if (arg[1] != 0)	/* not if (arg[1] == 0) { ... }: the value of the switch then takes r2 as in the original */
			return(0);
		if (next == 0 && *arg != 'b' && *arg != 'B')
			return(0);	/* a value is missing */
		{
			n = 1;
			switch (*arg) {
			case 'b':
				bflag = 1;
				break;
			case 'B':
				Bflag = 1;
				break;
			case 'c':
				n = 2;
				if (sscanf(next, "%d", &copies) != 1)
					return(0);
				break;
			case 'd':
				n = 2;
				strncpy(dest, next, 31);
				dest[31] = 0;
				break;
			case 'f':
				n = 2;
				strncpy(file, next, 31);
				file[31] = 0;
				break;
			case 'F':
				n = 2;
				strncpy(from, next, 31);
				from[31] = 0;
				break;
			case 's':
				n = 2;
				strncpy(stime, next, 31);
				stime[31] = 0;
				break;
			case 't':
				n = 2;
#ifdef TEXT
				strncpy(title, next, 31);
				title[30] = 0;
				for (q = title; *q; q++)
					;
				*q++ = ' ';
				*q = 0;
#endif
#ifdef BANNER
				strncpy(title, next, 32);
				title[31] = 0;
#endif
				break;
#ifdef TEXT
			case 'T':
				n = 2;
				strncpy(sttyargs, next, 63);
				sttyargs[63] = 0;
				break;
#endif
			default:
				return(0);
			}
			while (*p)
				*p++ = ' ';
			if (n == 2)
				for (p = next; *p; p++)
					*p = ' ';
			return(n);
		}
	}
	return(0);
}

static char	ff = '\f';
static int	first = 1;

#ifndef NF
#define BSIZE 256

char b1[BSIZE], b2[BSIZE];
int size1, size2;
#endif

bsopt()
{
#ifndef NF
	int cp;
#endif
	int c;
	struct Dstat dummy;

	if (first)
		first = 0;
	else {
		putc(ff, out);
		page++;
		line = 1;
	}
	fseek(in, 0L, 0);
	pos = 0L;
	startpage = savepage = page;
	startchars = savechars = chars;
	setret(jb);
	signal(SIGRES, restart);
	signal(SIGBACK, backsp);
#ifdef NF
	while ((c = getc(in)) != EOF)
		putc(c, out);
#else
	size1 = size2 = cp = 0;
	while ((c = getc(in)) != EOF) {
		chars++;
		if (isprint (c)) {
			if (cp < BSIZE) {
				if (cp >= size1 || b1[cp] == ' ') {
					while (cp >= size1)
						b1[size1++] = ' ';
				} else {
					if (cp < size2 && b2[cp] != ' ')
						pr2();
					while (cp >= size2)
						b2[size2++] = ' ';
					b2[cp] = b1[cp];
				}
				b1[cp++] = c;
			}
		} else {
			switch (c) {

			case ' ':
				cp++;
				break;
			
			case '\b':
				if (cp)
					cp--;
				break;

			case '\t':
				cp = (cp + tabs) & -tabs;
				break;

			case '\r':
				cp = 0;
				break;

			case '\n':
			case '\f':
				pr2();
				pr1();
				putc(c, out);
				size1 = cp = 0;
				if (c == '\n') {
					if (++line > 66) {
						pos = ftell(in);
						page++;
						savepage = page;
						savechars = chars;
						line = 1;
						changed++;
					}
				} else {
					pos = ftell(in);
					page++;
					savepage = page;
					savechars = chars;
					changed++;
					line = 1;
				}
				if (changed) {
					if (total == -1L)
						dummy.Dpercentd = -1;
					else
						dummy.Dpercentd = (chars * 100) / total;
					dummy.Dpgsdone = page;
					lseek(STATUSFD, OFFSET(dummy, Dpercentd), 0);
					if (write(STATUSFD, &dummy.Dpercentd, sizeof(int)) != sizeof(int))
						;
					lseek(STATUSFD, OFFSET(dummy, Dpgsdone), 0);
					if (write(STATUSFD, &dummy.Dpgsdone, sizeof(int)) != sizeof(int))
						;
					changed = 0;
				}
				break;
			}
		}
	}
	pr2();
	pr1();
#endif
}

#ifndef NF
pr1()
{
	char *p, *lim;

	p = b1;
	lim = p + size1;
	while (p < lim)
		putc(*p++, out);
	size1 = 0;
}

pr2()
{
	char *p, *lim;

	p = b2;
	lim = p + size2;
	if (p < lim) {
		do
			putc(*p++, out);
		while (p < lim);
		putc('\r', out);
	}
	size2 = 0;
}
#endif

#ifdef TEXT
banner()
{
	long timeb;
	char *p;
	int i;
	char line[59], tmpl[59];

	putc(ff, out);
	sitefile(0, 4);
	i = 0;
	while (i++ < 3)
		putc('\n', out);
	p = Bflag ? "NO FILE " : title;
	if (*p)
		sitefile(p, 10);
	else {
		i = 0;
		while (i++ < 10)
			putc('\n', out);
	}
	fprintf(out, "\n\n\n\n\n\n\nOUTPUT FOR %s\n\n\n\n", *dest ? dest : from);
	tmpl[0] = '*';
	for (i = 1; i <= 56; i++)
		tmpl[i] = ' ';
	tmpl[57] = '*';
	tmpl[58] = 0;
	i = 0;
	while (i++ <= 57)
		putc('*', out);
	putc('\n', out);
	strcpy(line, tmpl);
	fputs(line, out);
	putc('\n', out);
	sprintf(&line[2], SPOOLER);
	for (p = &line[2]; *p++; )
		;
	*--p = ' ';
	fputs(line, out);
	putc('\n', out);
	strcpy(line, tmpl);
	fputs(line, out);
	putc('\n', out);
	sprintf(&line[2], "      FROM: %s", *from ? from : LPS);
	for (p = &line[2]; *p++; )
		;
	*--p = ' ';
	fputs(line, out);
	putc('\n', out);
	strcpy(line, tmpl);
	sprintf(&line[2], "      TO:   %s", *dest ? dest : from);
	for (p = &line[2]; *p++; )
		;
	*--p = ' ';
	fputs(line, out);
	putc('\n', out);
	strcpy(line, tmpl);
	sprintf(&line[2], Bflag ? "      FILE: %.25s (file not found)" : "      FILE: %s ", file);
	for (p = &line[2]; *p++; )
		;
	*--p = ' ';
	fputs(line, out);
	putc('\n', out);
	strcpy(line, tmpl);
	sprintf(&line[2], "      TIME SPOOLED: %s", *stime ? stime : "unknown");
	for (p = &line[2]; *p++; )
		;
	*--p = ' ';
	fputs(line, out);
	putc('\n', out);
	strcpy(line, tmpl);
	time(&timeb);
	sprintf(&line[2], "      TIME PRINTED: %s", ctime(&timeb));
	for (p = &line[2]; *p++; )
		;
	*--p = ' ';
	*--p = ' ';
	fputs(line, out);
	putc('\n', out);
	strcpy(line, tmpl);
	fputs(line, out);
	putc('\n', out);
	i = 0;
	while (i++ <= 57)
		putc('*', out);
	i = 0;
	while (i++ < 7)
		putc('\n', out);
	if (*title)
		sitefile(title, 10);
	else {
		i = 0;
		while (i++ < 10)
			putc('\n', out);
	}
	i = 55;
	while (i++ < 62)
		putc('\n', out);
	sitefile(0, 4);
}

static
dostty()
{
	char *args[50];
	char *p;
	int i;
	int status;
	int pid;

	dup2(SFFD, 0);
	args[0] = "stty";
	i = 0;
	for (p = sttyargs; *p == ' ' || *p == '\t' || *p == '\n' || *p == '\r'; p++)
		;
	while (i++ < 48) {
		if (*p == 0)
			break;
		args[i] = p;
		for (; *p; p++)
			if (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r')
				break;
		if (*p)
			*p++ = 0;
		while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r')
			p++;
	}
	args[i++] = 0;
	if ((pid = fork()) == 0) {
		freopen("/dev/null", "w", stderr);
		execv("/bin/stty", args);
		execv("/usr/bin/stty", args);
	} else {
		if (pid == -1)
			exit(-3);
		if (wait(&status) == -1)
			exit(-1);
		close(0);
		if (status)
			exit(-1);
	}
}

#else
#ifdef BANNER
banner()
{
	long timeb;
	char *s, *p, *sp;
	int i, j, t, lsw;
	char line[121], tmpl[121];

	putc(ff, out);
	sitefile(0, 4);
	s = *dest ? dest : from;
	for(lsw=0; s[lsw] && lsw<5; lsw++);
	fprintf(out, "\n\n\n\n\n");
	for (i=0; i<16; i++) {
		if(lsw < 5)
			fprintf(out, "                ");
		for (sp=s; *sp; sp++) {
			if (*sp<' '|| *sp >'}')
				continue;
			fprintf(out, "  ");
			t = chrtab[*sp - ' '][i];
			for (j=7; j>=0; j--)
				if ((t>>j) & 01)
					putc('X', out);
				else
					putc(' ', out);
		}
		putc('\n', out);
	}
	fprintf(out, "\n\n\n");
	tmpl[0] = '*';
	for (i = 1; i <= 118; i++)
		tmpl[i] = ' ';
	tmpl[119] = '*';
	tmpl[120] = 0;
	i = 0;
	while (i++ <= 119)
		putc('*', out);
	putc('\n', out);
	strcpy(line, tmpl);
	fputs(line, out);
	putc('\n', out);
	sprintf(&line[2], SPOOLER);
	for (p = &line[2]; *p++; )
		;
	*--p = ' ';
	fputs(line, out);
	putc('\n', out);
	strcpy(line, tmpl);
	fputs(line, out);
	putc('\n', out);
	sprintf(&line[2], "      FROM: %s", *from ? from : LPS);
	for (p = &line[2]; *p++; )
		;
	*--p = ' ';
	fputs(line, out);
	putc('\n', out);
	strcpy(line, tmpl);
	sprintf(&line[2], "      TO:   %s", *dest ? dest : from);
	for (p = &line[2]; *p++; )
		;
	*--p = ' ';
	fputs(line, out);
	putc('\n', out);
	strcpy(line, tmpl);
	sprintf(&line[2], Bflag ? "      FILE: %.25s (file not found)" : "      FILE: %s ", file);
	for (p = &line[2]; *p++; )
		;
	*--p = ' ';
	fputs(line, out);
	putc('\n', out);
	strcpy(line, tmpl);
	sprintf(&line[2], "      TIME SPOOLED: %s", *stime ? stime : "unknown");
	for (p = &line[2]; *p++; )
		;
	*--p = ' ';
	fputs(line, out);
	putc('\n', out);
	strcpy(line, tmpl);
	time(&timeb);
	sprintf(&line[2], "      TIME PRINTED: %s", ctime(&timeb));
	for (p = &line[2]; *p++; )
		;
	*--p = ' ';
	*--p = ' ';
	fputs(line, out);
	putc('\n', out);
	strcpy(line, tmpl);
	fputs(line, out);
	putc('\n', out);
	i = 0;
	while (i++ <= 119)
		putc('*', out);
	putc('\n', out);
	s = Bflag ? "NO FILE" : title;
	if (*s) {
		for(lsw=0; s[lsw] && lsw<5; lsw++);
		fprintf(out, "\n\n\n\n\n");
		for (i=0; i<16; i++) {
			if(lsw < 5)
				fprintf(out, "                ");
			for (sp=s; *sp; sp++) {
				if (sp - s >= 12)
					break;
				if (*sp<' '|| *sp >'}')
					continue;
				fprintf(out, "  ");
				t = chrtab[*sp - ' '][i];
				for (j=7; j>=0; j--)
					if ((t>>j) & 01)
						putc('X', out);
					else
						putc(' ', out);
			}
			putc('\n', out);
		}
		fprintf(out, "\n\n");
	} else {
		i = 39;
		while (i++ < 62)
			putc('\n', out);
	}
	sitefile(0, 4);
}

#else
banner()
{
	long timeb;
	register char *sp;
	int i, j, t, lsw;
	char *s;

	s = *dest ? dest : from;
	for(lsw=0; s[lsw] && lsw<5; lsw++);
	putc(ff, out);
	fprintf(out, "\n\n\n\n\n\n\n\n");
	for (i=0; i<16; i++) {
		if(lsw < 5)
			fprintf(out, "                ");
		for (sp=s; *sp; sp++) {
			if (*sp<=' '|| *sp >'}')
				continue;
			fprintf(out, "  ");
			t = chrtab[*sp - ' '][i];
			for (j=7; j>=0; j--)
				if ((t>>j) & 01)
					putc('X', out);
				else
					putc(' ', out);
		}
		putc('\n', out);
	}
	fprintf(out, "\n\n\n\n\n\n\n\n");
	time(&timeb);
	fprintf(out, "                ");
	fprintf(out, ctime(&timeb));
	putc(ff, out);
}

#endif

#endif
#ifdef SITE
static
sitefile(s, n)
char *s;
{
	char *str, *p;
	int i, j, len, cnt;
	FILE *fp;
	static char buf[256] = "";

	if (s)
		str = s;
	else {
		if (buf[0] == 0) {
			if ((fp = fopen("/etc/sitefile", "r")) == NULL)
				strcpy(buf, "");
			else if (fgets(buf, 256, fp) == NULL)
				strcpy(buf, "");
			else {
				for (p = buf; *p; p++)
					if (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r')
						break;
				*p++ = ' ';
				*p = 0;
			}
		}
		str = buf;
	}
	len = strlen(str);
	if (len == 0) {			/* no /etc/sitefile: empty lines */
		while (n-- > 0)
			putc('\n', out);
		return;
	}
#ifdef TEXT
	cnt = 58 / len - 1;
#else
	cnt = 120 / len - 1;
#endif
	for (i = 0; i <= n - 1; i++) {
		fputs(str + i % len, out);
		for (j = 1; j <= cnt; j++)
			fputs(str, out);
		for (j = 0; j < i % len; j++)
			putc(str[j], out);
		putc('\n', out);
	}
}

#endif

static
quit()
{
	fprintf(out, "\n********************************************\n");
	fprintf(out, "**        ABORTED                         **\n");
	fprintf(out, "********************************************\n");
	fflush(out);
	exit(0);
}

static
backsp()
{
	signal(SIGBACK, backsp);
	fseek(in, pos, 0);
	page = savepage;
	chars = savechars;
	line = 1;
	changed++;
	fprintf(out, "\n********************************************\n");
	fprintf(out, "**        BACKSPACE                       **\n");
	fprintf(out, "********************************************\n");
	putc(ff, out);
	longret(jb, 1);
}

static
restart()
{
	signal(SIGRES, restart);
	fseek(in, 0L, 0);
	chars = startchars;
	page = startpage;
	line = 1;
	changed++;
	fprintf(out, "\n********************************************\n");
	fprintf(out, "**        RESTART                         **\n");
	fprintf(out, "********************************************\n");
	putc(ff, out);
	longret(jb, 1);
}
