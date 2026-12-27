/* exec takes 5119 characters of arguments and environment, each string with its null byte (NCARGS, sys1.c): one more is E2BIG */
#include <stdio.h>

extern int errno;
char big[6000];

/* the program itself again with "x", a string of n characters and the environment e: 2 + 2 + n + 1 characters and those of e */
try(n, e)
char **e;
{
	int st;

	big[n] = 0;
	if (fork() == 0) {
		execle("./a.out", "a", "x", big, (char *)0, e);
		printf("%d: errno %d\n", n, errno);
		exit(1);
	}
	wait(&st);
	big[n] = 'y';
}

main(argc, argv)
char **argv;
{
	static char *none[1], *one[2];
	int i;

	setbuf(stdout, NULL);
	if (argc > 1) {
		printf("%d: run\n", strlen(argv[2]));
		exit(0);
	}
	for (i = 0; i < sizeof big; i++)
		big[i] = 'y';
	one[0] = "A=123";
	try(3000, none);
	try(5114, none);
	try(5115, none);
	try(5108, one);
	try(5109, one);
	try(5900, none);
	exit(0);
}
