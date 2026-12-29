union word {
	int	w;
	char	b[2];
};

struct pair {
	char	hi, lo;
};

struct segt {
	int	s_fill[2];
	int	s_1, s_2, s_3, s_4;
};

swap(x)
struct pair	x;
{
	union word	y;
	register union word	*p;

	p = &y;
	p->b[0] = x.lo;
	p->b[1] = x.hi;
	return(p->w);
}

longswap(lp)
long	*lp;
{
	register int	*p;

	p = (int *)lp;
	if (*p)
		*p = swap(*p);
	p++;
	if (*p)
		*p = swap(*p);
}

swapsegt(sp)
struct segt	*sp;
{
	register struct segt	*p;

	p = sp;
	if (p->s_1)
		p->s_1 = swap(p->s_1);
	if (p->s_2)
		p->s_2 = swap(p->s_2);
	if (p->s_3)
		p->s_3 = swap(p->s_3);
	if (p->s_4)
		p->s_4 = swap(p->s_4);
}
