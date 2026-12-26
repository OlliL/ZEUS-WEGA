/*
 * select.c: waiting for several files, after sys_generic.c of 2.11BSD. selwakeup and selrun are in ../sys/slp.c.
 */

#include <sys/param.h>
#include <sys/signal.h>
#include <sys/state.h>
#include <sys/sysinfo.h>
#include <sys/systm.h>
#include <sys/dir.h>
#include <sys/mmu.h>
#include <sys/s.out.h>
#include <sys/file.h>
#include <sys/inode.h>
#include <sys/conf.h>
#include <sys/proc.h>
#include <sys/user.h>

#define	PSEL		26		/* a signal ends it */
#define	NFDSET		64		/* files in a set */
#define	NFDBITS		32

typedef	long	fd_mask;

extern int	selwait, nselcoll;
int	selrun();
static int	npipsel;		/* somebody waits for a pipe */

/*
 * int select(nd, in, ou, ex, tv)
 */
select()
{
	register struct a {
		int	nd;
		fd_mask	*set[3];
		struct {
			long	tv_sec;
			long	tv_usec;
		} *tv;
	} *uap;
	register struct proc *p;
	register i;
	fd_mask ibits[3][NFDSET/NFDBITS], obits[3][NFDSET/NFDBITS];
	struct {
		long	tv_sec;
		long	tv_usec;
	} atv;
	time_t end, left;
	int s, ni, ncoll, found;

	uap = (struct a *)u.u_ap;
	p = u.u_procp;
	if (uap->nd < 0 || uap->nd > NFDSET) {
		u.u_error = EINVAL;
		return;
	}
	ni = (uap->nd + NFDBITS-1) / NFDBITS * sizeof(fd_mask);
	if (uap->nd > NOFILE)
		uap->nd = NOFILE;
	for (i = 0; i < 3; i++) {
		ibits[i][0] = ibits[i][1] = 0;
		obits[i][0] = obits[i][1] = 0;
		if (uap->set[i] && (u.u_error = ncopyin((caddr_t)uap->set[i], (caddr_t)ibits[i], ni)))
			return;
	}
	if (uap->tv) {
		if (u.u_error = ncopyin((caddr_t)uap->tv, (caddr_t)&atv, sizeof(atv)))
			return;
		if (atv.tv_sec < 0 || atv.tv_usec < 0 || atv.tv_usec >= 1000000L) {
			u.u_error = EINVAL;
			return;
		}
		if (atv.tv_sec > 10000000L)
			atv.tv_sec = 10000000L;
		end = lifetime + atv.tv_sec * HZ + (atv.tv_usec + 16666L) / 16667L;
	}
retry:
	s = dvi();
	ncoll = nselcoll;
	p->p_flag |= P_SELECT;
	rvi(s);
	found = selscan(ibits, obits, uap->nd);
	if (u.u_error || found)
		goto done;
	s = dvi();
	left = 1;
	if (uap->tv && (left = end - lifetime) <= 0) {
		rvi(s);
		goto done;
	}
	if ((p->p_flag & P_SELECT) == 0 || nselcoll != ncoll) {
		rvi(s);
		goto retry;		/* something has happened during the scan */
	}
	p->p_flag &= ~P_SELECT;
	if (save(u.u_qsav)) {
		setscr();
		if (uap->tv)
			untimeout(selrun, (caddr_t)p);
		u.u_error = EINTR;
		return;
	}
	if (uap->tv)
		timeout(selrun, (caddr_t)p, left > 30000L ? 30000 : (int)left);
	sleep((caddr_t)&selwait, PSEL);
	if (uap->tv)
		untimeout(selrun, (caddr_t)p);
	rvi(s);
	goto retry;
done:
	s = dvi();
	p->p_flag &= ~P_SELECT;
	rvi(s);
	if (u.u_error)
		return;
	for (i = 0; i < 3; i++)
		if (uap->set[i] && (u.u_error = ncpyout((caddr_t)obits[i], (caddr_t)uap->set[i], ni)))
			return;
	u.u_r.r_val1 = found;
}

/*
 * How many of the files are ready; their bits in obits.
 */
selscan(ibits, obits, nd)
fd_mask ibits[3][NFDSET/NFDBITS], obits[3][NFDSET/NFDBITS];
{
	register i, which;
	register struct file *fp;
	register fd_mask bit;
	int n;
	static int flag[3] = { FREAD, FWRITE, 0 };

	n = 0;
	for (which = 0; which < 3; which++)
		for (i = 0; i < nd; i++) {
			bit = 1L << (i % NFDBITS);
			if ((ibits[which][i/NFDBITS] & bit) == 0)
				continue;
			if ((fp = getf(i)) == NULL)
				return(0);		/* EBADF */
			if (selfile(fp, flag[which])) {
				obits[which][i/NFDBITS] |= bit;
				n++;
			}
		}
	return(n);
}

selfile(fp, rw)
register struct file *fp;
{
	register struct inode *ip;
	dev_t dev;

	if (fp->f_type == DTYPE_SOCKET)
		return(soo_select(fp->f_socket, rw));
	ip = fp->f_inode;
	switch (ip->i_mode & IFMT) {
	case IFCHR:
		dev = (dev_t)ip->i_rdev;
		return((*cdevsw[major(dev)].d_select)(dev, rw));
	case IFIFO:
		return(pipsel(ip, rw));
	}
	return(rw != 0);
}

/*
 * A device without a function of its own is always ready, but never has anything urgent.
 */
seltrue(dev, rw)
dev_t dev;
{

	return(rw != 0);
}

/*
 * Pipes: the flags of a waiting reader or writer make the other side call pipwake.
 */
pipsel(ip, rw)
register struct inode *ip;
{

	switch (rw) {
	case FREAD:
		if (ip->i_size || ip->i_fwcnt == 0)
			return(1);
		ip->i_fflag |= IFIR;
		npipsel++;
		break;
	case FWRITE:
		if (ip->i_size < PIPSIZ || ip->i_frcnt == 0)
			return(1);
		ip->i_fflag |= IFIW;
		npipsel++;
	}
	return(0);
}

pipwake()
{

	if (npipsel) {
		npipsel = 0;
		selwakeup((struct proc *)NULL, 1L);
	}
}
