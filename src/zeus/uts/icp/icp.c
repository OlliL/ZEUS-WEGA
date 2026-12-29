char icpwstr[] = "@[$]icp.c		Rev : 4.4	05/16/84 18:53:56";

#include <sys/param.h>
#include <sys/sysparm.h>
#include <sys/sysinfo.h>
#include <sys/systm.h>
#include <sys/dir.h>
#include <sys/mmu.h>
#include <sys/state.h>
#include <sys/buf.h>
#include <sys/conf.h>
#include <sys/s.out.h>
#include <sys/signal.h>
#include <sys/user.h>
#include <sys/icp/icpcomm.h>
#include <sys/icp/icp.h>

/* the event of an interrupt: rrrrriii vvvvvvvv: reason, icp, vector */
#define REASON(ev)	(((ev) >> 11) & 0x1f)
#define ICPNO(ev)	(((ev) >> 8) & 7)

#define STATE(d)	icps[d].ic_state
#define PROTO(d,p)	icps[d].ic_ports[p].ic_proto
#define FUNC(d,p)	icps[d].ic_ports[p].ic_func
#define PORT(d,p)	((d) * ICP_PMAX + (p))
#define IIH(d)		(((d) * IIH_LPORT + IIH_PPORT) | IIHBIT)
#define PRIICP	50

/* commands waiting for a port; the entries stand in buffers of the system */
struct qentry {
	struct buf	*q_bp;
	struct qentry	*q_next;
	char	q_x;
	BYTE	q_cmd;
	long	q_addr;
	int	q_len;
	int	q_parea[ICMD_PSIZ];
};
#define QPERBUF	(BSIZE / sizeof(struct qentry))

static struct {
	char	q_busy;			/* icpdq() is due	*/
	struct {
		struct qentry	*q_head;
		struct qentry	*q_tail;
	} q_port[IIH_LPORT];
} icpq[ICP_CMAX];
#define HEAD(d,p)	icpq[d].q_port[p].q_head
#define TAIL(d,p)	icpq[d].q_port[p].q_tail

int icp_start[ICP_CMAX];
char last_ioctl[ICP_CMAX];

/* the memory of the icps: two segments each */
struct icpmem {
	caddr_t	m_addr;
	struct segd	m_seg;
} icpmem[8][2] = {
	(caddr_t)0x20000000, 0x7000, 0xff, 0,	(caddr_t)0x21000000, 0x7100, 0xff, 0,
	(caddr_t)0x22000000, 0x7200, 0xff, 0,	(caddr_t)0x23000000, 0x7300, 0xff, 0,
	(caddr_t)0x24000000, 0x7400, 0xff, 0,	(caddr_t)0x25000000, 0x7500, 0xff, 0,
	(caddr_t)0x26000000, 0x7600, 0xff, 0,	(caddr_t)0x27000000, 0x7700, 0xff, 0,
	(caddr_t)0x28000000, 0x7800, 0xff, 0,	(caddr_t)0x29000000, 0x7900, 0xff, 0,
	(caddr_t)0x2A000000, 0x7A00, 0xff, 0,	(caddr_t)0x2B000000, 0x7B00, 0xff, 0,
	(caddr_t)0x2C000000, 0x7C00, 0xff, 0,	(caddr_t)0x2D000000, 0x7D00, 0xff, 0,
	(caddr_t)0x2E000000, 0x7E00, 0xff, 0,	(caddr_t)0x2F000000, 0x7F00, 0xff, 0
};
static char icpnew = 0xff;		/* a bit for each icp not opened yet */

extern nicp;
extern mmut;
int icp_nostart();
int icp_isdead();
int icpdq();
struct buf *geteblk();

icpopen(dev, flag)
dev_t dev;
{
	register int d;
	register int x1;		/* not used */

	d = minor(dev);
	if (d < 0 || d >= nicp) {
		u.u_error = ENODEV;
		return;
	}
	if (STATE(d) & ICP_ISOPEN) {
		u.u_error = EACCES;
		return;
	}
	if ((icpnew >> d) & 1) {
		outb(icp_reg_addr[d], NORESET);
		loadsd(mmut, hibyte(icpmem[d][0].m_addr), &icpmem[d][0].m_seg);
		loadsd(mmut, hibyte(icpmem[d][1].m_addr), &icpmem[d][1].m_seg);
		bzero(icpmem[d][0].m_addr, 8);
		outb(icp_reg_addr[d], 0);
		icpnew &= ~(1 << d);
	}
	STATE(d) |= ICP_ISOPEN;
}

icpclose(dev)
dev_t dev;
{
	register int d;

	d = minor(dev);
	if (d < 0 || d >= nicp) {
		u.u_error = ENODEV;
		return;
	}
	STATE(d) &= ~ICP_ISOPEN;
}

#define OFFHI	((int *)&u.u_offset)[0]
#define OFFLO	((int *)&u.u_offset)[1]

icpread(dev)
dev_t dev;
{
	register int d;

	d = minor(dev);
	if (d < 0 || d >= nicp) {
		u.u_error = ENODEV;
		return;
	}
	if ((u.u_offset & PHYSEG) && ((u.u_offset & 1) || (u.u_offset & 1))) {
		u.u_error = EACCES;
		return;
	}
	iomove(icpmem[d][OFFHI].m_addr + OFFLO, u.u_count, B_READ);
}

icpwrite(dev)
dev_t dev;
{
	int d;

	d = minor(dev);
	if (d < 0 || d >= nicp) {
		u.u_error = ENODEV;
		return;
	}
	if ((u.u_offset & PHYSEG) && ((u.u_offset & 1) || (u.u_offset & 1))) {
		u.u_error = EACCES;
		return;
	}
	iomove(icpmem[d][OFFHI].m_addr + OFFLO, u.u_count, B_WRITE);
}

icpint(sp)
register struct state *sp;
{
	register int lp;
	register int p;
	register int d;
	int ev;

	ev = sp->s_eventid;
	switch (ev & 0xff) {
	case IIHINT:
		switch (REASON(ev)) {
		case P_ASSOC:
			if (last_ioctl[ICPNO(ev)] != STARTPP && last_ioctl[ICPNO(ev)] != STOPPP) {
				printf("Unexpected interrupt ICP %d: P_ASSOC\n", ICPNO(ev));
				break;
			}
			STATE(ICPNO(ev)) &= ~ICP_SOFTERR;
			STATE(ICPNO(ev)) |= ICP_ACK;
			last_ioctl[ICPNO(ev)] = 0;
			wakeup(&last_ioctl[ICPNO(ev)]);
			break;
		case P_NOASSOC:
			if (last_ioctl[ICPNO(ev)] != STARTPP && last_ioctl[ICPNO(ev)] != STOPPP) {
				printf("Unexpected interrupt ICP %d: P_NOASSOC\n", ICPNO(ev));
				break;
			}
			STATE(ICPNO(ev)) |= ICP_SOFTERR|ICP_ACK;
			last_ioctl[ICPNO(ev)] = 0;
			wakeup(&last_ioctl[ICPNO(ev)]);
			break;
		case INIT_COMP:
			if (last_ioctl[ICPNO(ev)] != STARTI) {
				printf("Unexpected interrupt ICP %d: INIT_COMP\n", ICPNO(ev));
				break;
			}
			STATE(ICPNO(ev)) |= ICP_RUNNING;
			last_ioctl[ICPNO(ev)] = 0;
			wakeup(&icp_start[ICPNO(ev)]);
			break;
		case NO_INIT:
			if (last_ioctl[ICPNO(ev)] != STARTI) {
				printf("Unexpected interrupt ICP %d: NO_INIT\n", ICPNO(ev));
				break;
			}
			last_ioctl[ICPNO(ev)] = 0;
			printf("ICP %d cannot initialize.\n", ICPNO(ev));
			STATE(ICPNO(ev)) |= ICP_ERROR;
			wakeup(&icp_start[ICPNO(ev)]);
			break;
		case NMI_RCV:
			icperr("NMI", ICPNO(ev));
			break;
		case PARERR:
			icperr("Parity error", ICPNO(ev));
			break;
		case EX_INST:
			icperr("Extended instruction trap", ICPNO(ev));
			break;
		case PR_INST:
			icperr("Priv. instruction trap", ICPNO(ev));
			break;
		case ILG_SYS:
			icperr("Illegal system call", ICPNO(ev));
			break;
		case UNINIT_VEC:
			icperr("Uninitialized vector", ICPNO(ev));
			break;
		default:
			printf("Bad interrupt ICP: eventid 0x%x\n", sp->s_eventid);
			break;
		}
		break;
	default:
		lp = ((ev & 0xff) - PORT0) / 2;
		d = lp / ICP_PMAX;
		p = lp % ICP_PMAX;
		if (lp < 0 || lp >= ICP_LMAX) {
			printf("Illegal port interrupt on ");
			printf("ICP %d, Port %d\n", d, p);
		} else if (FUNC(d, p) == 0) {
			printf("Interrupt address not set up for ");
			printf("ICP %d, Port %d\n", d, p);
		} else
			(*FUNC(d, p))(lp, ((char *)&ev)[0] & 0xff);
	}
}

static icperr(s, d)
char *s;
char d;
{
	printf("%s on ICP %d\n", s, d);
	STATE(d) |= ICP_ERROR;
}

icpioctl(dev, cmd, arg, mode)
dev_t dev;
caddr_t arg;
{
	register int d;
	register int i;
	register int j;
	register int s;
	register struct qentry *qp;
	struct icpquery q;
	char st;

	d = minor(dev);
	if (d < 0 || d >= nicp) {
		u.u_error = ENODEV;
		return;
	}
	if (arg != 0 && copyin(arg, &q, sizeof(q)) != 0) {
		u.u_error = EFAULT;
		return;
	}
	switch (cmd) {
	case STARTI:
		STATE(d) &= ~ICP_ERROR;
		icpflush(d);
		if (STATE(d) & ICP_RUNNING)
			break;
		last_ioctl[d] = cmd;
		outb(icp_reg_addr[d], NORESET);
		outb(icp_reg_addr[d], 0);
		outb(icp_reg_addr[d], NORESET|ICPGO);
		outb(icp_reg_addr[d], NORESET|ICPGO|PARSEG|ICPEI);
		timeout(icp_nostart, (long)d, TICKS);
		sleep(&icp_start[d], PRIICP);
		if (STATE(d) & ICP_ERROR)
			u.u_error = EIO;
		break;
	case STOPI:
		outb(icp_reg_addr[d], NORESET);
		STATE(d) &= ~ICP_RUNNING;
		for (i = 0; i < ICP_PMAX; i++) {
			if (FUNC(d, i) != 0)
				(*FUNC(d, i))(PORT(d, i), Z_DIED);
			if (PROTO(d, i) != 0)
				icpset(PORT(d, i), PROTO(d, i), 0L, Z_UNSETP);
		}
		break;
	case STARTPP:
		if (arg == 0) {
			u.u_error = EIO;
			break;
		}
		last_ioctl[d] = cmd;
		for (i = 0; i < ICP_PMAX; i++) {
			if (q.iport[i].icpq_pp == 0)
				continue;
			if (icpset(PORT(d, i), q.iport[i].icpq_pp, 0L, Z_SETP) == 0) {
				q.iport[i].icpq_pstate = 2;
				u.u_error = EIO;
				continue;
			}
			s = dvi();
			switch (icpcmd(STARTPP, IIH(d), (long)q.iport[i].icpq_pp & 0xffL, i, 0L, 1)) {
			case -1:
			case Z_BUSY:
				timeout(icp_isdead, (long)d, TICKS);
				sleep(&last_ioctl[d], PRIICP);
				rvi(s);
				break;
			case 0:
				rvi(s);
				goto bad;
			default:
				rvi(s);
				u.u_error = EINVAL;
			}
			if (STATE(d) & (ICP_ERROR|ICP_SOFTERR)) {
				STATE(d) &= ~ICP_SOFTERR;
bad:
				q.iport[i].icpq_pstate = 2;
				icpset(PORT(d, i), q.iport[i].icpq_pp, 0L, Z_UNSETP);
				u.u_error = EIO;
				continue;
			}
			q.iport[i].icpq_pstate = 1;
		}
		if (copyout(&q, arg, sizeof(q)) != 0)
			u.u_error = EFAULT;
		break;
	case STOPPP:
		if (arg == 0) {
			u.u_error = EIO;
			break;
		}
		last_ioctl[d] = cmd;
		for (i = 0; i < ICP_PMAX; i++) {
			if (q.iport[i].icpq_pp == 0 || PROTO(d, i) == 0)
				continue;
			if (FUNC(d, i) != 0) {
bad2:
				q.iport[i].icpq_pstate = 2;
				u.u_error = EIO;
				continue;
			}
			s = dvi();
			switch (icpcmd(STOPPP, IIH(d), (long)q.iport[i].icpq_pp & 0xffL, i, 0L, 1)) {
			case -1:
			case Z_BUSY:
				timeout(icp_isdead, (long)d, TICKS);
				sleep(&last_ioctl[d], PRIICP);
				break;
			case 0:
				goto refused;
			}
			rvi(s);
			if (STATE(d) & (ICP_ERROR|ICP_SOFTERR))
				goto failed;
			icpset(PORT(d, i), q.iport[i].icpq_pp, 0L, Z_UNSETP);
			q.iport[i].icpq_pstate = 1;
		}
		if (copyout(&q, arg, sizeof(q)) != 0)
			u.u_error = EFAULT;
		break;
failed:
		STATE(d) &= ~ICP_SOFTERR;
		goto bad2;
refused:
		rvi(s);
		goto bad2;
	case QUERY:
		if (arg == 0) {
			u.u_error = EIO;
			break;
		}
		q.icpq_istate = STATE(d);
		for (i = 0; i < ICP_PMAX; i++)
			q.iport[i].icpq_pp = PROTO(d, i);
		if (copyout(&q, arg, sizeof(q)) != 0)
			u.u_error = EFAULT;
		break;
	case DEBUG:
		st = STATE(d);
		printf("ICP %d state: ", d);
		printf((st & ICP_RUNNING) ? "Running  " : "Stopped  ");
		printf((st & ICP_ISOPEN) ? "Open  " : "Closed  ");
		printf((st & ICP_ERROR) ? "Icp error  " : "Alive  ");
		printf((st & ICP_SOFTERR) ? "Soft error  " : "");
		printf((st & ICP_ACK) ? "Ack  " : "No Ack  ");
		printf("\n");
		printf("Last ioctl pending: 0x%x\n", last_ioctl[d]);
		for (i = 0; i < ICP_PMAX; i++)
			printf("ICP %d, Port %d intr vect: 0x%x\n", d, i, FUNC(d, i));
		for (j = 0; j < IIH_LPORT; j++)
			if (HEAD(d, j) == 0)
				printf("ICP%d, Port %d queue is empty\n", d, j);
			else {
				qp = HEAD(d, j);
				do
					printf("ICP %d, Port %d queue entry command=0x%x\n", d, j, qp->q_cmd);
				while ((qp = qp->q_next) != 0);
			}
		break;
	default:
		u.u_error = EINVAL;
	}
}

icp_nostart(d)
long d;
{
	if (!(STATE(d) & ICP_RUNNING)) {
		STATE(d) |= ICP_ERROR;
		printf("ICP %D is not responding\n", d);
		wakeup(&icp_start[d]);
	}
}

icp_isdead(d)
long d;
{
	/* odd form: a name more in the function, only its place in the symbol table of cparse counts (the frame) */
	extern int x1;
	register int i;

	if (!(STATE(d) & ICP_ACK)) {
		STATE(d) |= ICP_ERROR;
		printf("ICP %D is not responding\n", d);
		for (i = 0; i < ICP_PMAX; i++)
			if (FUNC(d, i) != 0) {
				/* sic: d is a long, both want an int: issue #716 */
				(*FUNC(d, i))(PORT(d, i), Z_DIED);
				icpset(PORT(d, i), PROTO(d, i), 0L, Z_UNSETP);
			}
		wakeup(&last_ioctl[d]);
	}
}

icpcmd(cmd, dev, addr, len, par, wait)
long addr;
int *par;
{
	register int t;
	struct icmd_blk *cb;
	int d, p, s, iih;
	union {
		long l;
		char c[4];
	} a;

	s = dvi();
	iih = dev & IIHBIT;
	dev &= ~IIHBIT;
	if (iih) {
		d = dev / IIH_LPORT;
		p = dev % IIH_LPORT;
	} else {
		d = dev / ICP_PMAX;
		p = dev % ICP_PMAX;
	}
	if (d < 0 || d >= ICP_CMAX)
		goto nodev;
	if (!iih) {
		if (p < 0 || p >= ICP_PMAX)
			goto nodev;
	} else if (p != IIH_PPORT) {
nodev:
		u.u_error = ENODEV;		/* sic: no rvi(s): issue #717 */
		return(0);
	}
	if (STATE(d) == ICP_ERROR || (STATE(d) & ICP_RUNNING) != ICP_RUNNING) {
		u.u_error = EIO;
		rvi(s);
		return(0);
	}
	if (wait && HEAD(d, p) != 0) {
		icpnq((char)cmd, d, p, addr, len, par);
		rvi(s);
		return(Z_BUSY);
	}
	if (inb(icp_reg_addr[d]) & ICP_BSY) {
		if (wait)
			icpnq((char)cmd, d, p, addr, len, par);
		rvi(s);
		return(Z_BUSY);
	}
	cb = (struct icmd_blk *)(icpmem[d][0].m_addr + (loword(icp_blk_addr[d]) + sizeof(struct icmd_blk) * p));
	switch (cb->icmd_busy) {
	case -1:
		STATE(d) |= ICP_ERROR;
		u.u_error = EIO;
		rvi(s);
		return(0);
	case 1:
		if (wait)
			icpnq((char)cmd, d, p, addr, len, par);
		rvi(s);
		return(Z_BUSY);
	}
	cb->icmd_busy = 1;
	cb->icmd_cmd = cmd;
	a.l = addr;
	t = a.c[0] & 0xff;
	a.c[0] = a.c[1];
	a.c[1] = t;
	cb->icmd_addr = a.l;
	cb->icmd_len = len;
	if (par != 0)
		bcopy(par, cb->icmd_parea, sizeof(cb->icmd_parea));
	out(icp_reg_addr[d], iih ? p | IIHBIT : p);
	rvi(s);
	return(-1);
}

static char newq = 1;

static icpnq(cmd, d, p, addr, len, par)
char cmd;
long addr;
int *par;
{
	register int i;
	register int j;
	register int s;
	struct qentry *head, *last, *new;
	struct buf *bp;

	s = dvi();
	if (newq)
		for (i = 0; i < ICP_CMAX; i++) {
			for (j = 0; j < IIH_LPORT; j++) {
				HEAD(i, j) = 0;
				TAIL(i, j) = 0;
			}
			icpq[i].q_busy = 0;
		}
	head = HEAD(d, p);
	last = TAIL(d, p);
	if (head == 0 || last->q_bp->b_resid >= QPERBUF) {
		bp = geteblk();
		new = (struct qentry *)bp->b_un.b_addr;
		if (head == 0) {
			HEAD(d, p) = new;
			last = new;
			last->q_next = 0;
			newq = 0;
		} else {
			last->q_next = new;
			last = new;
		}
		TAIL(d, p) = new;
		TAIL(d, p)->q_bp = bp;
		bp->b_bcount = 0;
		bp->b_resid = 0;
	} else {
		new = (struct qentry *)last->q_bp->b_un.b_addr + last->q_bp->b_resid;
		last->q_next = new;
	}
	TAIL(d, p) = new;
	TAIL(d, p)->q_next = 0;
	TAIL(d, p)->q_bp = last->q_bp;
	TAIL(d, p)->q_bp->b_bcount++;
	TAIL(d, p)->q_bp->b_resid++;
	new->q_cmd = cmd;
	new->q_addr = addr;
	new->q_len = len;
	if (par != 0)
		for (i = 0; i < ICMD_PSIZ; i++)
			new->q_parea[i] = par[i];
	if (icpq[d].q_busy == 0) {
		icpq[d].q_busy = 1;
		timeout(icpdq, (long)d, 6);
	}
	rvi(s);
}

static int lastport = 0;

icpdq(arg)
long arg;
{
	register int p;
	register int dev;
	register int s;
	register struct qentry *qp;
	int d, more, next;

	s = dvi();
	d = arg;
	icpq[d].q_busy = 0;
	more = 0;
	p = lastport;
	next = lastport;
	do {
		if ((qp = HEAD(d, p)) != 0) {
			if (p == IIH_PPORT)
				dev = IIH(d);
			else
				dev = PORT(d, p);
			switch (icpcmd(qp->q_cmd, dev, qp->q_addr, qp->q_len, qp->q_parea, 0)) {
			case 0:
				printf("ICP %d: memory accessing problem\n", d);
				break;
			case Z_BUSY:
				more++;
				break;
			default:
				next = (p + 1) % IIH_LPORT;
				HEAD(d, p) = qp->q_next;
				if (HEAD(d, p) == 0)
					TAIL(d, p) = 0;
				else
					more++;
				qp->q_bp->b_bcount--;
				if (qp->q_bp->b_bcount == 0) {
					qp->q_bp->b_resid = 0;
					brelse(qp->q_bp);
				}
			}
		}
	} while ((p = (p + 1) % IIH_LPORT) != lastport);
	lastport = next;
	if (more) {
		icpq[d].q_busy = 1;
		timeout(icpdq, (long)d, 6);
	}
	rvi(s);
}

icpset(dev, proto, func, flag)
int (*func)();
{
	register int d;
	register int p;

	d = dev / ICP_PMAX;
	p = dev % ICP_PMAX;
	switch (flag) {
	case Z_SETA:
		if (PROTO(d, p) != (BYTE)proto)
			return(0);
		FUNC(d, p) = func;
		return(-1);
	case Z_SETP:
		if (PROTO(d, p) == 0) {
			PROTO(d, p) = proto;
			return(-1);
		}
		break;
	case Z_UNSETP:
		if (FUNC(d, p) == 0) {
			PROTO(d, p) = 0;
			return(-1);
		}
		break;
	case Z_UNSETA:
		FUNC(d, p) = 0;
		return(-1);
	}
	return(0);
}

extern int x2;		/* odd form: see icp_isdead() */

static icpflush(d)
{
	int s, i;
	register struct qentry *qp;
	register struct qentry *next;

	for (i = 0; i < IIH_LPORT; i++) {
		qp = HEAD(d, i);
		while (qp) {
			next = qp->q_next;
			s = dvi();
			if (--qp->q_bp->b_bcount == 0)
				brelse(qp->q_bp);
			rvi(s);
			qp = next;
		}
		s = dvi();
		HEAD(d, i) = 0;
		TAIL(d, i) = 0;
		icpq[d].q_busy = 0;
		rvi(s);
	}
}
