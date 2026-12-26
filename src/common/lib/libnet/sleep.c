/*
 * sleep.c: sleep without SIGALRM, whose handler the sleep of libc would take away from a program with signals of BSD.
 */

#include <sys/types.h>
#include <sys/time.h>

unsigned
sleep(n)
unsigned n;
{
	struct timeval tv;

	if (n) {
		tv.tv_sec = n;
		tv.tv_usec = 0;
		select(0, (fd_set *)0, (fd_set *)0, (fd_set *)0, &tv);
	}
	return(0);
}
