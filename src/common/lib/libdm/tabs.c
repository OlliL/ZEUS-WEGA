#include "dm.h"

static int	col = 0;

_update(c)
char	c;
{
	switch (c) {
	case '\n':
	case '\r':
		col = 0;
		break;
	case '\b':
		col--;
		break;
	default:
		col++;
	}
}

_tabstop(n)
int	n;
{
	if (col % 8 == 0)
		return(1);
	return(0);
}

_outtab()
{
	do {
		_outchar(TTYOUT, ' ');
		col++;
	} while (!_tabstop(col));
}
