#include "dm.h"

write(fd, buf, n)
int	fd;
register char	*buf;
int	n;
{
	register int	ret;
	register struct file	*fp;

	if (fd < 0 || fd >= NFILE)
		return(-1);
	fp = &_openfile[fd];
	if ((fp->flag & 2) == 0)
		return(-1);
	switch (fp->out) {
	case TTYOUT:
		ret = _outtty(buf, n);
		break;
	case PDPOUT:
		ret = _outpdp(fd, buf, n);
		break;
	default:
		ret = -1;
		break;
	}
	return(ret);
	return(ret);	/* never reached: the jumps of the original need it */
}
