/*
**	sleep -- suspend execution for an interval
**
**		sleep time
*/

#include	<stdio.h>

static char sccsid[] = "@[$]sleep.c\t2.1  07/24/82 03:03:23 - Zilog Inc";

main(argc, argv)
char **argv;
{
	int	c;
	long	n;
	char	*s;

	n = 0;
	if(argc < 2) {
		fprintf(stderr, "usage: sleep time\n");
		exit(2);
	}
	s = argv[1];
	while(c = *s++) {
		if(c<'0' || c>'9') {
			fprintf(stderr, "sleep: bad character in argument\n");
			exit(2);
		}
		n = n*10 + c - '0';
	}
	for(; n > 32000; n -= 32000)
		sleep(32000);
	sleep((int)n);
	exit(0);
}
