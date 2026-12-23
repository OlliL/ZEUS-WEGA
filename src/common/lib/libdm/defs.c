#include "dm.h"

struct file	_openfile[NFILE] = {
	{ TTYIN, -1, 1 },
	{ -1, TTYOUT, 2 },
	{ -1, TTYOUT, 2 },
};

int	errno;

#ifndef SEG
mush()
{
	int	i;

	i = 0;
}
#endif
