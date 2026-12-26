/*
 * syslog.c: messages of the daemons, without a syslogd and without a file that grows: LOG_ERR and worse go to the console, the rest
 * is dropped. setlogmask changes that.
 */

#include <syslog.h>
#include <errno.h>
#include <signal.h>

static	int	LogStat = 0;
static	char	*LogTag = "syslog";
static	int	LogMask = LOG_UPTO(LOG_ERR);

/*
 * The arguments: as printf in libc, words that go on as they came.
 */
#ifdef SEG
syslog(pri, fmt, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10)
#else
syslog(pri, fmt, a1, a2, a3, a4, a5, a6)
#endif
int pri;
register char *fmt;
{
	char f[200], buf[600];
	register char *t;
	char *cp;
	register fd, pid, p;
	int serrno, status;
	long omask;

	serrno = errno;
	if ((LOG_MASK(LOG_PRI(pri)) & LogMask) == 0)
		return;
	for (t = f; (*t = *fmt) && t < &f[sizeof(f)-60]; fmt++)
		if (*fmt == '%' && fmt[1] == 'm') {
			fmt++;
			for (cp = strerror(serrno); *t = *cp++; t++)
				;
		} else
			t++;
	*t = '\0';
	if (LogStat & LOG_PID)
		sprintf(buf, "%s[%d]: ", LogTag, getpid());
	else
		sprintf(buf, "%s: ", LogTag);
#ifdef SEG
	sprintf(buf + strlen(buf), f, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
#else
	sprintf(buf + strlen(buf), f, a1, a2, a3, a4, a5, a6);
#endif
	for (t = buf; *t; t++)
		;
	if (t[-1] == '\n')
		t--;
	strcpy(t, "\r\n");
	/* a child opens the console: it would become the terminal of this process */
	omask = sigblock(sigmask(SIGCHLD));
	if ((pid = fork()) == 0) {
		if ((fd = open("/dev/console", 1)) >= 0)
			write(fd, buf, strlen(buf));
		_exit(0);
	}
	if (pid > 0)
		while ((p = wait(&status)) != pid)
			if (p < 0 && errno != EINTR)
				break;
	sigsetmask(omask);
	errno = serrno;
}

openlog(ident, logstat, logfac)
char *ident;
{

	if (ident)
		LogTag = ident;
	LogStat = logstat;
}

closelog()
{
}

setlogmask(pmask)
{
	int omask;

	omask = LogMask;
	if (pmask)
		LogMask = pmask;
	return(omask);
}
