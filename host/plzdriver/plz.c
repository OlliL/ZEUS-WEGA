static char sccsid[] __attribute__((unused)) = "@[$]/z/joseph/u/nplz.c\t1.2 12/10/81 18:15:23 - 87wega3.2c.";

/*
 * plz: the driver of the PLZ/SYS compiler (/usr/bin/plz): cpp, plzsys, plzcg, uimage, as and ld.
 * Written from the binary /usr/bin/plz (no source known; the names are guesses), increment 170.
 *
 * Host version (increment 180): made from src/common/cmd/plz/nplz.c by the port rules in host/HANDOFF_wega_disasm.md.
 * Host only (the places marked "host"): the passes are the tools of host/ found next to the driver (host/plzdriver):
 * ../cc/cpp/cpp, ../PLZ/sys/plzsys, ../PLZ/z8000/plzasm/plzasmz8000, ../PLZ/z8000/plzcg/plzcgz8000, uimage, ../ld/ld;
 * /lib/crt0.o, /usr/lib/libp.a and /lib/libc.a stay as on WEGA: ld finds them below $WEGA_ROOT. The strings come from
 * malloc instead of sbrk; an fprintf of the original without its stream writes to stderr.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/wait.h>
#include "exedir.h"

char	sfxs[] = "pPsSzZtoa";	/* the suffixes of the files plz takes */
int	vflag = 0;
int	unused1 = 0;
int	lflag = 0;
int	unused2 = 0;
int	unused3 = 0;
int	unused4 = 0;
int	unused5 = 0;
int	Eflag = 0;
int	Pflag = 0;
int	intr = 0;
int	cpponly = 0;
int	zflag = 0;
int	tflag = 0;
int	cflag = 0;
int	unused6 = 0;
char	*nilstr = "nil";
char	*target = "u8000ns";
int	ndefs = 0;
int	np = 0;
int	ns = 0;
int	nz = 0;
int	nt = 0;
int	nobj = 0;
int	nfiles = 0;

char	*cppargs[10];
char	*ofile;
char	*ldargs[10];
char	*uiargs[10];
char	*sfiles[50];
char	*asargs[10];
char	*cgargs[10];
char	**vec[51];
char	*objs[50];
char	*tfiles[50];
char	*progname;
char	*unused7[50];
char	*sysargs[10];
char	*pfiles[50];
char	*zfiles[50];

char	**cppp = cppargs;
char	**sysp = sysargs;
char	**asp = asargs;
char	**cgp = cgargs;
char	**uip = uiargs;
char	**ldp = ldargs;
char	**unp = unused7;
char	**pp = pfiles;
char	**sp = sfiles;
char	**zp = zfiles;
char	**tp = tfiles;
char	**objp = objs;

void onintr(int sig);
void setsig(void);
void nothing(void);
void chkintr(void);
void initargs(void);
void error(char *s, ...);
void done(int n);
int suffix(char *name, int *upper);
int isup(char c);
void dopfiles(void);
void dosfiles(void);
void dozfiles(void);
void dotfiles(void);
void doload(void);
int cpp(char *in, char *out);
int plzsys(char *in, char *out);
int plzcg(char *in, char *out);
int uimage(char *in, char *out);
int as(char *in, char *out);
int addobj(char *name);
int run(char ***v);
char *libname(char *name);
char *newsuf(char *name, char c);
char *zname(char *name, char c);
void mv(char *from, char *to);
void rm(char *name);
char *addsuf(char *name, char c);
char *salloc(char *s);
void sfree(char *p);
void sreset(void);
void smark(void);
char	*hostpass(char *rel);
char	*argv0;		/* host: the driver, for hostpass */

int main(int argc, char **argv)
{
	register int i;
	char c;
	char k;
	char *lib;
	int fd;
	int flag;
	char *lname;

	i = 0;
	argv0 = *argv;
	if ((progname = strrchr(*argv, '/')) != 0)
		progname++;
	else
		progname = *argv;
	setsig();
	initargs();
	while (++i < argc) {
		if (*argv[i] == '-') {
			switch (argv[i][1]) {
			case 'L':
				if (lflag == 0) {
					lflag = 1;
					*cgp++ = "-l";
					*asp++ = "-l";
				}
				break;
			case 'V':
			case 'v':
				if (vflag == 0) {
					vflag = 1;
					*cgp++ = "-v";
					*sysp++ = "-v";
					*asp++ = "-v";
					*uip++ = "-v";
				}
				break;
			case 'o':
				if (++i < argc) {
					ofile = argv[i];
					*ldp++ = argv[i - 1];
					*ldp++ = argv[i];
					if ((fd = open(ofile, 1)) != -1) {
						close(fd);
						if ((c = suffix(ofile, &flag)) == 'p' || c == 'P' || c == 's' || c == 'o' ||
						    c == 'S' || c == 'Z' || c == 't' || c == 'z')
							error("-o option: would overwrite %s", ofile);
					}
				} else
					error("-o option: no output file specified");
				break;
			case 'C':
			case 'D':
			case 'I':
			case 'U':
				*cppp++ = argv[i];
				if (++ndefs >= 100)
					error("too many DIUC options");
				break;
			case 'E':
				Eflag = 1;
				ndefs++;
				cpponly = 1;
				break;
			case 'P':
				Pflag = 1;
				*cppp++ = "-P";
				ndefs++;
				cpponly = 1;
				break;
			case 'z':
				zflag = 1;
				break;
			case 'c':
				cflag = 1;
				break;
			case 't':
				tflag = 1;
				break;
			case 'e':
				if (++i < argc) {
					*ldp++ = argv[i - 1];
					*ldp++ = argv[i];
				}
				break;
			case 'l':
				lib = argv[i] + 2;
				lname = libname(lib);
				addobj(lname);
				break;
			default:
				*ldp++ = argv[i];
				break;
			}
		} else {
			switch (k = suffix(argv[i], &flag) & 0377) {
			case 'p':
			case 'P':
				np++;
				*pp = argv[i];
				addobj(*pp);
				pp++;
				break;
			case 's':
			case 'S':
				ns++;
				*sp = argv[i];
				addobj(*sp);
				sp++;
				break;
			case 'z':
			case 'Z':
				*zp = argv[i];
				addobj(*zp);
				zp++;
				break;
			case 't':
				*tp = argv[i];
				addobj(*tp);
				tp++;
				break;
			case 'a':
			case 'o':
				addobj(argv[i]);
				break;
			case 'x':
				error("plz/sys filename length not <= 12 chars: %s", argv[i]);
				break;
			default:
				error("illegal or missing suffix: %s", argv[i]);
				break;
			}
		}
	}
	chkintr();
	smark();
	nfiles = np + ns + nz + nt;
	dopfiles();
	dosfiles();
	dozfiles();
	dotfiles();
	doload();
	if (vflag)
		fprintf(stdout, "%s: done\n", progname);
	exit(0);
}

void onintr(int sig)
{
	(void)sig;
	intr = 1;
	signal(SIGINT, SIG_IGN);
	signal(SIGTERM, SIG_IGN);
}

void setsig(void)
{
	if (signal(SIGINT, SIG_IGN) != SIG_IGN)
		signal(SIGINT, onintr);
	if (signal(SIGTERM, SIG_IGN) != SIG_IGN)
		signal(SIGTERM, onintr);
}

void nothing(void)
{
}

void chkintr(void)
{
	if (intr == 1)
		done(1);
}

void initargs(void)
{
	*cppp++ = hostpass("../cc/cpp/cpp");	/* host: the passes of host/ (/lib/cpp, /usr/bin/plzsys, ... on WEGA) */
	if (ndefs == 0)
		*cppp++ = "-P";
	*sysp++ = hostpass("../PLZ/sys/plzsys");
	*asp++ = hostpass("../PLZ/z8000/plzasm/plzasmz8000");
	*cgp++ = hostpass("../PLZ/z8000/plzcg/plzcgz8000");
	*uip++ = hostpass("uimage");
	*ldp++ = hostpass("../ld/ld");
	*ldp++ = "-e";
	*ldp++ = "start";
	*ldp++ = "/lib/crt0.o";
	*ldp++ = "-x";
}

void error(char *s, ...)
{
	va_list ap;

	fprintf(stderr, "%s: ", progname);
	va_start(ap, s);
	vfprintf(stderr, s, ap);
	va_end(ap);
	putc('\n', stderr);
	intr = 1;
}

void done(int n)
{
	fprintf(stderr, "%s abort\n", progname);
	exit(n);
}

int suffix(char *name, int *upper)
{
	register int n;
	register char *p, *q;
	char c;
	int up;

	*upper = 0;
	n = 0;
	p = name;
	q = sfxs;
	while ((c = *p++))
		if (c == '/')
			n = 0;
		else
			n++;
	if (n > 14)
		return(0);
	while (*--p != '.' && p > name)
		;
	if (*p != '.') {
		*upper = 1;
		up = isup(*p);
		return(up ? 'P' : 'p');
	}
	p++;
	while (*q) {
		if (*q++ == *p) {
			if ((*p == 'p' || *p == 'P') && n > 12)
				return('x');
			return(*p & 0377);
		}
	}
	return(0);
}

int isup(char c)
{
	return(c >= 'A' && c <= 'Z' ? 1 : 0);
}

void dopfiles(void)
{
	register char *f, *i, *c, *z, *t, *o;
	int n;
	int err;
	char k;
	int upper;

	for (n = 0; pfiles[n] != 0; n++) {
		chkintr();
		k = suffix(pfiles[n], &upper);
		if (nfiles > 1)
			printf("%s:\n", pfiles[n]);
		sreset();
		if (upper)
			f = addsuf(pfiles[n], k);
		else
			f = pfiles[n];
		i = newsuf(f, 'i');
		c = addsuf(i, k);
		err = cpp(f, c);
		if (err)
			done(err);
		if (cpponly)
			continue;
		chkintr();
		z = zname(c, k == 'p' ? 'z' : 'Z');
		err = plzsys(c, z);
		rm(c);
		if (err)
			done(err);
		chkintr();
		if (zflag)
			continue;
		t = newsuf(z, 't');
		err = plzcg(z, t);
		rm(z);
		if (err)
			done(err);
		chkintr();
		if (tflag)
			continue;
		o = newsuf(t, 'o');
		err = uimage(t, o);
		rm(t);
		if (err)
			done(err);
	}
}

void dosfiles(void)
{
	register char *s, *o;
	int n;

	for (n = 0; sfiles[n] != 0; n++) {
		if (nfiles > 1)
			printf("%s:\n", sfiles[n]);
		sreset();
		s = sfiles[n];
		o = newsuf(s, 'o');
		as(s, o);
		chkintr();
	}
}

void dozfiles(void)
{
	register char *z, *t, *o;
	int n;
	int err;

	if (zflag)
		return;
	for (n = 0; zfiles[n] != 0; n++) {
		if (nfiles > 1)
			printf("%s:\n", zfiles[n]);
		sreset();
		z = zfiles[n];
		t = newsuf(z, 't');
		err = plzcg(z, t);
		if (err)
			done(err);
		chkintr();
		if (tflag)
			continue;
		o = newsuf(t, 'o');
		err = uimage(t, o);
		rm(t);
		if (err)
			done(err);
		chkintr();
	}
}

void dotfiles(void)
{
	register char *t, *o;
	int n;

	if (zflag || tflag)
		return;
	for (n = 0; tfiles[n] != 0; n++) {
		if (nfiles > 1)
			printf("%s:\n", tfiles[n]);
		sreset();
		t = tfiles[n];
		o = newsuf(t, 'o');
		uimage(t, o);
		chkintr();
	}
}

void doload(void)
{
	int n;
	int err;
	char ***v;

	if (zflag || tflag || cflag || cpponly || unused6)
		return;
	nothing();
	addobj("/usr/lib/libp.a");
	addobj("/lib/libc.a");
	if (vflag) {
		for (n = 0; ldargs[n] != 0; n++)
			fprintf(stdout, "%s ", ldargs[n]);
		for (n = 0; objs[n] != 0; n++)
			fprintf(stdout, "%s ", objs[n]);
		putc('\n', stdout);
	}
	v = vec;
	*v = ldargs;
	for (n = 0; objs[n] != 0 && n < 50; n++)
		*(v + n + 1) = (char **)objs[n];
	if (n >= 50) {
		fprintf(stderr, "%s: too many object files\n", progname);	/* host: the original has no stream */
		done(1);
	}
	*(v + n + 1) = 0;
	err = run(v);
	if (err)
		done(err);
	if (nobj == 1)
		rm(objs[0]);
}

int cpp(char *in, char *out)
{
	int n;
	char ***v;

	if (vflag) {
		for (n = 0; cppargs[n] != 0; n++)
			fprintf(stdout, "%s ", cppargs[n]);
		fprintf(stdout, "%s ", in);
		fprintf(stdout, "%s\n", out);
	}
	v = vec;
	*v = cppargs;
	v[1] = (char **)in;
	v[2] = (char **)out;
	v[3] = 0;
	return(run(v));
}

int plzsys(char *in, char *out)
{
	int n;
	char ***v;

	if (vflag) {
		for (n = 0; sysargs[n] != 0; n++)
			fprintf(stdout, "%s ", sysargs[n]);
		fprintf(stdout, "%s ", in);
		fprintf(stdout, "-o %s\n", out);
	}
	v = vec;
	*v = sysargs;
	v[1] = (char **)in;
	v[2] = (char **)"-o";
	v[3] = (char **)out;
	v[4] = 0;
	return(run(v));
}

int plzcg(char *in, char *out)
{
	int n;
	char ***v;

	if (vflag) {
		for (n = 0; cgargs[n] != 0; n++)
			fprintf(stdout, "%s ", cgargs[n]);
		fprintf(stdout, "%s ", in);
		fprintf(stdout, "-o %s\n", out);
	}
	v = vec;
	*v = cgargs;
	v[1] = (char **)in;
	v[2] = (char **)"-o";
	v[3] = (char **)out;
	v[4] = 0;
	return(run(v));
}

int uimage(char *in, char *out)
{
	int n;
	char ***v;

	if (vflag) {
		for (n = 0; uiargs[n] != 0; n++)
			fprintf(stdout, "%s ", uiargs[n]);
		fprintf(stdout, "%s ", in);
		fprintf(stdout, "-o %s\n", out);
	}
	v = vec;
	*v = uiargs;
	v[1] = (char **)in;
	v[2] = (char **)"-o";
	v[3] = (char **)out;
	v[4] = 0;
	return(run(v));
}

int as(char *in, char *out)
{
	int n;
	char ***v;

	if (vflag) {
		for (n = 0; asargs[n] != 0; n++)
			fprintf(stdout, "%s ", asargs[n]);
		fprintf(stdout, "%s ", in);
		fprintf(stdout, "-o %s\n", out);
	}
	v = vec;
	*v = asargs;
	v[1] = (char **)in;
	v[2] = (char **)"-o";
	v[3] = (char **)out;
	v[4] = 0;
	return(run(v));
}

int addobj(char *name)
{
	register int i;
	register char *o;
	char k;
	int upper;
	char *f;

	k = suffix(name, &upper);
	if (upper)
		f = addsuf(name, k);
	else
		f = name;
	if (k != 'a' && k != 'o')
		o = newsuf(f, 'o');
	else
		o = salloc(f);
	for (i = 0; objs[i] != 0; i++)
		if (strcmp(o, objs[i]) == 0) {
			sfree(o);
			return(0);
		}
	*objp++ = o;
	nobj++;
	return(1);
}

int run(char ***v)
{
	register int i;
	register char **p;
	int pid;
	int status;
	char *argv[50];
	char *path;

	p = (char **)&v[1];
	path = **v;
	argv[0] = strrchr(**v, '/') + 1;
	for (i = 1; (*v)[i] != 0; i++)
		argv[i] = (*v)[i];
	while (*p != 0)
		argv[i++] = *p++;
	argv[i] = 0;
	if ((pid = fork()) == 0) {
		execv(path, argv);
		fprintf(stderr, "%s: can't find %s\n", progname, argv[0]);
		done(1);
	} else if (pid == -1) {
		perror(progname);
		done(1);
	}
	while (wait(&status) != pid)
		;
	if ((pid = status & 0377) != 0 && pid != 2) {
		fprintf(stderr, "%s: fatal error in %s\n", progname, argv[0]);
		done(1);
	}
	return((status >> 8) & 0377);
}

char *libname(char *name)
{
	static char libbuf[128];
	static char *libp = libbuf;
	register char *q, *r;

	r = libp;
	q = "/lib/lib";
	while (*q)
		*libp++ = *q++;
	q = name;
	while (*q)
		*libp++ = *q++;
	*libp++ = '.';
	*libp++ = 'a';
	if (libp >= &libbuf[128])
		error("too many libraries\n");
	*libp++ = 0;
	return(r);
}

char	*hcur = 0;
char	*hend = 0;
char	*hmark = 0;
int	hfirst = 1;

char *newsuf(char *name, char c)
{
	register char *p, *r;

	r = p = salloc(name);
	while (*p++)
		;
	p--;
	p--;
	*p = c;
	return(r);
}

char *zname(char *name, char c)
{
	register char *p, *r;

	r = p = salloc(name);
	while (*p++)
		;
	while (*--p != '.')
		;
	while (*--p != '.')
		;
	p++;
	*p = c;
	*++p = 0;
	*++p = 0;
	return(r);
}

void mv(char *from, char *to)
{
	if (vflag)
		printf("mv %s %s\n", from, to);
	if (link(from, to) == -1)
		fprintf(stderr, "%s: can't link %s to %s\n", progname, to, from);	/* host: the original has no stream */
	if (unlink(from) == -1)
		fprintf(stderr, "%s: can't unlink %s\n", progname, from);	/* host: the original has no stream */
}

void rm(char *name)
{
	if (vflag)
		printf("rm %s\n", name);
	if (unlink(name) == -1)
		fprintf(stderr, "%s: can't unlink %s\n", progname, name);	/* host: the original has no stream */
}

char *addsuf(char *name, char c)
{
	register char *p, *r;

	r = p = salloc(name);
	while (*p++)
		;
	p--;
	*p = '.';
	*++p = c;
	*++p = 0;
	return(r);
}

char *salloc(char *s)
{
	char *r;	/* host: malloc (the original takes 256 bytes at a time by sbrk); two zero bytes behind the string, as there */

	r = malloc(strlen(s) + 3);
	if (r == 0) {
		perror(progname);
		done(1);
	}
	strcpy(r, s);
	r[strlen(s) + 1] = r[strlen(s) + 2] = 0;
	return(r);
}

void sfree(char *p)
{
	if (hmark == (char *)-1)
		return;
	if (p >= hmark && p < hend)
		hcur = p;
}

void sreset(void)
{
	if (hmark == (char *)-1)
		return;
	hcur = hmark;
}

void smark(void)
{
	hmark = hcur;
}

/* host: a pass of host/, relative to the driver */
char *hostpass(char *rel)
{
	char *p = exe_sibling(argv0, rel);

	if (p == 0) {
		fprintf(stderr, "%s: cannot find %s\n", progname, rel);
		exit(1);
	}
	return(p);
}
