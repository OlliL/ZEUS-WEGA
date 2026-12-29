swab(from, to, n)
register int	*from, *to;
register int	n;
{
	n = n / 2;
	while (--n >= 0) {
		*to++ = (*from << 8) + ((*from >> 8) & 0377);
		from++;
	}
}
