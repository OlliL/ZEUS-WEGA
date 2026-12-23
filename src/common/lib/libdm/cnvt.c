#ifndef SEG
cnvt(buf, base, val)
char	*buf;
int	base;
long	val;
{
	register char	*q, *p;
	char	tmp[14];

	p = buf;
	if (val < 0) {
		*p++ = '-';
		val = -val;
	}
	q = tmp;
	do {
		*q = val % base + '0';
		if (base == 16 && *q > '9')
			*q += 7;
		q++;
	} while ((val = val / base) != 0);
	do {
		*p++ = *--q;
	} while (q != tmp);
	return(p - buf);
}
#else
_cnvt(buf, base, val)
char	*buf;
int	base;
long	val;
{
	register char	*p, *s;
	unsigned long	u;
	char	tmp[14];
	char	*decimal();

	s = buf;
	if (base == -10) {
		base = 10;
		if (val < 0) {
			*s++ = '-';
			val = -val;
		}
	}
	p = tmp;
	u = val;
	switch (base) {
	case 8:
		do {
			*p++ = (u & 7) + '0';
		} while (u >>= 3);
		goto rev;
	case 16:
		do {
			*p = (u & 15) + '0';
			if (*p > '9')
				*p += 'a' - ':';
			p++;
		} while (u >>= 4);
	rev:
		do {
			*s++ = *--p;
		} while (p != tmp);
		return(s - buf);
	case 10:
		p = decimal(&tmp[9], val);
		do {
			*s++ = *p++;
		} while (p != &tmp[10]);
		return(s - buf);
	}
}
#endif
