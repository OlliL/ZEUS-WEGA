int	swap_flg;

int	magics[10] = {
	0,
	0xE707, 0xE711, 0xE705,
	0xE607, 0xE611, 0xE605,
	0xE507, 0xE511, 0xE505,
};

goodmagic(magic)
int	magic;
{
	register int	i;

	swap_flg = 0;
	do {
		magics[0] = magic;
		i = 10;
		while (magic != magics[--i])
			;
		if (i != 0)
			break;
		magic = swap(magic);
	} while (swap_flg++ == 0);
	if (i == 0)
		swap_flg = 0;
	return(i);
}
