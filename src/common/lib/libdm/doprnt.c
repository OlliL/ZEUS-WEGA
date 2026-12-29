union lw {
	long	l;
	unsigned w[2];
};

/*
 * a long argument needs an even register pair
 */
align(np, app, stkap)
int *np;
int **app;
int *stkap;
{
	int tmp;

	if (*np == 0 || *np == 2) {
		*np += 1;
		*app += 1;
	} else if (*np == 4) {
		*np += 2;
		*app = stkap;
		return;
	}
	tmp = **app;
	**app = (*app)[1];
	(*app)[1] = tmp;
}

_doprnt(fmt, argp, stkap, nreg, fd)
register unsigned char *fmt;
int *argp;
int *stkap;
int nreg;
int fd;
{
	int *ap;
	register c, fmtlen, len;
	int width, prec, base;
	union lw val;
	char *str;
	char buf[26];
	int left, pad;
	char zero, fill;
	int conv;

	ap = argp;
	fmtlen = length(fmt);
	while (fmtlen--) {
		if ((c = *fmt++) != '%') {
			putc(c, fd);
			continue;
		}
		if (fmtlen == 0)
			break;
		fmtlen--;
		c = *fmt++;
		prec = 0;
		width = 0;
		fill = ' ';
		left = 0;
		zero = 0;
		if (c == '-') {
			left++;
			if (fmtlen-- == 0)
				break;
			c = *fmt++;
		}
		if (c < 'a') {
			if (c == '*') {
				width = *ap++;
				if (++nreg == 5)
					ap = stkap;
			} else {
				if (c == '0')
					fill = '0';
				len = atoip(--fmt, ++fmtlen, &width);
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
						ap = stkap;
				} else
					len = atoip(fmt, fmtlen, &prec);
				if (len > 0)
					zero++;
				fmtlen -= len;
				fmt += len;
			}
			if (fmtlen == 0)
				break;
			fmtlen--;
			c = *fmt++;
		}
		conv = c;
		switch (c) {
		case 'o':
			base = 8;
			goto uns;
		case 'x':
			base = 16;
			goto uns;
		case 'u':
			base = 10;
		uns:
			val.l = *ap++;
			val.w[0] = 0;
			if (++nreg == 5)
				ap = stkap;
			goto conv_int;
		case 'O':
			base = 8;
			goto lng;
		case 'X':
			base = 16;
			goto lng;
		case 'U':
			base = 10;
			goto lng;
		case 'D':
			base = -10;
			goto lng;
		case 'l':
			if (fmtlen == 0)
				goto fin;
			fmtlen--;
			if ((c = *fmt++) == 'o')
				base = 8;
			else if (c == 'x')
				base = 16;
			else if (c == 'd')
				base = -10;
			else if (c == 'u')
				base = 10;
			else {
				putc('l', fd);
				putc(c, fd);
				goto fin;
			}
		lng:
			if (nreg < 5)
				align(&nreg, &ap, stkap);
			val.l = *(long *)ap;
			ap += 2;
			nreg += 2;
			if (nreg == 5)
				ap = stkap;
			goto conv_int;
		case 'd':
			base = -10;
			val.l = *ap++;
			if (++nreg == 5)
				ap = stkap;
		conv_int:
			str = buf;
			len = _cnvt(str, base, val.l);
			break;
		case 's':
			fill = ' ';
			zero = 0;
			if (nreg < 5)
				align(&nreg, &ap, stkap);
			str = *(char **)ap;
			ap += 2;
			len = length(str);
			nreg += 2;
			if (nreg == 5)
				ap = stkap;
			break;
		case 'c':
			fill = ' ';
			zero = 0;
			len = 1;
			str = (char *)ap++;
			str++;
			if (++nreg == 5)
				ap = stkap;
			break;
		default:
			putc(c, fd);
			continue;
		}
	fin:
		if (prec && conv == 's' && len > prec)
			len = prec;
		if (zero)
			if (len + 1 < width)
				pad = width - len - 1;
			else
				pad = 0;
		else if (len < width)
			pad = width - len;
		else
			pad = 0;
		if (!left)
			while (pad--)
				putc(fill, fd);
		if (zero)
			putc('0', fd);
		while (len--)
			putc(*str++, fd);
		if (left)
			while (pad--)
				putc(fill, fd);
	}
}

atoip(str, len, result)
register char *str;
int len;
int *result;
{
	register left, n;
	int neg;
	char c;

	neg = 0;
	left = len;
	if (len && *str == '-') {
		len--;
		str++;
		neg = 1;
	}
	n = 0;
	while (left) {
		if ((c = *str++) < '0' || c > '9')
			break;
		n = n*10 + (c - '0');
		left--;
	}
	*result = neg ? -n : n;
	return(len - left);
}
