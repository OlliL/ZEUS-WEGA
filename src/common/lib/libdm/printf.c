#ifndef SEG
/*
 * a long argument needs an even register pair
 */
align(np, app, stkap)
int	*np;
int	**app;
int	*stkap;
{
	int	tmp;

	if (*np == 0 || *np == 2) {
		*np += 1;
		*app += 1;
	}
	else if (*np == 4) {
		*np += 2;
		*app = stkap;
		return;
	}
	tmp = **app;
	**app = (*app)[1];
	(*app)[1] = tmp;
}

union lw {
	long	l;
	int	w[2];
};

printf(fmt, a1, a2, a3, a4, a5, args)
register unsigned char	*fmt;
{
	int	*ap;
	register int	c, fmtlen, len;
	int	nreg;
	int	width, prec, base;
	union lw	val;
	char	*str;
	char	buf[26];
	int	regs[5];

	regs[0] = a1;
	regs[1] = a2;
	regs[2] = a3;
	regs[3] = a4;
	regs[4] = a5;
	ap = regs;
	nreg = 0;
	fmtlen = length(fmt);
	while (fmtlen--) {
		if ((c = *fmt++) != '%') {
			putchar(c);
			continue;
		}
		if (fmtlen == 0)
			break;
		fmtlen--;
		c = *fmt++;
		prec = 0;
		width = 0;
		if (c < 'a') {
			if (c == '*') {
				width = *ap++;
				if (++nreg == 5)
					ap = &args;
			}
			else {
				len = atoi(--fmt, ++fmtlen, &width);
				fmt += len;
				fmtlen -= len;
			}
			if (fmtlen == 0)
				break;
			if (*fmt == '.') {
				fmt++;
				fmtlen--;
				if (fmtlen == 0)
					break;
				if (*fmt == '*') {
					prec = *ap++;
					len = 1;
					if (++nreg == 5)
						ap = &args;
				}
				else
					len = atoi(fmt, fmtlen, &prec);
				fmtlen -= len;
				fmt += len;
			}
			if (fmtlen == 0)
				break;
			fmtlen--;
			c = *fmt++;
		}
		base = 10;
		switch (c) {
		case 'o':
			base = 8;
			goto uns;
		case 'x':
			base = 16;
			goto uns;
		case 'u':
		uns:
			val.l = *ap++;
			val.w[0] = 0;
			if (++nreg == 5)
				ap = &args;
			goto conv;
		case 'D':
			if (nreg < 5)
				align(&nreg, &ap, &args);
			val.l = *(long *)ap;
			ap += 2;
			nreg += 2;
			if (nreg == 5)
				ap = &args;
			goto conv;
		case 'd':
			val.l = *ap++;
			if (++nreg == 5)
				ap = &args;
		conv:
			str = buf;
			len = cnvt(str, base, val.l);
			break;
		case 's':
			str = (char *)*ap++;
			len = length(str);
			if (++nreg == 5)
				ap = &args;
			break;
		case 'c':
			len = 1;
			str = (char *)ap++;
			str++;
			if (++nreg == 5)
				ap = &args;
			break;
		default:
			putchar(c);
			continue;
		}
		if (prec && len > prec)
			len = prec;
		while (len < width) {
			width--;
			putchar(' ');
		}
		while (len--)
			putchar(*str++);
	}
}
#else
/*
 * the first arguments in registers, 1 and 3 of the 5 words behind the format are used
 */
printf(fmt, a1, a2, a3, a4, args)
char	*fmt;
{
	struct { int r0, r1, r2, r3; } regs;

	regs.r0 = a1;
	regs.r1 = a2;
	regs.r2 = a3;
	regs.r3 = a4;
	_doprnt(fmt, &regs, &args, 1, 1);
}

fprintf(fd, fmt, a1, a2, args)
int	fd;
char	*fmt;
{
	struct { int r0, r1; } regs;

	regs.r0 = a1;
	regs.r1 = a2;
	_doprnt(fmt, &regs, &args, 3, fd);
}
#endif
