static char sccsid[] = "@[$]datem.c\t1.7  06/01/84 01:49:02 - Zilog Inc";

#include <stdio.h>
#include <ctype.h>
#include <signal.h>
#include <time.h>

char *months[] = {
	0, "jan", "feb", "mar", "apr", "may", "jun", "jul", "aug", "sep", "oct", "nov", "dec"
};

char dbuf[11];		/* the argument of date(1): mmddhhmmyy */
int year;

struct {			/* syscon: getsw in subr.c of the kernel */
	int c_switch;
	long c_kernel, c_memory;
	char c_numterm, c_flags;
	int c_spare1, c_spare2;
} con;
#define CLKTIME	04		/* c_spare1: the time at the start came from the clock module (WEGA; 0 on ZEUS) */

struct tm *localtime();
char *ctime();
long time();

timeout()
{
	printf("\nTimeout - No user reply after 2 minutes\n");
	exit(0);
}

main()
{
	int ok, ends = 0;
	char line[512];
	long now;
	struct tm *tm;
	char *s;

	if (syscon(&con) == 0 && (con.c_spare1 & CLKTIME)) {
		time(&now);
		printf("Date and time from the clock module: %s", ctime(&now));
		exit(0);
	}
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	dbuf[10] = 0;
	ok = 0;
	time(&now);
	tm = localtime(&now);
	year = tm->tm_year;
	sprintf(&dbuf[0], "%02d", tm->tm_mon + 1);
	sprintf(&dbuf[2], "%02d", tm->tm_mday);
	s = ctime(&now);
	printf("Last known date and time: %s\n", s);
	signal(SIGALRM, timeout);
	alarm(120);
	while (!ok) {
		printf("Enter Date (MM/DD/YY or <cr>): ");
		if (gets(line) == NULL) {
			if (++ends > 20) {	/* not a terminal, or it is gone */
				printf("\nNo input\n");
				exit(1);
			}
			clearerr(stdin);
			continue;
		}
		ends = 0;
		if (line[0] == 0)
			break;
		alarm(120);
		ok = date(line);
	}
	ok = 0;
	while (!ok) {
		printf("Enter Time (HH:MM): ");
		if (gets(line) == NULL) {
			if (++ends > 20) {	/* not a terminal, or it is gone */
				printf("\nNo input\n");
				exit(1);
			}
			clearerr(stdin);
			continue;
		}
		ends = 0;
		alarm(120);
		if (line[0] == 0) {
			printf("A time must be specified!  Try again\n\n");
			continue;
		}
		ok = tim(line);
	}
	alarm(0);
	sprintf(&dbuf[8], "%02d", year % 100);
	execl("/bin/date", "/bin/date", dbuf, 0);
	perror("date");
	exit(0);
}

date(str)
char *str;
{
	register char *s;
	char *f[6];
	register n;
	int mon, day;

	s = str;
	day = 0;
	mon = 0;
	for (n = 0; n < 6; n++) {
		f[n] = s;
		while (*s != '-' && *s != '/' && *s)
			s++;
		if (*s == 0)
			break;
		*s++ = 0;
	}
	if (n != 2) {
		printf("Invalid date, format is MM/DD/YY; Try again\n\n");
		return (0);
	}
	if (isdigit(*f[1])) {
		n = atoi(f[1]);
		if (n < 1 || n > 31) {
			printf("Invalid day specified; Try again\n\n");
			return (0);
		}
		day = n;
	} else {
		for (n = 1; n < 13; n++) {
			for (s = f[1]; *s; s++)
				if (isupper(*s))
					*s = *s + 'a' - 'A';
			if (strcmp(months[n], f[1]) == 0) {
				mon = n;
				break;
			}
		}
		if (n >= 13) {
			printf("Invalid month specified; Try again\n\n");
			return (0);
		}
	}
	if (day == 0) {
		n = atoi(f[0]);
		if (n < 1 || n > 31) {
			printf("Invalid day specified; Try again\n\n");
			return (0);
		}
		day = n;
	} else {
		n = atoi(f[0]);
		if (n < 1 || n > 12) {
			printf("Invalid month specified; Try again\n\n");
			return (0);
		}
		mon = n;
	}
	sprintf(&dbuf[0], "%02d", mon);
	sprintf(&dbuf[2], "%02d", day);
	if (strlen(f[2]) > 2) {
		printf("Invalid year specified; Try again\n\n");
		return (0);
	}
	if (!isdigit(f[2][0]) || !isdigit(f[2][1])) {
		printf("Invalid year specified; Try again\n\n");
		return (0);
	}
	n = atoi(f[2]);
	if (n > 37 && n < 70) {		/* 1970 to 2037, as date */
		printf("Invalid year specified; Try again\n\n");
		return (0);
	}
	year = n;
	return (1);
}

tim(str)
char *str;
{
	int t[6];
	register char *s;
	register char *p;
	register n;

	s = str;
	for (n = 0; n < 6; n++) {
		p = s;
		while (*s != ':' && *s)
			s++;
		if (*s) {
			*s++ = 0;
			t[n] = atoi(p);
		} else {
			t[n] = atoi(p);
			break;
		}
	}
	if (n >= 3 || n < 1) {
		printf("Invalid time specified; Try again\n\n");
		return (0);
	}
	if (t[0] < 0 || t[0] >= 24) {
		printf("Invalid hour specified (24 hour clock); Try again\n\n");
		return (0);
	}
	sprintf(&dbuf[4], "%02d", t[0]);
	if (t[1] < 0 || t[1] >= 60) {
		printf("Invalid minutes specified; Try again\n\n");
		return (0);
	}
	sprintf(&dbuf[6], "%02d", t[1]);
	return (1);
}
