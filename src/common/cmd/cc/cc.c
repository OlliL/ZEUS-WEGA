/*
 * cc, scc - the C compiler drivers (Zilog's driver.c 1.5)
 *
 * Reconstructed from /bin/cc of ZEUS 3.21; /bin/scc is the same file. Called by a name that ends in scc,
 * or with -Z, it runs the segmented passes (seg(): scparse, scodgen, spopt, sld, slibc.a, scrt0.o, ...).
 *
 * Passes: cpp > cparse > [gopt] > codgen > [fas] > [popt] > cas > ld, with temporary files /tmp/cc.<pid>.<x>.
 * Options: -c -S -Sl -E -P -O[0-5lr] -p -g -F -Z -o file -D -I -U -C -N{s,l} -a<ids> -B<dir> -T<x><path> -:<x><flags>
 * (-:v -:d -:z -:n -:r) -W<x>,<flags>, all others go to ld.
 */
static char sccsid[] = "@(#)driver.c\t1.5  10/19/84 - Zilog Inc";

#include <stdio.h>
#include <ctype.h>
#include <errno.h>
#include <sys/types.h>

/* signal.h declares signal() with a pointer type; the original compares the plain int */
#define SIGHUP	1
#define SIGINT	2
#define SIGQUIT	3
#define SIGTERM	15
#define SIG_IGN	1

extern int errno;
char *strcpy(), *strcat(), *calloc();
int strlen();
char *strrchr();

char	*libs[4] = { "/lib/libc.a" };
FILE	*diag = stderr;
static int	intign, quitign, hupign, termign;
static int	nfiles;
char	*cpp		= "/lib/cpp";
char	*cparse		= "/lib/cparse";
char	*codgen		= "/lib/codgen";
char	*popt		= "/lib/popt";
char	*cas		= "/bin/cas";
char	*ld		= "/bin/ld";
char	*crt0		= "/lib/crt0.o";
char	*mcrt0		= "/lib/mcrt0.o";
char	*nulldef	= " ";
char	*gopt		= "/lib/gopt";
char	*f77		= "/z/bin/f77";
char	*basicc		= "/z/bin/basic";
#ifndef WEGA				/* no floating point processor on the P8000: no -F */
char	*fas		= "/z/bin/lib/fas";
char	*libfpc		= "/z/bin/lib/libfpc.a";
char	*libfp		= "/z/bin/lib/libfp.a";
#endif
char	*clist		= "/lib/clist";
char	*shell		= "/bin/sh";
char	*outfile	= "a.out";
char	*cfile		= "<command line>";

char	*cppflags	= " ";
char	*cparseflags	= " ";
char	*goptflags	= " ";
char	*codgenflags	= " ";
char	*poptflags	= " ";
char	*asflags	= " ";
char	*f77flags	= " ";
char	*basicflags	= " ";
char	optlev		= '0';

static char	cparsebuf[50];
static char	f77buf[20] = "-";
static char	xopt[50] = "-x";
static char	*gbuf = "";
static char	Bbuf[50];
static char	abuf[10] = "p012";
char	cppbuf[2048];
char	*cppp		= cppbuf;
char	*cparsep	= cparsebuf;
char	*f77p		= f77buf + 1;
char	*Bdir		= Bbuf;
char	*apass		= abuf;

static int	errflag;
static int	lflag;
static int	loadflag = 1;
static int	Sflag;
static int	cflag;
static int	pflag;
static int	gflag;
static int	oflag;
static int	dflag;
static int	zflag;
static int	nflag;
static int	rflag;
static int	Pflag;
static int	Eflag;
static int	vflag;
static int	nsflag;
#ifndef WEGA
static int	Fflag;
#endif

int	pid;
char	cmd[8000];		/* the arguments of a program are 5120 bytes at most */
char	curpass[200];
char	t_I[26], t_D[26], t_s[26], t_p[256], t_o[256], t_z[26], t_S[26];
char	*obj1;
char	**av;
char	**clp;

int	idexit();
char	*alloc(), *savestr(), *cat(), *basename(), *lastchar(), *setsuf(), *cutsuf();

main(argc, argv)
int	argc;
char	**argv;
{
	register int i;
	register int c;
	register char *t;
	register char *s;

	intign = signal(SIGINT, SIG_IGN) & 01;
	quitign = signal(SIGQUIT, SIG_IGN) & 01;
	hupign = signal(SIGHUP, SIG_IGN) & 01;
	termign = signal(SIGTERM, SIG_IGN) & 01;
	setsigs(idexit);
	c = argc + 20;			/* an option gives at most an argument for each of its letters */
	for (i = 1; i < argc; i++)
		if (argv[i][0] == '-')
			c += strlen(argv[i]);
	av = (char **)alloc(c * sizeof(char *));
	clp = av + 1;
	*clp++ = "-X";
	*clp++ = "-e";
	*clp++ = "start";
	t = strrchr(argv[0], 's');
	if (t && *t == 's' && *++t == 'c' && *++t == 'c' && strrchr(t, '/') == 0)
		seg();
	while (argc--, argv++, argc > 0 && argv[0][0] == '-' && argv[0][1]) {
		for (t = argv[0] + 1; *t; t++)
			switch (*t) {
			case 'Z':
				seg();
				goto next;
			case 'B':
				if (t[1])
					Bdir = t + 1;
				else
					Bdir = "/lib/n";
				goto next;
			case 'a':
				if (t[1])
					apass = t + 1;
				else
					apass = "p012";
				if (*Bdir == 0)
					Bdir = "/lib/n";
				goto next;
#ifndef WEGA
			case 'F':
				Fflag = 1;
				libs[0] = libfpc;
				libs[1] = libfp;
				break;
#endif
			case 'T':
				t++;
				switch (*t) {
				case 'p':
					cpp = t + 1;
					goto next;
				case '1':
					cparse = t + 1;
					goto next;
				case 'O':
					gopt = t + 1;
					goto next;
				case '2':
					codgen = t + 1;
					goto next;
				case 'o':
					popt = t + 1;
					goto next;
				case 'a':
					cas = t + 1;
					goto next;
				case 'l':
					ld = t + 1;
					goto next;
				case 'b':
					basicc = t + 1;
					goto next;
				case 'f':
					f77 = t + 1;
					goto next;
				case 'F':
					crt0 = t + 1;
					goto next;
#ifndef WEGA
				case 'P':
					fas = t + 1;
					goto next;
#endif
				case 'v':
					libs[0] = t + 1;
					goto next;
				default:
					error1("Bad option '-T%s'.", *t);
				}
				break;
			case ':':
				t++;
				switch (*t) {
				case 'p':
					cppflags = t + 1;
					goto next;
				case '1':
					cparseflags = t + 1;
					goto next;
				case 'O':
					goptflags = t + 1;
					goto next;
				case '2':
					codgenflags = t + 1;
					goto next;
				case 'o':
					poptflags = t + 1;
					goto next;
				case 'a':
					asflags = t + 1;
					goto next;
				case 'l':
					ldargs(t + 1, ' ');
					goto next;
				case 'f':
					f77flags = t + 1;
					goto next;
				case 'b':
					basicflags = t + 1;
					goto next;
				case 'v':
					vflag = 1;
					goto next;
				case 'd':
					dflag = 1;
				case 'z':
					zflag = 1;
					goto next;
				case 'r':
					rflag = 1;
					goto next;
				case 'n':
					nflag = 1;
					goto next;
				default:
					error1("Bad option '-:%s'.", *t);
				}
				goto next;
			case 'N':
				if (t[1] == 's') {
					if (!nsflag) {
						*clp++ = "-Ns";
						*cparsep++ = '-';
						*cparsep++ = 'L';
						*cparsep++ = ' ';
					}
					nsflag = 1;
					goto next;
				}
				if (t[1] == 'l')
					goto next;
				error1("Bad option '-N%s'.", t[1]);
				goto next;
			case 'O':
				if (t[1] == 0) {
					oflag = 1;
					goto next;
				}
				if (isdigit(t[1]) || t[1] == 'l' || t[1] == 'r') {
					oflag = 1;
					t++;
					if (isdigit(*t))
						optlev = *t;
					else if (*t == 'l')
						optlev = '4';
					else if (*t == 'r')
						optlev = '5';
				}
				if (t[1] == 'p')
					oflag = 1;
				goto next;
			case 'S':
				Sflag = 1;
				if (t[1] == 'l') {
					lflag = 1;
					t++;
				}
				break;
			case 'P':
				Pflag = 1;
				loadflag = 0;
				addcpp("-P ");
				break;
			case 'E':
				Pflag = 1;
				loadflag = 0;
				Eflag = 1;
				addcpp("-E ");
				break;
			case 'C':
				addcpp("-C ");
				break;
			case 'D':
			case 'I':
			case 'U':
				addcpp("-");
				addcpp(t);
				addcpp(" ");
				goto next;
			case 'c':
				loadflag = 0;
				cflag = 1;
				break;
			case 'p':
				if (!pflag) {
					*cparsep++ = '-';
					*cparsep++ = 'p';
					*cparsep++ = ' ';
					*f77p++ = 'p';
				}
				pflag = 1;
				break;
			case 'g':
				if (!gflag) {
					*cparsep++ = '-';
					*cparsep++ = 'g';
					*cparsep++ = ' ';
				}
				gflag = 1;
				libs[1] = "-lg";
				break;
			case 'W':
				t++;
				if (*t == 0 || t[1] == 0)
					goto next;
				switch (*t) {
				case 'p':
					cppflags = t + 2;
					break;
				case '0':
					cparseflags = t + 2;
					break;
				case '1':
					codgenflags = t + 2;
					break;
				case '2':
					poptflags = t + 2;
					break;
				case 'a':
					asflags = t + 2;
					break;
				case 'l':
					ldargs(t + 2, ',');
					goto next;
				}
				for (t = t + 2; *t; t++)
					if (*t == ',')
						*t = ' ';
				goto next;
			case 'o':
				if (argc < 2)
					error("No name behind -o");
				if (getsuf(argv[1]) == 'c') {
					fprintf(diag, "would overwrite %s\n", argv[1]);
					exit(1);
				}
				argv++;
				outfile = argv[0];
				argc--;
				break;
			case 'l':
				t[-1] = '-';
				*clp++ = t - 1;
				goto next;
			default:
				xopt[1] = *t;
				*clp++ = savestr(xopt);
				break;
			}
	next:	;
	}
	pid = getpid();
	mktmps();
	*cppp = 0;
	*cparsep = 0;
	if (*Bdir)
		while (*apass)
			switch (*apass++) {
			case 'p':
				cpp = cat(Bdir, basename(cpp));
				break;
			case '0':
				cparse = cat(Bdir, basename(cparse));
				break;
			case '1':
				codgen = cat(Bdir, basename(codgen));
				break;
			case 'O':
				gopt = cat(Bdir, basename(gopt));
				break;
			case '2':
				popt = cat(Bdir, basename(popt));
				break;
			case 'a':
				cas = cat(Bdir, basename(cas));
				break;
			case 'l':
				ld = cat(Bdir, basename(ld));
				break;
			default:
				error1("Bad option '-a%s'.", apass[-1]);
			}
	av[0] = ld;
	*clp++ = pflag ? mcrt0 : crt0;
	for (i = 0; i < argc; i++) {
		switch (c = getsuf(cfile = argv[i])) {
		case 'b':
		case 'c':
		case 'f':
		case 'p':
		case 's':
			nfiles++;
		case 'o':
			break;
		}
	}
	if (nfiles > 1)
		cflag = 1;
	for (i = 0; i < argc; i++) {
		switch (c = getsuf(cfile = argv[i])) {
		case 'c':
			if (nfiles > 1)
				fprintf(diag, "%s:\n", argv[i]);
			else if (nfiles == 1)
				obj1 = setsuf(savestr(argv[i]));
			if (testfile(argv[i]) != 0) {
				errflag = 1;
				break;
			}
			if (compile(argv[i]) != 0) {
				errflag = 1;
				break;
			}
			if (cflag) {
				if (nodup(s = setsuf(argv[i])))
					*clp++ = s;
			} else
				*clp++ = t_o;
			break;
		case 'f':
			if (testfile(argv[i]) != 0) {
				errflag = 1;
				break;
			}
			if (nfiles > 1)
				fprintf(diag, "%s:\n", argv[i]);
			else if (nfiles == 1)
				obj1 = setsuf(savestr(argv[i]));
			dbg("F77.");
			sprintf(cmd, "%s %s %s %s", f77, f77buf, f77flags, argv[i]);
			if (callsys(cmd) != 0) {
				errflag = 1;
				break;
			}
			if (cflag) {
				if (nodup(s = setsuf(argv[i])))
					*clp++ = s;
			} else
				*clp++ = t_o;
			break;
		case 's':
			if (Sflag)
				break;
			if (testfile(argv[i]) != 0) {
				errflag = 1;
				break;
			}
			if (cflag) {
				setname(t_o, argv[i]);
				*lastchar(t_o) = 'o';
			}
			if (nfiles > 1)
				fprintf(diag, "%s:\n", argv[i]);
			dbg("ASM.");
			sprintf(cmd, "%s %s -u -o %s %s", cas, asflags, t_o, argv[i]);
			if (callsys(cmd) != 0) {
				errflag = 1;
				break;
			}
			if (nfiles == 1 && !cflag)
				obj1 = setsuf(argv[i]);
			if (cflag) {
				if (nodup(s = setsuf(argv[i])))
					*clp++ = s;
			} else
				*clp++ = t_o;
			break;
		case 'o':
			if (nodup(argv[i]))
				*clp++ = argv[i];
			break;
		case 'b':
		case 'p':
			break;
		default:
			if (strcmp(argv[i], "-o") == 0) {
				if (++i >= argc)
					error("No name behind -o");
				outfile = argv[i];
			} else
				*clp++ = argv[i];
			break;
		}
	}
	if (loadflag && !errflag && !Sflag)
		load(av, clp);
	dexit(errflag);
}

/* more options for cpp */
addcpp(s)
register char *s;
{
	while (*s) {
		if (cppp >= &cppbuf[sizeof cppbuf - 1])
			error("Too many options for cpp");
		*cppp++ = *s++;
	}
}

/* the options for ld in s, one argument each */
ldargs(s, sep)
register char *s;
int	sep;
{
	while (*s) {
		while (*s == sep)
			*s++ = 0;
		if (*s)
			*clp++ = s;
		while (*s && *s != sep)
			s++;
	}
}

/* the name of a file of its own for the source f */
setname(buf, f)
char	*buf, *f;
{
	f = basename(f);
	if (strlen(f) >= sizeof t_o)
		error("Name too long");
	strcpy(buf, f);
}

/* the program for the messages */
setpass(s)
char	*s;
{
	strncpy(curpass, s, sizeof curpass - 1);
}

/* the segmented passes */
seg()
{
	*clp++ = "-z";
	cpp = "/lib/cpp";
	cparse = "/lib/scparse";
	codgen = "/lib/scodgen";
	popt = "/lib/spopt";
	cas = "/bin/cas";
	ld = "/bin/sld";
	crt0 = "/lib/scrt0.o";
	mcrt0 = "/lib/smcrt0.o";
	libs[0] = "/lib/slibc.a";
	nulldef = "-DNULL=0L";
	gopt = "/lib/gopt";
	f77 = "/z/bin/sf77";
	basicc = "/z/bin/sbasic";
#ifndef WEGA
	fas = "/z/bin/lib/fas";
	libfpc = "/z/bin/lib/slibfpc.a";
	libfp = "/z/bin/lib/slibfp.a";
#endif
	gbuf = "-Z";
}

/* preprocess, parse, optimize, generate and assemble one C file; returns 0, 1 (error) or 2 (compiler error) */
compile(f)
char	*f;
{
	int x;

	cfile = f;
	if (cflag || Sflag) {
		setname(t_o, cfile);
		*lastchar(t_o) = 'o';
	}
	if (Eflag)
		t_p[0] = 0;
	else if (Pflag) {
		setname(t_p, cfile);
		*lastchar(t_p) = 'i';
	}
	dbg("CPP.");
	sprintf(cmd, "%s %s %s %s  %s %s", cpp, nulldef, cppflags, cppbuf, cfile, t_p);
	if (callsys(cmd) != 0)
		goto err;
	if (Pflag)
		goto ok;
	dbg("CPARSE.");
	/* -R: gopt -3 and -5 give out the registers themselves */
	sprintf(cmd, "%s %s %s%s -E %s <%s", cparse, cparsebuf, cparseflags,
	    optlev == '3' || optlev == '5' ? " -R" : "", cutsuf(t_I), t_p);
	switch (x = callsys(cmd)) {
	case 0:
		if ((x = gopass()) != 0)
			goto bad1;
		if ((x = asspass()) != 0)
			goto bad2;
	ok:
		x = 0;
	done:
		return (x);
	case 1:
	err:
		error("Error.  No assembly.");
		x = 1;
		goto done;
	default:
		fatal1("Compiler error in pass1: %d", x);
		x = 2;
		goto done;
	bad1:
		fatal1("Compiler error in pass2: %d", x);
		x = 2;
	bad2:
		fatal1("Compiler error in assembly: %d", x);
		x = 2;
		goto done;
	}
}

/* global optimizer (-O1 ... -O5) and code generator */
gopass()
{
	static int gonce = 1;

	if (optlev != '0') {
		dbg("GOPT.");
		sprintf(cmd, "%s %s %s -%c -E %s >%s", gopt, gbuf, goptflags, optlev, cutsuf(t_I), t_z);
		if (access(gopt, 0) != 0)
			fprintf(diag, "Global optimizer not on system- no optimization performed\n");
		else if (callsys(cmd) != 0)
			fprintf(diag, "Global optimizer error - no optimization performed\n");
		else {
			dbg("MOVE.");
			sprintf(cmd, "/bin/mv %s %s", t_z, t_I);
			if (callsys(cmd) != 0)
				fatal(" Cannot move files");
		}
	}
	if (gonce && lflag)
		codgenflags = cat(codgenflags, " -l");
	if (gonce && pflag)
		codgenflags = cat(codgenflags, " -p");
	if (gonce && (optlev == '3' || optlev == '5'))
		codgenflags = cat(codgenflags, " -R");
	if (gonce && gflag)
		codgenflags = cat(codgenflags, " -g");
	gonce = 0;
	dbg("CODGEN.");
	sprintf(cmd, "%s %s -E %s <%s >%s", codgen, codgenflags, cutsuf(t_D), t_I, t_s);
	return (callsys(cmd));
}

/* floating point assembler, peephole optimizer, then assembler or listing (-S, -Sl) */
asspass()
{
	char	buf[26];

#ifndef WEGA
	if (Fflag) {
		dbg("FAS.");
		sprintf(cmd, "%s %s >%s", fas, t_s, t_z);
		if (access(fas, 0) != 0)
			fprintf(diag, "Floating point filter not on system- no optimization performed\n");
		else if (callsys(cmd) != 0)
			fprintf(diag, "Floating point filter error - no optimization performed\n");
		else {
			dbg("MOVE.");
			sprintf(cmd, "/bin/mv %s %s", t_z, t_s);
			if (callsys(cmd) != 0)
				fatal(" Cannot move files");
		}
	}
#endif
	if (oflag) {
		dbg("POPT.");
		sprintf(cmd, "%s %s <%s >%s", popt, poptflags, t_s, t_z);
		if (callsys(cmd) != 0)
			fprintf(diag, "Peephole optimizer error - no optimization performed\n");
		else {
			dbg("MOVE.");
			sprintf(cmd, "/bin/mv %s %s", t_z, t_s);
			if (callsys(cmd) != 0)
				fatal(" Cannot move files");
		}
	}
	if (Sflag) {
		*lastchar(t_o) = 's';
		if (lflag) {
			dbg("LIST.");
			sprintf(cmd, "%s %s %s", clist, t_s, t_o);
			if (callsys(cmd) != 0)
				fatal(" Cannot list file");
		} else {
			dbg("MOVE.");
			sprintf(cmd, "/bin/mv %s %s", t_s, t_o);
			if (callsys(cmd) != 0)
				fatal(" Cannot move files");
		}
	} else {
		strcpy(buf, t_s);
		dbg("ASM.");
		if (dflag)
			sprintf(cmd, "%s %s -u -v -o %s %s", cas, asflags, t_o, buf);
		else
			sprintf(cmd, "%s %s -u -o %s %s", cas, asflags, t_o, buf);
		if (callsys(cmd) != 0)
			fatal("assembler error");
	}
	return (0);
}

/* run the loader: libraries, "-o outfile" and the command line v up to e */
load(v, e)
register char **v, **e;
{
	register char **p;
	int	i;

	for (p = libs; *p; )
		*e++ = *p++;
	*e++ = "-o";
	*e++ = outfile;
	*e = 0;
	setpass(ld);
	dbg("LOAD.");
	if (zflag) {
		for (p = v; p < e; p++)
			fprintf(diag, "%s ", *p);
		fprintf(diag, "\n");
	}
	if (nflag)
		return;
	i = fork();
	if (i == -1)
		fatal2("cannot start %s: no more processes", curpass);
	if (i == 0) {
		setsigs(0);
		execv(ld, v);
		fatal2("couldn't load %s", ld);
	}
	if (await(i) != 0) {
		errflag = 1;
		if (nfiles == 1 && !cflag) {
			dbg("MOVE.");
			sprintf(cmd, "/bin/mv %s %s", t_o, obj1);
			if (callsys(cmd) != 0)
				fatal(" Cannot move files");
		}
	}
}

/* run the command line s (words, "<in", ">out", ">>out") and return its exit code; -1 for an empty line */
callsys(s)
char	*s;
{
	char	*argv[100];
	int	app;
	int	i;
	register char *p;
	register char *in, *out;
	register int n;

	if (zflag)
		fprintf(diag, "%s\n", s);
	out = in = 0;
	argv[0] = shell;
	n = 1;
	p = s;
	while (isspace(*p))
		p++;
	while (*p) {
		if (*p == '<')
			in = p + 1;
		else if (*p == '>') {
			if (p[1] == '>') {
				app = 1;
				out = p + 2;
			} else {
				app = 0;
				out = p + 1;
			}
		} else {
			if (n >= 99)
				fatal("too many arguments");
			argv[n++] = p;
		}
		for (; !isspace(*p); p++)
			if (*p == 0)
				break;
		if (*p) {
			*p++ = 0;
			while (isspace(*p))
				p++;
		}
	}
	if (n == 1)
		return (-1);
	argv[n] = 0;
	if (nflag)
		return (0);
	setpass(argv[1]);
	i = fork();
	if (i == -1)
		fatal2("cannot start %s: no more processes", curpass);
	if (i == 0) {
		if (in && freopen(in, "r", stdin) == 0)
			fatal2("cannot open %s", in);
		if (out && freopen(out, app ? "a" : "w", stdout) == 0)
			fatal2("cannot create %s", out);
		setsigs(0);
		doexec(argv[1], argv);
		fatal2("cannot load %s", argv[1]);
	}
	return (await(i));
}

/* exec the file; a file that is not a program goes to the shell */
doexec(file, argv)
char	*file;
char	**argv;
{
	execv(file, argv + 1);
	if (errno == ENOEXEC) {
		argv[1] = file;
		execv(shell, argv);
		fatal("No shell!");
	}
	if (errno == ENOMEM)
		fatal2("%s: too large", file);
}

dbg(s)
char	*s;
{
	if (vflag)
		fprintf(diag, "\r %s\t\t\r", s);
}

/* remove the temporary files and exit; -:r runs the result */
dexit(x)
int	x;
{
	static int dexited;

	if (!dexited) {
		dexited = 1;
		cleanup();
	}
	dbg("\t\t");
	if (rflag && !x)
		execl(outfile, outfile, 0);
	exit(x);
}

setsigs(f)
int	(*f)();
{
	if (!intign)
		signal(SIGINT, f);
	if (!quitign)
		signal(SIGQUIT, f);
	if (!hupign)
		signal(SIGHUP, f);
	if (!termign)
		signal(SIGTERM, f);
}

idexit()
{
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	signal(SIGHUP, SIG_IGN);
	signal(SIGTERM, SIG_IGN);
	dexit(2);
}

/* wait for the child p and return its exit code */
await(p)
int	p;
{
	int	w, status;

	while ((w = wait(&status)) != p)
		if (w == -1)
			fatal("Bad wait code.");
	setsigs(idexit);
	if (status & 0377) {
		if (status == 0x8b)
			fatal2("Segmentation violation in %s", curpass);
		else if (status != 2)
			fatal3("Termination code : %o in %s", status, curpass);
		dexit(3);
	}
	return (status >> 8);
}

/* can the file be read? error exit if not */
testfile(f)
register char *f;
{
	register FILE *fp;

	fp = fopen(f, "r");
	if (fp) {
		fclose(fp);
		return (0);
	}
	error2("Cannot read file '%s'", f);
	return (1);
}

cleanup()
{
	unl(t_I);
	unl(t_D);
	unl(t_s);
	if (!Pflag)
		unl(t_p);
	unl(t_z);
	unl(t_S);
	if (!cflag && !Sflag)
		unl(t_o);
}

mktmps()
{
	nameit(t_I, "I");
	nameit(t_D, "D");
	nameit(t_s, "s");
	nameit(t_o, "o");
	nameit(t_p, "p");
	nameit(t_z, "z");
	nameit(t_S, "S");
}

unl(f)
register char *f;
{
	if (!dflag && f && *f)
		unlink(f);
}

nameit(buf, suffix)
char	*buf, *suffix;
{
	if (!dflag)
		sprintf(buf, "/tmp/cc.%d.%s", pid, suffix);
	else
		sprintf(buf, "cc.%d.%s", pid, suffix);
}

getsuf(s)
register char *s;
{
	for (; *s; s++)
		if (*s == '.' && s[1] && !s[2])
			return (s[1]);
	return (0);
}

char *
basename(s)
register char *s;
{
	register char *p;

	p = s;
	for (; *s; s++)
		if (*s == '/')
			p = s + 1;
	return (p);
}

char *
lastchar(s)
register char *s;
{
	while (*s)
		s++;
	return (s - 1);
}

char *
setsuf(s)
register char *s;
{
	*lastchar(s) = 'o';
	return (basename(s));
}

char *
alloc(n)
int	n;
{
	register char *p;

	p = calloc(1, n);
	if (p == 0)
		fatal("out of memory");
	return (p);
}

char *
savestr(s)
char	*s;
{
	return (strcpy(alloc(strlen(s) + 1), s));
}

char *
cutsuf(s)
char	*s;
{
	register char *p, *q, *r;

	p = strcpy(alloc(strlen(s) + 1), s);
	r = 0;
	for (q = p; *q; q++)
		if (*q == '.')
			r = q;
	if (r)
		*r = 0;
	return (p);
}

char *
cat(a, b)
char	*a, *b;
{
	char	*p;

	p = strcpy(alloc(strlen(a) + strlen(b) + 1), a);
	return (strcat(p, b));
}

/* is the name not yet in the argument list for ld? */
nodup(l)
char	*l;
{
	register char **p;

	for (p = av; p < clp; p++)
		if (strcmp(*p, l) == 0)
			return (0);
	return (1);
}

error(s)
char	*s;
{
	error2("%s", s);
}

error1(s, x)
char	*s;
int	x;
{
	char	buf[2];

	buf[0] = x;
	buf[1] = 0;
	error2(s, buf);
}

error2(s, x)
char	*s, *x;
{
	fprintf(diag, "Error in file %s: ", cfile);
	fprintf(diag, s, x);
	fprintf(diag, "\n");
	quit();
}

fatal(s)
char	*s;
{
	fatal2("%s", s);
}

fatal1(s, x)
char	*s;
int	x;
{
	fprintf(diag, "Compiler error in file %s: ", cfile);
	fprintf(diag, s, x);
	fprintf(diag, "\n");
	quit();
}

fatal2(s, x)
char	*s, *x;
{
	fprintf(diag, "Compiler error in file %s: ", cfile);
	fprintf(diag, s, x);
	fprintf(diag, "\n");
	quit();
}

fatal3(s, x, y)
char	*s;
int	x;
char	*y;
{
	fprintf(diag, "Compiler error in file %s: ", cfile);
	fprintf(diag, s, x, y);
	fprintf(diag, "\n");
	quit();
}

quit()
{
	dexit(1);
}
