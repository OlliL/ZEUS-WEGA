char sccsid[] = "@[$]isrio.c	1.2  07/24/82 00:58:11 - Zilog Inc";

/*
 * isrio - is the terminal a RIO system (MCZ)? It answers ESC ? with "qq"
 *
 * No source is known: written from the binary of ZEUS 3.21.
 */
#include <stdio.h>
#include <sgtty.h>
#include <signal.h>

int late;			/* no answer after 3 seconds */
char c1, c2;
int flags;
struct sgttyb tty;

main()
{
	int timeout();

	signal(SIGALRM, timeout);
	gtty(0, &tty);
	flags = tty.sg_flags;
	tty.sg_flags |= RAW;
	tty.sg_flags &= ~ECHO;
	stty(0, &tty);
	fprintf(stderr, "%c", 1);
	fprintf(stderr, "%c?", 033);
	late = 0;
	alarm(3);
	c1 = getchar();
	alarm(0);
	if (late)
		printf("n\n");
	else {
		c2 = getchar();
		if (c1 == 'q' && c2 == 'q')
			printf("y\n");
		else
			printf("n\n");
	}
	tty.sg_flags = flags;
	stty(0, &tty);
	exit(0);
}

timeout()
{
	signal(SIGALRM, timeout);
	late = 1;
}
