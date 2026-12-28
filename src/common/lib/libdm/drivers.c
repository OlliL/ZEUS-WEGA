#include "dm.h"

long	_pdprtn();

static int	cnt = 0;
static char	line[80] = { 0 };
static char	*next = line;
static char	*last = line;

char _decode(port)
int	port;
{
	char	lo, hi;
	int	val;

	hi = _inchar(port);
	lo = _inchar(port);
	val = ((hi - '0') << 4) + lo - '0';
	return((char)val);
}

_intty(fd, buf, n)
register int	fd;
register int	n;
register char	*buf;
{
	register int	i;

	if (next >= last) {
		cnt = _inline(TTYIN, line, 80);
		next = line;
		last = next + cnt;
	}
	for (i = 0; n--; i++) {
		if (cnt-- == 0)
			break;
		if (*next == '\r')
			*next = '\n';
		*buf++ = *next++;
	}
	return(i);
}

_inpdp(fd, buf, n)
register int	fd;
register int	n;
register char	*buf;
{
	register int	i, cnt;

	_pdpreq("0", _mkstr("   ", (long)fd), _mkstr("   ", (long)n), (char *)0);
	cnt = _pdprtn();
	for (i = 0; i < cnt; i++)
		*buf++ = _decode(PDPIN);
	return(cnt);
}

_outpdp(fd, buf, n)
register int	fd;
register int	n;
register char	*buf;
{
	_pdpreq("1", _mkstr("   ", (long)fd), _mkstr("   ", (long)n), (char *)0);
	while (n--)
		_pdpsend(*buf++);
	return((int)_pdprtn());
}

_outtty(buf, n)
register char	*buf;
register int	n;
{
	register int	i;

	for (i = n; i--; buf++) {
		if (*buf != '\t') {
			_update(*buf);
			_outchar(TTYOUT, *buf);
		}
		else
			_outtab();
	}
	return(n);
}
