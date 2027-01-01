/*
 * atol, printf and gets of the boot program (ZEUS 3.21)
 */
char	miscwstr[] = "@[$]misc.c		Rev : 4.2	06/28/84 17:43:26";

long
atol(s)
register char *s;
{
	long n;
	register sign;
 
	for (n = 0, sign = 0; ; s++) {
		switch(*s) {
		case '\t':
		case ' ':
		continue;
 
		case '-':
			sign++;
		case '+':
			s++;
		}
		break;
	}
 
	for ( ; *s >= '0' && *s <= '9'; s++)
		n = 10 * n + *s - '0';
	if (sign)
		return(0-n);
	return(n);
}

atoi(s)
register char *s;
{
	return(atol(s));
}

ltol3(cp, lp, n)
register unsigned char *cp;
long *lp;
register n;
{
	register unsigned char *b;

	b = (unsigned char *)lp;
	while (n--) {
		b++;
		*cp++ = *b++;
		*cp++ = *b++;
		*cp++ = *b++;
	}
}

l3tol(lp, cp, n)
long *lp;
register unsigned char *cp;
register n;
{
	register unsigned char *a;

	a = (unsigned char *)lp;
	while (n--) {
		*a++ = 0;
		*a++ = *cp++;
		*a++ = *cp++;
		*a++ = *cp++;
	}
}

long
lswap(l)
long l;
{
	return(l << 16 | l >> 16 & 0xffffL);
}

printfv(fmt, x1)
register char *fmt;
register unsigned *x1;
{
	register c;
	register unsigned int *adx;
	register char *s;

	adx = x1;
loop:
	while((c = *fmt++) != '%') {
		if(c == '\0')
			return;
		putchar(c);
	}
	c = *fmt++;
	if(c == 'd' || c == 'u' || c == 'o' || c == 'x')
		printn((long)*adx, c=='o'? 8: (c=='x'? 16:10));
	else if(c == 's') {
		s = (char *)*adx;
		while(c = *s++)
			putchar(c);
	} else if (c == 'D' || c == 'X' ) {
		while (adx - x1 < 5) {
			if ((adx - x1) % 2 == 0) {
				adx++;
				continue;
			}
			printn(lswap(*(long *)adx), c=='D' ? 10 : 16);
			goto end;
		}
		printn(*(long *)adx, c=='D' ? 10 : 16);
end:
		adx += (sizeof(long) / sizeof(int)) - 1;
	}
	adx++;
	goto loop;
}

printn(n, b)
long n;
{
	register long a;

	if (n<0) {	
		putchar('-');
		n = -n;
	}
	if(a = n/b)
		printn(a, b);
	putchar("0123456789ABCDEF"[(int)(n%b)]);
}

char *
gets(buf, n)
char *buf;
int n;
{
	register char *lp;
	register c;

	lp = buf;
	for (;;) {
		c = getchar() & 0177;
		if (c >= 'A' && c <= 'Z')
			c -= 'A' - 'a';
		if (lp != buf && *(lp - 1) == '\\') {
			lp--;
			if (c >= 'a' && c <= 'z')
				c += 'A' - 'a';
			switch (c) {
			case '(':
				c = '{';
				break;
			case ')':
				c = '}';
				break;
			case '!':
				c = '|';
				break;
			case '^':
				c = '~';
				break;
			case '\'':
				c = '`';
				break;
			}
		}
		switch (c) {
		case '\n':
		case '\r':
			*lp++ = '\0';
			return(buf);
		case '\b':
			putchar(' ');
			putchar('\b');
		case '#':
			lp--;
			if (lp < buf)
				lp = buf;
			continue;
		case '@':
		case 030:
			lp = buf;
			putchar('\n');
			continue;
		default:
			if (lp < &buf[n-1])
				*lp++ = c;
		}
	}
}
