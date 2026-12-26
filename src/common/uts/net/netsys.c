/*
 * netsys.c: the system calls of the network, from NETSCID on. The program puts the arguments in its memory, as they stand in
 * the parameter list of C, and gives the address of the first one in r0 (nonsegmented) or rr0.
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
#include <sys/ioctl.h>
#include <sys/stat.h>

typedef	int	(*sy_call)();

int	nosys(), nulldev();
int	socket(), bind(), listen(), accept(), connect(), shutdown(), socketpair();
int	send(), sendto(), sendmsg(), recv(), recvfrom(), recvmsg();
int	setsockopt(), gtsopt(), gtsname(), getpeername();	/* gtsopt, gtsname: machine/names.h */
int	select();
int	sigaction(), sigprocmask(), sigpending(), sigsuspend();
int	nioctl(), wait3(), seteuid(), setegid();

/*
 * The arguments: i an int, l a long, p a pointer (2 bytes in a nonsegmented program, 4 here).
 */
struct	netent {
	sy_call	ne_call;
	char	*ne_args;
} netent[] = {
/* 128 */	socket,		"iii",
/* 129 */	bind,		"ipi",
/* 130 */	listen,		"ii",
/* 131 */	accept,		"ipp",
/* 132 */	connect,	"ipi",
/* 133 */	shutdown,	"ii",
/* 134 */	socketpair,	"iiip",
/* 135 */	send,		"ipii",
/* 136 */	sendto,		"ipiipi",
/* 137 */	sendmsg,	"ipi",
/* 138 */	recv,		"ipii",
/* 139 */	recvfrom,	"ipiipp",
/* 140 */	recvmsg,	"ipi",
/* 141 */	setsockopt,	"iiipi",
/* 142 */	gtsopt,		"iiipp",
/* 143 */	gtsname,	"ipp",
/* 144 */	getpeername,	"ipp",
/* 145 */	select,		"ipppp",
/* 146 */	sigaction,	"ipp",
/* 147 */	sigprocmask,	"ipp",
/* 148 */	sigpending,	"p",
/* 149 */	sigsuspend,	"p",
/* 150 */	nioctl,		"ilp",
/* 151 */	wait3,		"pip",
/* 152 */	seteuid,	"i",
/* 153 */	setegid,	"i",
};
#define	NNETENT	(sizeof(netent) / sizeof(netent[0]))

/*
 * Called by scfunc: fetches the arguments to u_narg and gives the function.
 */
sy_call
netfunc(reg, func)
register int *reg;
{
	register char *cp;
	register int *to, *from;
	register n;
	caddr_t adr;
	int uarg[10];

	func -= NETSCID;
	if (func >= NNETENT)
		return(nosys);
	n = 0;
	for (cp = netent[func].ne_args; *cp; cp++)
		n += *cp == 'l' || (*cp == 'p' && u.u_segmented) ? 4 : 2;
	if (u.u_segmented)
		adr = (caddr_t)(((long)reg[0] << 16) | (unsigned)reg[1]);
	else
		adr = (caddr_t)(long)(unsigned)reg[0];
	if (u.u_error = ncopyin(adr, (caddr_t)uarg, n))
		return(nulldev);
	from = uarg;
	to = u.u_narg;
	for (cp = netent[func].ne_args; *cp; cp++)
		switch (*cp) {
		case 'p':
			if (u.u_segmented == 0) {
				*to++ = 0;	/* ncopyin puts in the segment */
				*to++ = *from++;
				break;
			}
			*from &= 0x7f00;
		case 'l':
			*to++ = *from++;
		case 'i':
			*to++ = *from++;
		}
	return(netent[func].ne_call);
}

/*
 * ioctl with a command of 32 bits, which tells how much is to be copied; for all files.
 */
nioctl()
{
	register struct a {
		int	fdes;
		long	cmd;
		caddr_t	data;
	} *uap;
	register struct file *fp;
	register struct inode *ip;
	register n;
	long buf[64];
	long netuaddr();
	dev_t dev;

	uap = (struct a *)u.u_ap;
	if ((fp = getf(uap->fdes)) == NULL)
		return;
	u.u_r.r_val1 = 0;
	n = (int)(uap->cmd >> 16) & 0xff;
	switch ((int)uap->cmd) {
	case ('f'<<8)|1:		/* FIOCLEX */
		u.u_pofile[uap->fdes] |= EXCLOSE;
		return;
	case ('f'<<8)|2:		/* FIONCLEX */
		u.u_pofile[uap->fdes] &= ~EXCLOSE;
		return;
	case FIONBIO:
		if (u.u_error = ncopyin(uap->data, (caddr_t)buf, sizeof(int)))
			return;
		if (*(int *)buf)
			fp->f_flag |= FNBIO;
		else
			fp->f_flag &= ~FNBIO;
		if (fp->f_type == DTYPE_SOCKET)
			sonbio(fp->f_socket, *(int *)buf);
		return;
	}
	if (fp->f_type == DTYPE_SOCKET) {
		buf[0] = 0;
		if (uap->cmd & 0x80000000L) {
			if (u.u_error = ncopyin(uap->data, (caddr_t)buf, n))
				return;
		} else if (n)
			bzero((caddr_t)buf, n);
		else
			buf[0] = (long)uap->data;
		u.u_error = soo_ioctl(fp->f_socket, (int)uap->cmd, (caddr_t)buf);
		if (u.u_error == 0 && (uap->cmd & 0x40000000L))
			u.u_error = ncpyout((caddr_t)buf, uap->data, n);
		return;
	}
	ip = fp->f_inode;
	if ((ip->i_mode & IFMT) != IFCHR) {
		if ((int)uap->cmd != FIONREAD) {
			u.u_error = ENOTTY;
			return;
		}
		buf[0] = ip->i_size;
		if ((ip->i_mode & IFMT) != IFIFO)
			buf[0] -= fp->f_offset;
		u.u_error = ncpyout((caddr_t)buf, uap->data, sizeof(long));
		return;
	}
	dev = (dev_t)ip->i_rdev;
	if (uap->data)
		uap->data = (caddr_t)netuaddr(uap->data);
	(*cdevsw[major(dev)].d_ioctl)(minor(dev), (int)uap->cmd, uap->data, fp->f_flag);
}

/*
 * Whether a socket makes its program wait.
 */
sonbio(so, on)
struct socket *so;
int on;
{

	soo_ioctl(so, FIONBIO, (caddr_t)&on);
}

/*
 * fstat of a socket.
 */
sostat(ub)
struct stat *ub;
{
	struct stat ds;

	bzero((caddr_t)&ds, sizeof(ds));
	ds.st_mode = 0140666;			/* S_IFSOCK of 2.11BSD */
	if (copyout((caddr_t)&ds, (caddr_t)ub, sizeof(ds)))
		u.u_error = EFAULT;
}

/*
 * int wait3(status, options, rusage): as wait; with WNOHANG it does not sleep. rusage is not filled.
 */
#define	WNOHANG	1
extern int Nproc;

wait3()
{
	register struct a {
		int	*status;
		int	options;
		caddr_t	rusage;
	} *uap;
	register struct proc *p;
	register f;
	int st;

	uap = (struct a *)u.u_ap;
	for (;;) {
		f = 0;
		for (p = &proc[0]; p < &proc[Nproc]; p++)
			if (p->p_ppid == u.u_procp->p_pid && p->p_stat) {
				f++;
				if (p->p_stat == SZOMB) {
					freeproc(p, 1);
					st = u.u_r.r_val2;
					if (uap->status)
						u.u_error = ncpyout((caddr_t)&st, (caddr_t)uap->status, sizeof(st));
					return;
				}
			}
		if (f == 0) {
			u.u_error = ECHILD;
			return;
		}
		if (uap->options & WNOHANG) {
			u.u_r.r_val1 = 0;
			return;
		}
		sleep((caddr_t)u.u_procp, PWAIT);
	}
}

/*
 * Only the effective id: back to the real one, or everything for the super user.
 */
seteuid()
{
	register uid;

	uid = *(int *)u.u_ap;
	if ((unsigned)uid >= MAXUID)
		u.u_error = EINVAL;
	else if (uid == u.u_ruid || uid == u.u_uid || suser())
		u.u_uid = uid;
}

setegid()
{
	register gid;

	gid = *(int *)u.u_ap;
	if ((unsigned)gid >= MAXUID)
		u.u_error = EINVAL;
	else if (gid == u.u_rgid || gid == u.u_gid || suser())
		u.u_gid = gid;
}
