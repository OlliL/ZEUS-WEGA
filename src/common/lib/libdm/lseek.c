#include "dm.h"

char	*_mkstr();
long	_pdprtn();

long lseek(fd, off, whence)
int	fd;
long	off;
int	whence;
{
	_pdpreq("5", _mkstr("   ", (long)fd), _mkstr("          ", off), _mkstr("   ", (long)whence), (char *)0);
	return(_pdprtn());
}
