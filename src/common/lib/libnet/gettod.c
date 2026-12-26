/*
 * gettod.c: gettimeofday, on ftime
 */

#include <sys/types.h>
#include <sys/time.h>
#include <sys/timeb.h>

gettimeofday(tp, tzp)
register struct timeval *tp;
register struct timezone *tzp;
{
	struct timeb tb;

	if (ftime(&tb) < 0)
		return(-1);
	if (tp) {
		tp->tv_sec = tb.time;
		tp->tv_usec = (long)tb.millitm * 1000;
	}
	if (tzp) {
		tzp->tz_minuteswest = tb.timezone;
		tzp->tz_dsttime = tb.dstflag;
	}
	return(0);
}
