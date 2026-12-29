#include "dm.h"

char	*_mkstr();
long	_pdprtn();

_opencreat(cmd, name, mode)
char	*cmd, *name;
int	mode;
{
	register int	fd;
	register struct file	*fp;

	_pdpreq(cmd, name, _mkstr("   ", (long)mode), (char *)0);
	fd = _pdprtn();
	if (fd < 3 || fd >= NFILE)
		return(-1);
	fp = &_openfile[fd];
	fp->in = PDPIN;
	fp->out = PDPOUT;
	fp->flag = (*cmd == *"2") ? mode + 1 : 2;
	return(fd);
}

open(name, mode)
char	*name;
int	mode;
{
	return(_opencreat("2", name, mode));
}

creat(name, mode)
char	*name;
int	mode;
{
	return(_opencreat("3", name, mode));
}
