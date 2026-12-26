/*
 * netsub.c: what the network finds in 2.11BSD in sys/sys_net.c, sys/kern_subr.c and in assembler, for this kernel.
 */
#define	NETSUB
#include "param.h"
#include "user.h"
#include "file.h"
#include "mbuf.h"
#include "uio.h"
#include "socket.h"
#include "socketvar.h"
#include "protosw.h"
#include "domain.h"
#include "errno.h"
#include "ioctl.h"
#include "time.h"

int	hz = HZ;
struct	timeval time;		/* the time as 2.11BSD has it: nettvset() */
int	netoff = 1;

/*
 * Before the first process.
 */
netstart()
{
	register int s;

	mbinit();
	slattach();
	loattach();
	s = splimp();
	ifinit();
	domaininit();			/* must follow interfaces */
	raw_init();			/* in BSD from the table of the UNIX domain, which we do not have */
	splx(s);
	netoff = 0;
}

/*
 * copyin and copyout with an error number. A pointer without a segment, out of a structure of a nonsegmented program, gets
 * it here; so NULL stays NULL until something is copied.
 */
long
netuaddr(p)
	caddr_t p;
{
	register long a = (long)p;

	if (u.u_segmented == 0 && (a & 0x7f000000L) == 0)
		a |= (long)(unsigned)nsseg((int)a) << 16;
	return (a & 0x7f00ffffL);
}

ncopyin(from, to, n)
	caddr_t from, to;
	u_int n;
{

	if (n == 0)
		return (0);
	return (KCOPYIN((caddr_t)netuaddr(from), to, n) ? EFAULT : 0);
}

ncpyout(from, to, n)
	caddr_t from, to;
	u_int n;
{

	if (n == 0)
		return (0);
	return (KCOPYOUT(from, (caddr_t)netuaddr(to), n) ? EFAULT : 0);
}

netcopyout(m, to, len)
	struct mbuf *m;
	char *to;
	int *len;
{

	if (*len > m->m_len)
		*len = m->m_len;
	return (ncpyout(mtod(m, caddr_t), to, *len));
}

/*
 * The program is always the other side.
 */
uiomove(cp, n, uio)
	register caddr_t cp;
	u_int n;
	register struct uio *uio;
{
	register struct iovec *iov;
	register u_int cnt;
	register int error;

	while (n > 0 && uio->uio_resid) {
		iov = uio->uio_iov;
		cnt = iov->iov_len;
		if (cnt == 0) {
			uio->uio_iov++;
			uio->uio_iovcnt--;
			continue;
		}
		if (cnt > n)
			cnt = n;
		if (uio->uio_rw == UIO_READ)
			error = ncpyout(cp, iov->iov_base, cnt);
		else
			error = ncopyin(iov->iov_base, cp, cnt);
		if (error)
			return (error);
		iov->iov_base += cnt;
		iov->iov_len -= cnt;
		uio->uio_resid -= cnt;
		uio->uio_offset += cnt;
		cp += cnt;
		n -= cnt;
	}
	return (0);
}

/*
 * read and write of a socket (sys2.c): as soo_rw() of 2.11BSD
 */
sordwr(fp, base, count, mode)
	struct file *fp;
	caddr_t base;
	u_int count;
	int mode;
{
	struct uio auio;
	struct iovec aiov;

	aiov.iov_base = base;
	aiov.iov_len = count;
	auio.uio_iov = &aiov;
	auio.uio_iovcnt = 1;
	auio.uio_offset = 0;
	auio.uio_resid = count;
	auio.uio_segflg = UIO_USERSPACE;
	auio.uio_rw = mode == FREAD ? UIO_READ : UIO_WRITE;
	if (setjmp(&u.u_qsave)) {
		if (auio.uio_resid == count)
			u.u_error = EINTR;
	} else if (mode == FREAD)
		u.u_error = SORECEIVE(fp->f_socket, (struct mbuf **)0, &auio, 0, (struct mbuf **)0);
	else
		u.u_error = SOSEND(fp->f_socket, (struct mbuf *)0, &auio, 0, (struct mbuf *)0);
	u.u_r.r_val1 = count - auio.uio_resid;
}

/*
 * The queues of the network: the first two members of an element are pointers to the next and to the one before.
 */
struct	netq {
	struct	netq *nq_next, *nq_prev;
};

insque(e, q)
	register struct netq *e, *q;
{

	e->nq_next = q->nq_next;
	e->nq_prev = q;
	q->nq_next->nq_prev = e;
	q->nq_next = e;
}

remque(e)
	register struct netq *e;
{

	e->nq_prev->nq_next = e->nq_next;
	e->nq_next->nq_prev = e->nq_prev;
}

bcmp(a, b, n)
	register char *a, *b;
	register u_int n;
{

	for (; n; n--)
		if (*a++ != *b++)
			return (n);
	return (0);
}
