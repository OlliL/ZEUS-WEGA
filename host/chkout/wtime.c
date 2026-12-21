/* wtime.c (host only): the clock of WEGA and the ctime of its libc, for chkout on the host.
 *
 * The original links ctime 0_1 of old/lib/libc-v1.a (old/lib/oldlibc/ctime/0_1.c, the ctime of System III): the zone from
 * TZ ("ESTn" or "ESTnEDT", n hours west of Greenwich, -n east), without TZ EST and EDT; summer time from the last Sunday
 * of April 2:00 to the last Sunday of October 1:00 (1974 and 1975 from a table). localtime and gmtime here are those
 * functions with the fields by name instead of the walk of an int pointer through struct tm.
 *
 * The clock: CHKOUT_TIME (seconds), if set, else the clock of the host. Under the emulator the clock of the machine
 * gives the time of the build (host/tools/wbin.sh: 605545021, CHKOUT_TIME another one); host/release/hbin.sh sets the same. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "chkout.h"
#include "proto.h"

static int dmsize[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
static long timezone_ = 5 * 60 * 60;
static char tzname_[2][4] = { "EST", "EDT" };
static int daylight_ = 1;
static struct { int daylb, dayle; } daytab[] = {
	{ 5, 333 },	/* 1974: Jan 6 - last Sun. in Nov */
	{ 58, 303 },	/* 1975: Last Sun. in Feb - last Sun in Oct */
};

long wega_time(void)
{
	char *p = getenv("CHKOUT_TIME");

	return p && *p ? strtol(p, 0, 10) : (long)time(0);
}

static int wdysize(int y)
{
	return y % 4 == 0 ? 366 : 365;
}

static struct tm *gmtime_(long tim)
{
	static struct tm xtime;
	long hms, day;
	int d0, d1;

	hms = tim % 86400L;
	day = tim / 86400L;
	if (hms < 0) {
		hms += 86400L;
		day -= 1;
	}
	xtime.tm_sec = hms % 60;
	d1 = hms / 60;
	xtime.tm_min = d1 % 60;
	xtime.tm_hour = d1 / 60;
	xtime.tm_wday = (day + 7340036L) % 7;
	if (day >= 0)
		for (d1 = 70; day >= wdysize(d1); d1++)
			day -= wdysize(d1);
	else
		for (d1 = 70; day < 0; d1--)
			day += wdysize(d1 - 1);
	xtime.tm_year = d1;
	xtime.tm_yday = d0 = day;
	if (wdysize(d1) == 366)
		dmsize[1] = 29;
	for (d1 = 0; d0 >= dmsize[d1]; d1++)
		d0 -= dmsize[d1];
	dmsize[1] = 28;
	xtime.tm_mday = d0 + 1;
	xtime.tm_mon = d1;
	xtime.tm_isdst = 0;
	return &xtime;
}

static int sunday(struct tm *t, int d)
{
	if (d >= 58)
		d += wdysize(t->tm_year) - 365;
	return d - (d - t->tm_yday + t->tm_wday + 700) % 7;
}

static void tzset_(void)
{
	char *p, *q;
	int n, sign;

	if ((p = getenv("TZ")) && *p) {
		n = 3;
		q = tzname_[0];
		do
			*q++ = *p ? *p++ : ' ';
		while (--n);
		if ((sign = *p == '-'))
			p++;
		n = 0;
		while (*p >= '0' && *p <= '9')
			n = n * 10 + *p++ - '0';
		if (sign)
			n = -n;
		timezone_ = (long)(n * 60) * 60;
		if ((daylight_ = *p != '\0')) {
			q = tzname_[1];
			n = 3;
			do
				*q++ = *p ? *p++ : ' ';
			while (--n);
		}
	}
}

struct tm *wega_localtime(long tim)
{
	struct tm *ct;
	int dayno, daylbegin, daylend;
	long copyt;

	tzset_();
	copyt = tim - timezone_;
	ct = gmtime_(copyt);
	dayno = ct->tm_yday;
	daylbegin = 119;	/* last Sun in Apr */
	daylend = 303;		/* Last Sun in Oct */
	if (ct->tm_year == 74 || ct->tm_year == 75) {
		daylbegin = daytab[ct->tm_year - 74].daylb;
		daylend = daytab[ct->tm_year - 74].dayle;
	}
	daylbegin = sunday(ct, daylbegin);
	daylend = sunday(ct, daylend);
	if (daylight_ && (dayno > daylbegin || (dayno == daylbegin && ct->tm_hour >= 2)) &&
	    (dayno < daylend || (dayno == daylend && ct->tm_hour < 1))) {
		copyt += 1 * 60 * 60;
		ct = gmtime_(copyt);
		ct->tm_isdst++;
	}
	return ct;
}

static char *ct_numb(char *cp, int n)
{
	cp++;
	if (n >= 10)
		*cp++ = (n / 10) % 10 + '0';
	else
		*cp++ = ' ';
	*cp++ = n % 10 + '0';
	return cp;
}

char *wega_ctime(long t)
{
	static char cbuf[26];
	struct tm *tm = wega_localtime(t);
	char *cp;
	const char *ncp;

	strcpy(cbuf, "Day Mon 00 00:00:00 1900\n");
	ncp = &"SunMonTueWedThuFriSat"[3 * tm->tm_wday];
	cp = cbuf;
	*cp++ = *ncp++;
	*cp++ = *ncp++;
	*cp++ = *ncp++;
	cp++;
	ncp = &"JanFebMarAprMayJunJulAugSepOctNovDec"[tm->tm_mon * 3];
	*cp++ = *ncp++;
	*cp++ = *ncp++;
	*cp++ = *ncp++;
	cp = ct_numb(cp, tm->tm_mday);
	cp = ct_numb(cp, tm->tm_hour + 100);
	cp = ct_numb(cp, tm->tm_min + 100);
	cp = ct_numb(cp, tm->tm_sec + 100);
	if (tm->tm_year >= 100) {
		cp[1] = '2';
		cp[2] = '0';
	}
	cp += 2;
	ct_numb(cp, tm->tm_year + 100);
	return cbuf;
}
