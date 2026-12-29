#include "dm.h"

char	_error[] = "pdpsend: fatal synchronization error\n";

char *_mkstr(s, val)
register char	*s;
register long	val;
{
	register char	*p;

	p = s;
	while (*p++)
		;
	p--;
	while (s <= --p) {
		*p = val % 10 + '0';
		val = val / 10;
	}
	return(s);
}

_pdpsend(c)
char	c;
{
	char	r;
	char	*p;

	_outchar(PDPOUT, c);
	r = _inchar(PDPIN);
	if ((c & 0177) != r) {
		_outchar(PDPOUT, 0177);
		for (p = _error; *p; )
			_outchar(TTYOUT, *p++);
		exit();
	}
	if (c == 0)
		return(0);
	return(1);
}

long _pdprtn()
{
	long	val;
	int	c;

	val = 0;
	if (_inchar(PDPIN) != '*')
		return(-1L);
	while ((c = _inchar(PDPIN)) > 0) {
		val = val * 10;
		val = val + (c - '0');
	}
	if (_inchar(PDPIN) != '*')
		return(-1L);
	return(val);
}

#ifndef SEG
#define NREG	6
_pdpreq(a1, a2, a3, a4, a5, a6, args)
char	*a1, *a2, *a3, *a4, *a5, *a6;
#else
#define NREG	3
_pdpreq(a1, a2, a3, args)
char	*a1, *a2, *a3;
#endif
char	*args;
{
#ifndef SEG
	char	*regs[NREG];
#endif
	register char	**pp;
	register char	*p;
#ifdef SEG
	struct { char *r0, *r1, *r2; } regs;
#endif
	register int	i;
#ifndef SEG
	int	n;
#endif

	i = 0;
#ifndef SEG
	regs[0] = a1;
	regs[1] = a2;
	regs[2] = a3;
	regs[3] = a4;
	regs[4] = a5;
	regs[5] = a6;
#else
	regs.r0 = a1;
	regs.r1 = a2;
	regs.r2 = a3;
#endif
	_pdpsend('*');
#ifndef SEG
	pp = regs;
#else
	pp = &regs;
#endif
	while (p = *pp++) {
		while (_pdpsend(*p++))
			;
		if (++i == NREG)
			pp = &args;
	}
	_pdpsend('*');
}
