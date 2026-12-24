char srdwrwstr[] = "@[$]srdwr.c	Rev : 1.2 	06/14/84 21:01:36";

#include <sys/param.h>
#include <sys/signal.h>
#include <sys/sysinfo.h>
#include <sys/systm.h>
#include <sys/s.out.h>
#include <sys/dir.h>
#include <sys/state.h>
#include <sys/mmu.h>
#include <sys/user.h>
#include <sys/file.h>

/*
 * sread, swrite: a write to one file, then a read or a write of another one;
 * the count of f_smcnt puts the processes one after the other
 */
sread()
{
	register struct a {
		int	wfdes;
		caddr_t	wbuf;
		unsigned wcount;
		int	fdes;
		caddr_t	buf;
		unsigned count;
	} *uap;
	struct a args;
	struct file *fp;

	uap = (struct a *)u.u_ap;
	args = *uap;
	fp = getf(uap->fdes);
	if (fp == NULL)
		return;
	dvi();
	if (fp->f_smcnt++)
		sleep((caddr_t)&fp->f_smcnt, PRIBIO);
	evi();
	write();
	if (u.u_error) {
		dvi();
		fp->f_smcnt--;
		evi();
		return;
	}
	u.u_lastfp = fp;
	uap->wfdes = args.fdes;
	uap->wbuf = args.buf;
	uap->wcount = args.count;
	read();
}

swrite()
{
	register struct a {
		int	wfdes;
		caddr_t	wbuf;
		unsigned wcount;
		int	fdes;
		caddr_t	buf;
		unsigned count;
	} *uap;
	struct a args;
	struct file *fp;

	uap = (struct a *)u.u_ap;
	args = *uap;
	fp = getf(uap->fdes);
	if (fp == NULL)
		return;
	dvi();
	if (fp->f_smcnt++)
		sleep((caddr_t)&fp->f_smcnt, PRIBIO);
	evi();
	write();
	if (u.u_error) {
		dvi();
		fp->f_smcnt--;
		evi();
		return;
	}
	u.u_lastfp = fp;
	uap->wfdes = args.fdes;
	uap->wbuf = args.buf;
	uap->wcount = args.count;
	write();
}
