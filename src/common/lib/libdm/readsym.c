struct entry {
	long	e_val;
	char	e_type;
	char	e_fill;
	char	e_name[8];
};

readsym(ep, fp)
struct entry	*ep;
int	*fp;
{
	char	len;
	register int	n;

	if (fread(ep, sizeof(struct entry), 1, fp) != 1)
		return(-1);
	if (!(ep->e_name[0] & 0200))
		return(0);
	len = (ep->e_name[0] & 0177) - 8;
	n = (len + 13) / 14;
	ep++;
	if (n != fread(ep, sizeof(struct entry), n, fp))
		n = -1;
	return(n);
}
