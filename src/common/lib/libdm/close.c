#include "dm.h"

char	*_mkstr();
long	_pdprtn();

close(fd)
register int	fd;
{
	register struct file	*fp;
	register int	ret;

	fp = &_openfile[fd];
	if (fd < 3 || fd >= NFILE)
		return(-1);
	_pdpreq("4", _mkstr("   ", (long)fd), (char *)0);
	ret = _pdprtn();
	if (ret == 0) {
		fp->in = -1;
		fp->out = -1;
		fp->flag = 0;
	}
	return(ret);
}
