struct sym {
	char	*s_name;
	long	s_val;
	char	s_type;
};

symscan(sp, fp)
struct sym	*sp;
int	*fp;
{
	register int	i;
	register char	*p, *q;
	struct {
		long	e_val;
		char	e_type;
		char	e_fill;
		char	e_name[136];	/* a long name goes on in the entries behind */
	} e;
	char	len;
	int	n;

	sp->s_type = 0;
	i = 0;
	p = sp->s_name;
	while (*p++)
		i++;
	if (i <= 8) {
		do {
			if ((i = readsym(&e, fp)) == 0) {
				e.e_name[8] = 0;
				p = e.e_name;
				q = sp->s_name;
				while (*q) {
					if (*q != *p)
						break;
					q++;
					p++;
				}
				if (*p == *q)
					break;
			}
		} while (i >= 0);
	}
	else {
		len = i + 1;
		n = (len + 5) / 14;
		len |= 0200;
		do {
			if ((i = readsym(&e, fp)) == n && e.e_name[0] == len) {
				p = sp->s_name;
				q = &e.e_name[1];
				while (*p && *p == *q) {
					p++;
					q++;
				}
				if (*p == 0)	/* the length is the same */
					break;
			}
		} while (i >= 0);
	}
	if (i >= 0) {
		sp->s_val = e.e_val;
		sp->s_type = e.e_type;
	}
}
