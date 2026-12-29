length(p)
register char	*p;
{
	register int	n;

	for (n = 0; *p++ != 0; )
		if (++n > 256)
			break;
	return(n);
}
