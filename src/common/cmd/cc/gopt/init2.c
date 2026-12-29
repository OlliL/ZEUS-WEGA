/*
 * init2.c - gopt: the options and the files of the optimizer pass. Written from /lib/gopt (no source known); names guessed.
 */
static char sccsid[] = "@[$]init2.c\t1.3  02/07/83 15:53:16 Copr. 1981 Zilog Inc.";
#include "mfile2.h"

char ftitle[100] = {0};
int zflag = 0, nlabrm = 0, njmprm = 0, ndeadrm = 0, hascall = 0, qflag = 0, aflag = 0, bdebug = 0, ddebug = 0, ldebug = 0, pdebug = 0, fdebug = 0;
int dflag = 0, tflag = 0, eflag = 0, rdebug = 0, sdebug = 0, maxtmp = 0;
long baseoff = 0;

extern long stpos;
extern char *strcpy(), *strcat();
extern void mkdope(), mkqnames();

/* the file base with the suffix; the pass cannot do without it */
static FILE *
openfile(base, suffix, mode)
	char *base, *suffix, *mode;
{
	char buf[50];
	FILE *f;

	if (strlen(base) > sizeof buf - 3) {
		fprintf(stderr, "gopt: file name too long: %s\n", base);
		exit(1);
	}
	strcat(strcpy(buf, base), suffix);
	f = fopen(buf, mode);
	if (f == 0) {
		fprintf(stderr, "gopt: cannot open %s\n", buf);
		exit(1);
	}
	return f;
}

/* the options of the pass: -1 .. -5 the level, -a -b -d -e -f -l -p -q -r -s -t -y -Z the debug flags, -E base the files base.S, base.I, base.D */
void
initopts(argc, argv)
	int argc;
	char **argv;
{
	register int i;
	register char *s;

	for (i = 1; i < argc; i++) {
		s = argv[i];
		if (*s == '-')
			while (*++s)
				switch (*s) {
				case 'y':
					dflag++;
					break;
				case 'q':
					qflag++;
					break;
				case 'd':
					ddebug++;
					break;
				case 'l':
					ldebug++;
					break;
				case 'p':
					pdebug++;
					break;
				case 'f':
					fdebug++;
					break;
				case 'e':
					eflag++;
					break;
				case 't':
					tflag++;
					break;
				case 'a':
					aflag++;
					break;
				case 'b':
					bdebug++;
					break;
				case 'r':
					rdebug++;
					break;
				case 's':
					sdebug++;
					break;
				case 'Z':
					zflag++;
					break;
				case 'E':
					i++;
					stfile = openfile(argv[i], ".S", "r");
					fread(&stg, 4, 1, stfile);
					stpos = ftell(stfile);
					infile = openfile(argv[i], ".I", "r");
					dfile = openfile(argv[i], ".D", "rw");
					break;
				case '1':
				case '2':
				case '3':
				case '4':
				case '5':
					olevel = *s - '0';
					break;
				default:
					uerror("bad option: %c", *s);
				}
	}
	mkdope();
	mkqnames();
}
