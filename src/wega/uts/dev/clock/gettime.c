/* gettime.c: date and time of the clock module, of whichever is there */

#include "clock.h"

static	int  dmsize[] =		/* days before the month */
	{ 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365 };

/* the time for the start of the system; 0: no clock module, or none with a valid time */
long
gettime()
{
	if (u130fnd())
		return(u130get());
	if (r421fnd())
		return(r421get());
	return(0L);
}

/* the seconds since 1.1.1970 of a date (year 0 to 99: 1970 to 2037; month 1 to 12) and a time; 0: there is no such date or time */
long
clksec(year, month, day, hour, mins, secs)
register year, month, day;
{
	register long time;
	register i;

	if (year < 0 || year > 99 || month < 1 || month > 12 || day < 1 ||
	    hour < 0 || hour > 23 || mins < 0 || mins > 59 || secs < 0 || secs > 59)
		return(0L);
	if (year < 70)
		year += 100;
	if (year > 137)
		return(0L);
	i = dmsize[month] - dmsize[month-1];
	if (year%4 == 0 && month == 2)
		i++;
	if (day > i)
		return(0L);
	i = dmsize[month-1];
	if (year%4 == 0 && month > 2)
		i++;
	time = (year-69)/4;
	time += 365*(year-70)+i;
	time += day - 1;
	time = 24*time + hour;
	time = 60*time + mins;
	return(60*time + secs);
}
