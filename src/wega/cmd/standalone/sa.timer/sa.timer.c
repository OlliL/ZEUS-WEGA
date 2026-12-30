/******************************************************************************
*******************************************************************************
 
	W E G A - Quelle	(C) ZFT/KEAW Abt. Basissoftware - 1988
 
	Standalone	Modul:	sa.timer.c
 
	Bearbeiter:	P. Hoge
	Datum:		10.5.88
	Version:	1.1
 
*******************************************************************************

	Datum/Zeit des Uhrmoduls setzen
	Gueltig: U130 1.1.80 - 31.12.2019, RTC-72421 1.1.70 - 31.12.2037

*******************************************************************************
******************************************************************************/
 

#include "../../../uts/dev/clock/clock.h"

int	u130dat(), u130tim(), u130go();
int	r421dat(), r421tim(), r421go();

struct module {				/* ein Uhrmodul */
	char	*name;
	int	(*found)();
	int	minyear, maxyear;	/* seit 1900 */
	int	(*setdate)(), (*settime)(), (*go)();
} modules[] = {
	{ "U130", u130fnd, 80, 119, u130dat, u130tim, u130go },
	{ "RTC-72421", r421fnd, 70, 137, r421dat, r421tim, r421go },
	{ 0 }
};

static	int  dmsize[] =		/* Tage/Monat (kumulierend) */
	{ 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365 };

char	estring[20];
int	num[3];
long	gettime();

main()
{
	register struct module *m;

	for (m = modules; m->name; m++)
		if ((*m->found)())
			break;
	if (m->name == 0) {		/* Uhrmodul vorhanden ? */
		printf("Timer not available\n");
		exit(1);
	}
	printf("Timer: %s\n", m->name);
	outtime(gettime());	/* Uhrenmodul lesen, Datum/Zeit ausgeben */
	if (settimer(m) == 0) {	/* Uhrenmodul neu programmieren */
		printf("Timer does not answer\n");
		exit(1);
	}
	outtime(gettime());
	exit(0);
}

/* the numbers of estring, one or two digits each with '/' or ':' between them, into num: 1 if there are just n */
numbers(n)
register n;
{
	register char *p;
	register i;

	p = estring;
	for (i = 0; i < n; i++) {
		if (i > 0 && *p != '/' && *p != ':')
			return(0);
		if (i > 0)
			p++;
		if (*p < '0' || *p > '9')
			return(0);
		num[i] = *p++ - '0';
		if (*p >= '0' && *p <= '9')
			num[i] = num[i]*10 + (*p++ - '0');
	}
	return(*p == 0);
}

outtime(time)
long time;
{
	register year, month, day, hour, mins, secs;
	register i;

	if (time == 0) {
		printf("Date and time are not set\n");
		return;
	}
	secs = time % 60;	/* in Sekunden */
	time /= 60;		/* in Minuten */
	mins = time % 60;
	time /= 60;		/* in Stunden */
	hour = time % 24;
	time /= 24;		/* in Tagen */

	day = time;
	for (year = 1970; day >= (i = year%4 ? 365 : 366); year++)
		day -= i;
	day++;				/* Tag des Jahres */
	i = 0;
	for (month = 1; day > dmsize[month]+i; month++)
		if (year%4 == 0 && month == 1)
			i = 1;
	day -= dmsize[month-1];
	if (month > 2)
		day -= i;
	printf("Date is: %d/%d/%d\n", month, day, year);
	printf("Time is: %d:%d:%d GMT\n", hour, mins, secs);
}

/* 0: das Modul antwortet nicht */
settimer(m)
register struct module *m;
{
	register year, month, day, hour, mins;

loop1:
	printf("Enter new Date (MM/DD/YY) : ");
	gets(estring, sizeof estring);
	if (estring[0] == 0)
		goto loop2;
	if (numbers(3) == 0)
		goto loop1;
	month = num[0];
	day = num[1];
	year = num[2];
	if (clksec(year, month, day, 0, 0, 1) == 0)
		goto loop1;
	mins = year < 70 ? year + 100 : year;
	if (mins < m->minyear || mins > m->maxyear)
		goto loop1;
	if ((*m->setdate)(year, month, day) == 0)
		return(0);

loop2:
	printf("Enter new Time in GMT (HH:MM) : ");
	gets(estring, sizeof estring);
	if (estring[0] == 0)
		return(1);
	if (numbers(2) == 0)
		goto loop2;
	hour = num[0];
	mins = num[1];
	if (mins > 59 || hour > 23)
		goto loop2;
	if ((*m->settime)(hour, mins) == 0)
		return(0);
	printf("Enter Return to start time : ");
	gets(estring, 1);
	(*m->go)();
	return(1);
}
