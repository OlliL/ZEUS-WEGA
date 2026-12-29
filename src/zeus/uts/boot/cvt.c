/*
 * numbers to decimal strings (the boot program of ZEUS 3.21)
 */
char	cvtwstr[] = "@[$]cvt.c		Rev : 1.2	06/28/84 17:42:15";

char *
itoa(n)
unsigned n;
{
	unsigned m;
	int d, last, i;
	unsigned p;
	char s[2];
	static char buf[10];

	last = 0;
	buf[0] = '\0';
	s[1] = '\0';
	do {
		m = n;
		d = 0;
		p = 1;
		while (m > 9) {
			m /= 10;
			d++;
		}
		while (d + 1 < last) {
			strcat(buf, "0");
			last--;
		}
		s[0] = m + '0';
		strcat(buf, s);
		for (i = 0; i < d; i++)
			p *= 10;
		last = d;
	} while (n -= d ? m * p : m);
	while (d--)
		strcat(buf, "0");
	return(buf);
}

char *
ltoa(n)
unsigned long n;
{
	unsigned long m, p;
	int d, i, last;
	char s[2];
	static char buf[12];

	last = 0;
	buf[0] = '\0';
	s[1] = '\0';
	do {
		m = n;
		d = 0;
		p = 1;
		while (m > 9) {
			m /= 10;
			d++;
		}
		while (d + 1 < last) {
			strcat(buf, "0");
			last--;
		}
		s[0] = m + '0';
		strcat(buf, s);
		for (i = 0; i < d; i++)
			p *= 10;
		last = d;
	} while (n -= d ? m * p : m);
	while (d--)
		strcat(buf, "0");
	return(buf);
}
