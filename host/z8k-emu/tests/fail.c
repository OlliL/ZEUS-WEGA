/* system calls that fail on purpose (fault.c): the second fork, both pipes (the second by its number), the first break (malloc) of a.out */
#include <stdio.h>

extern int errno;
char *malloc();

main()
{
	int i, n, p[2], pid;

	setbuf(stdout, NULL);
	for (i = 1; i <= 3; i++) {
		errno = 0;
		if ((pid = fork()) == 0)
			exit(0);
		printf("fork %d: %s %d\n", i, pid < 0 ? "failed" : "done", errno);
		if (pid > 0)
			wait((int *)0);
	}
	for (i = 1; i <= 2; i++) {
		errno = 0;
		printf("pipe %d: %d", i, pipe(p));
		printf(" %d\n", errno);
	}
	for (i = n = 0; i < 10; i++)
		if (malloc(3000) == 0)
			n++;
	/* libc: the first one fails; slibc makes a new segment then (malloc.c) */
	printf("malloc: %s\n", n == (sizeof(char *) == 2) ? "as it should" : "wrong");
	exit(0);
}
