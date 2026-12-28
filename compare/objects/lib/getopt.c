/* getopt.c: options of one letter, a colon behind those with an argument */
int opterr = 1, optind = 1, optopt;
char *optarg;
char *index();
getopt(argc, argv, opts) int argc; char **argv, *opts; {
	static int sp = 1; register char *cp; register int c;
	if (sp == 1) if (optind >= argc || argv[optind][0] != '-' || argv[optind][1] == 0) return -1;
	optopt = c = argv[optind][sp];
	if (c == ':' || (cp = index(opts, c)) == 0) { if (opterr) puts("bad option"); if (argv[optind][++sp] == 0) { optind++; sp = 1; } return '?'; }
	if (*++cp == ':') {
		if (argv[optind][sp + 1]) optarg = &argv[optind++][sp + 1];
		else if (++optind >= argc) { sp = 1; return '?'; } else optarg = argv[optind++];
		sp = 1;
	} else { if (argv[optind][++sp] == 0) { sp = 1; optind++; } optarg = 0; }
	return c;
}
