#include "dm.h"

read(fd, buf, n)
register int	fd;
register int	n;
register char	*buf;
{
	register int	ret;
	register struct file	*fp;

	if (fd < 0 || fd >= NFILE)
		return(-1);
	fp = &_openfile[fd];
	if ((fp->flag & 1) == 0)
		return(-1);
	switch (fp->in) {
	case TTYIN:
		ret = _intty(fd, buf, n);
		break;
	case PDPIN:
		ret = _inpdp(fd, buf, n);
		break;
	default:
		ret = -1;
		break;
	}
	return(ret);
	return(ret);	/* never reached: the jumps of the original need it */
}
