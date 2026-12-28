atoi(p, n, ip)
register char	*p;
int	n;
int	*ip;
{
	register int	cnt, val;
	int	neg;
	char	c;

	neg = 0;
	cnt = n;
	if (cnt && *p == '-') {
		cnt--;
		p++;
		neg = 1;
	}
	val = 0;
	while (cnt) {
		if ((c = *p++) < '0' || c > '9')
			break;
		val = val * 10 + (c - '0');
		cnt--;
	}
	*ip = neg ? -val : val;
	return(n - cnt);
}
