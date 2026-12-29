static char sccsid[] = "@[$]getopt.c\t2.1  07/28/82 14:18:26 - Zilog Inc";
#include	<stdio.h>
char	*strchr();

main(argc, argv)
int argc;
char **argv;
{
	char	c;
	extern	int optind;
	extern	char *optarg;
	int	errflg = 0;
	char	tmpstr[4];
	char	*outstr;
	char	*malloc();
	int	i, n;
	char	*goarg;

	if(argc < 2) {
		fputs("usage: getopt legal-args $*\n", stderr);
		exit(2);
	}

	goarg = argv[1];
	argv[1] = argv[0];
	argv++;
	argc--;

	n = 4;			/* "-- "; each letter can become "-x " */
	for(i = 1; i < argc; i++)
		n += 3 * strlen(argv[i]) + 2;
	if((outstr = malloc(n)) == NULL) {
		fputs("getopt: too many arguments\n", stderr);
		exit(2);
	}
	outstr[0] = '\0';

	while((c=getopt(argc, argv, goarg)) != EOF) {
		if(c=='?') {
			errflg++;
			continue;
		}

		tmpstr[0] = '-';
		tmpstr[1] = c;
		tmpstr[2] = ' ';
		tmpstr[3] = '\0';

		strcat(outstr, tmpstr);

		if(*(strchr(goarg, c)+1) == ':') {
			strcat(outstr, optarg);
			strcat(outstr, " ");
		}
	}

	if(errflg) {
		exit(2);
	}

	strcat(outstr, "-- ");
	while(optind < argc) {
		strcat(outstr, argv[optind++]);
		strcat(outstr, " ");
	}

	printf("%s\n", outstr);
	exit(0);
}

