/*
 * strerror.c: strerror, and perror with it: libc does not know the errors of the network.
 */

#include <errno.h>

extern	int	sys_nerr;
extern	char	*sys_errlist[];

static	char	*neterr[] = {			/* from EWOULDBLOCK on: sys/neterr.h */
	"Operation would block",
	"Operation now in progress",
	"Operation already in progress",
	"Socket operation on non-socket",
	"Destination address required",
	"Message too long",
	"Protocol wrong type for socket",
	"Protocol not available",
	"Protocol not supported",
	"Socket type not supported",
	"Operation not supported on socket",
	"Protocol family not supported",
	"Address family not supported by protocol family",
	"Address already in use",
	"Can't assign requested address",
	"Network is down",
	"Network is unreachable",
	"Network dropped connection on reset",
	"Software caused connection abort",
	"Connection reset by peer",
	"No buffer space available",
	"Socket is already connected",
	"Socket is not connected",
	"Can't send after socket shutdown",
	"Too many references: can't splice",
	"Connection timed out",
	"Connection refused",
	"Host is down",
	"No route to host",
};

char *
strerror(n)
register n;
{
	static char buf[24];

	if (n >= EWOULDBLOCK && n <= EHOSTUNREACH)
		return(neterr[n - EWOULDBLOCK]);
	if (n > 0 && n < sys_nerr)
		return(sys_errlist[n]);
	sprintf(buf, "Unknown error: %d", n);
	return(buf);
}

perror(s)
register char *s;
{
	register char *cp;

	cp = strerror(errno);
	if (s && *s) {
		write(2, s, strlen(s));
		write(2, ": ", 2);
	}
	write(2, cp, strlen(cp));
	write(2, "\n", 1);
}
