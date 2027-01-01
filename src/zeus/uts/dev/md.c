char mdwstr[] = "@[$]md.c		Rev : 4.15	07/24/85 14:39:18";

#include <sys/param.h>
#include <sys/sysparm.h>
#include <sys/sysinfo.h>
#include <sys/systm.h>
#include <sys/dir.h>
#include <sys/mmu.h>
#include <sys/state.h>
#include <sys/buf.h>
#include <sys/iobuf.h>
#include <sys/conf.h>
#include <sys/s.out.h>
#include <sys/signal.h>
#include <sys/user.h>
#include <sys/utsname.h>
#include <sys/map.h>
#include <sys/block0.h>

/* registers of the controller */
#define MDGO	0x80f0		/* start, and the address of the packets */
#define MDIACK	0x80f2		/* interrupt acknowledged	*/
#define MDIEND	0x80f4		/* the same, firmware 2.04 and later */

/* commands written to MDGO before the start */
#define RESET	0xf1f1
#define VERSION	0x1d1d

/* p_cmd */
#define SIZE	1
#define READ	0x110
#define WRITE	0x111
#define DONE	0x8000

#define ERRS	0x1f00		/* p_stat: the error		*/
#define UNIT	0xe000		/* p_stat: the unit		*/

#define MDRAW	4		/* major number of the raw device */
#define MDSIZE	(('d'<<8)|0)	/* ioctl: size of the disk	*/
#define NMD	4
#define TIMEOUT	0xffff

static int newpkt = 1;		/* 0: firmware 1.xx, short packets */
static int version = 0;
extern struct iostat hpstat[];
extern union iobusy hpbusy;
static struct iobuf mdtab;
static struct buf rmdbuf;
static struct iobuf mdutab[NMD];
static struct queue {
	struct buf *q_next;
	int	q_active;
	int	q_dir;
} mdq[NMD];
static int nmd;
static int mdunit[NMD];
static int mdcount;
static int mderr[NMD];

struct oparam {
	int	x1[4];
	unsigned	o_size;
	int	x2[2];
	int	o_ok;
};
struct nparam {
	int	x1[5];
	unsigned long	n_size;
	int	x2[2];
	int	n_ok;
};
union {
	struct oparam o[NMD];
	struct nparam n[NMD];
} param_buf;
struct vd_size mdlayout[NMD][MAXFS];

struct opn_tbl vd_md[NMD] = {
	0, 0, vd_dflt,
	0, 0, vd_dflt,
	0, 0, vd_dflt,
	0, 0, vd_dflt
};

struct opkt {			/* packet of firmware 1.xx	*/
	int	p_cmd;
	int	p_blk;
	int	p_cnt;
	int	p_adrl;
	int	p_adrh;
	int	p_stat;
};
struct npkt {
	int	p_cmd;
	long	p_blk;
	long	p_cnt;
	int	p_adrl;
	int	p_adrh;
	int	p_stat;
};
static struct {
	int	p_go;		/* two bits a unit		*/
	union {
		struct opkt o[NMD];
		struct npkt n[NMD];
	} p;
} mdpkt;

extern mdintv;
extern md_flag;
extern last_int_serv;
int mdstrategy();

mdopen(dev, flag)
dev_t dev;
{
	register int err;
	register int i;
	register int stat;
	unsigned cnt;
	long pa;
	int unit, mask, cmd;
	long pp;

	if ((mdtab.b_flags & 1) == 0) {
		for (i = 0; i < NMD; i++) {
			mdq[i].q_next = (struct buf *)&mdutab[i];
			mdq[i].q_active = 0;
			mdq[i].q_dir = 1;
			mdutab[i].b_actf = mdutab[i].b_actl = (struct buf *)&mdutab[i];
			mderr[i] = 0;
		}
		pa = physaddr(&mdpkt);
		for (i = 0; i < NMD; i++) {
			mdpkt.p.n[i].p_cmd = -1;
			mdpkt.p.n[i].p_blk = -1;
			mdpkt.p.n[i].p_cnt = -1;
			mdpkt.p.n[i].p_adrl = -1;
			mdpkt.p.n[i].p_adrh = -1;
			mdpkt.p.n[i].p_stat = -1;
		}
		mdpkt.p_go = -1;
		do {
			out(MDGO, RESET);
			cnt = 0;
			while (++cnt < TIMEOUT)
				;
			out(MDGO, (int)(pa >> 16) & 0xff);
			cnt = 0;
			while (++cnt < TIMEOUT)
				;
			out(MDGO, (int)pa);
			i = 0;
			err = 0;
			while (mdpkt.p_go) {
				cnt = 0;
				while (++cnt < TIMEOUT)
					;
				if (++i >= 180) {
					printf("md reset time out 0x%x\n", mdpkt.p_go);
					err++;
					break;
				}
			}
		} while (err);
		out(MDGO, VERSION);
		cnt = 0;
		while (++cnt < TIMEOUT)
			;
		cnt = 0;
		while (++cnt < TIMEOUT)
			;
		version = mdpkt.p_go;
		if ((version & 0xff00) == 0x100)
			newpkt = 0;
		else
			newpkt = 1;
		mdpkt.p_go = 0;
		if (newpkt == 0) {
			for (i = 0; i < NMD; i++)
				if ((mdpkt.p.o[i].p_stat & ERRS) == 0 || (mdpkt.p.o[i].p_cmd & DONE))
					mdunit[nmd++] = i;
		} else {
			for (i = 0; i < NMD; i++)
				if ((mdpkt.p.n[i].p_stat & ERRS) == 0 || (mdpkt.p.n[i].p_cmd & DONE))
					mdunit[nmd++] = i;
		}
		mask = 0;
		mdpkt.p_go = 0;
		for (i = 0; i < nmd; i++) {
			unit = mdunit[i];
			mask |= 3 << (unit * 2);
			mdpkt.p_go |= 1 << (unit * 2);
			if (newpkt == 0) {
				pp = physaddr(&param_buf.o[unit]);
				mdpkt.p.o[unit].p_cmd = SIZE;
				mdpkt.p.o[unit].p_blk = 0;
				mdpkt.p.o[unit].p_cnt = 0;
				mdpkt.p.o[unit].p_adrl = ((int *)&pp)[1];
				mdpkt.p.o[unit].p_adrh = ((int *)&pp)[0] & 0xff;
				mdpkt.p.o[unit].p_stat = 0;
			} else {
				pp = physaddr(&param_buf.n[unit]);
				mdpkt.p.n[unit].p_cmd = SIZE;
				mdpkt.p.n[unit].p_blk = 0;
				mdpkt.p.n[unit].p_cnt = 0;
				mdpkt.p.n[unit].p_adrl = ((int *)&pp)[1];
				mdpkt.p.n[unit].p_adrh = ((int *)&pp)[0] & 0xff;
				mdpkt.p.n[unit].p_stat = 0;
			}
		}
		out(MDGO, 0);
		while (mdpkt.p_go & mask)
			;
		for (i = 0; i < nmd; i++) {
			unit = mdunit[i];
			if (newpkt == 0) {
				stat = mdpkt.p.o[unit].p_stat;
				cmd = mdpkt.p.o[unit].p_cmd;
			} else {
				stat = mdpkt.p.n[unit].p_stat;
				cmd = mdpkt.p.n[unit].p_cmd;
			}
			if ((stat & ERRS) == 0 || (cmd & DONE))
				if (newpkt == 0)
					param_buf.o[unit].o_ok = 1;
				else
					param_buf.n[unit].n_ok = 1;
		}
		mdtab.b_flags |= 1;
	}
	if (!VD_ACTIVE(vd_md, dev))
		if (b0rd((dev & UNMASK) | (MDRAW<<8), vd_md, mdstrategy, mdlayout[DSK_UNIT(dev)]))
			return;
	if (major(dev) == MDRAW)
		VD_RAWOPEN(vd_md, dev);
	else
		VD_BLKOPEN(vd_md, dev);
}

mdclose(dev, flag)
dev_t dev;
{
	if (major(dev) == MDRAW)
		VD_RAWCLOSE(vd_md, dev);
	else
		VD_BLKCLOSE(vd_md, dev);
	if (!VD_ACTIVE(vd_md, dev))
		VD_RESET(vd_md, dev);
}

mdioctl(dev, cmd, arg)
register dev_t dev;
register cmd;
register arg;
{
	int unit;

	unit = DSK_UNIT(dev);
	switch (cmd) {
	case MDSIZE:
		if (newpkt == 0 && param_buf.o[unit].o_ok == 1)
			u.u_r.r_val1 = param_buf.o[unit].o_size >> 11;
		else if (newpkt == 1 && param_buf.n[unit].n_ok == 1)
			u.u_r.r_val1 = param_buf.n[unit].n_size >> 11;
		else
			u.u_error = ENODEV;
		break;
	default:
		u.u_error = EINVAL;
	}
}

mdstrategy(bp)
register struct buf *bp;
{
	register struct buf *ptr;
	register unit;
	long blk;
	int i;

	if ((bp->b_paddr & 1) || (bp->b_bcount & 1)) {
		u.u_error = EFAULT;
		iodone(bp);
		return;
	}
	for (i = 0; i < nmd; i++)
		if (mdunit[i] == DSK_UNIT(bp->b_dev))
			break;
	if (i == nmd) {
		bp->b_flags |= B_ERROR;
		bp->b_error = ENODEV;
		iodone(bp);
		return;
	}
	if (bp->b_blkno + (((long)bp->b_bcount+BSIZE-1)>>BSHIFT) > VD_SIZ(vd_md, bp->b_dev)) {
		bp->b_flags |= B_ERROR;
		bp->b_error = ENXIO;
		iodone(bp);
		return;
	}
	blk = bp->b_pblkno = bp->b_blkno + VD_OFF(vd_md, bp->b_dev);
	unit = DSK_UNIT(bp->b_dev);
	bp->b_resid = bp->b_bcount;

	dvi();
	/* from the end, where most blocks belong: with a long queue the interrupts were off too long for a line at 19200 baud (issue #906) */
	for (ptr = mdutab[unit].b_actl; ptr != (struct buf *)&mdutab[unit]; ptr = ptr->av_back)
		if (blk >= (long)ptr->b_pblkno)
			break;
	ptr = ptr->av_forw;
	bp->av_forw = ptr;
	bp->av_back = ptr->av_back;
	ptr->av_back->av_forw = bp;
	ptr->av_back = bp;
	if (mdq[unit].q_next == (struct buf *)&mdutab[unit])
		mdq[unit].q_next = bp;
	if (mdtab.b_active == 0)
		mdstart(unit);
	evi();
}

mdstart(unit)
register int unit;
{
	register int i;
	register struct buf *bp;
	register char *p;
	register struct iostat *hp;
	int s, rest;

	if (mdtab.b_active)
		return;
	s = evi();
	for (i = 0; i < NMD; i++, unit = unit + 1 < NMD ? unit + 1 : 0) {
		bp = mdq[unit].q_next;
		if (bp != (struct buf *)&mdutab[unit]) {
			mdq[unit].q_active = 1;
			mdcount++;
			hpbusy.io_drive[unit] = 1;
			hp = &hpstat[unit];
			hp->io_ops++;
			if (mderr[unit] == 0)	/* not for a repetition */
				hp->io_blks += (((long)bp->b_resid & 0xffffL)+BSIZE-1)>>BSHIFT;
			if (newpkt == 0) {
				p = (char *)&mdpkt.p.o[unit];
				((struct opkt *)p)->p_blk = bp->b_pblkno;
				((struct opkt *)p)->p_cnt = (((long)bp->b_resid & 0xffffL)+BSIZE-1)>>BSHIFT;
				((struct opkt *)p)->p_adrl = bp->b_paddr;
				((struct opkt *)p)->p_adrh = (bp->b_paddr >> 16) & 0xff;
				if (bp->b_flags & B_READ)
					rest = (bp->b_resid & BMASK) << 7;
				else
					rest = 0;
				((struct opkt *)p)->p_stat = rest | mdintv;
				((struct opkt *)p)->p_cmd = (bp->b_flags & B_READ) ? READ : WRITE;
			} else {
				p = (char *)&mdpkt.p.n[unit];
				((struct npkt *)p)->p_blk = bp->b_pblkno;
				((struct npkt *)p)->p_cnt = (((long)bp->b_resid & 0xffffL)+BSIZE-1)>>BSHIFT;
				((struct npkt *)p)->p_adrl = bp->b_paddr;
				((struct npkt *)p)->p_adrh = (bp->b_paddr >> 16) & 0xff;
				if (bp->b_flags & B_READ)
					rest = (bp->b_resid & BMASK) << 7;
				else
					rest = 0;
				((struct npkt *)p)->p_stat = rest | mdintv;
				((struct npkt *)p)->p_cmd = (bp->b_flags & B_READ) ? READ : WRITE;
			}
			mdpkt.p_go |= 1 << (unit * 2);
			break;
		}
	}
	if (mdcount) {
		mdtab.b_active++;
		md_flag = mdcount;
		out(MDGO, 0);
	}
	rvi(s);
}

mdint(sp)
register struct state *sp;
{
	register struct buf *bp;
	register struct queue *qp;
	int cmd;
	unsigned unit;

	last_int_serv = MDINT;
	if (version >= 0x204)
		out(MDIACK, 0);
	unit = (sp->s_eventid & UNIT) >> 13;
	qp = &mdq[unit];
	if (qp->q_active == 0) {
		printf("md: unexpected intrpt 0x%x ignored\n", sp->s_eventid);
		return;
	}
	hpbusy.io_drive[unit] = 0;
	md_flag--;
	if (--mdcount == 0)
		mdtab.b_active = 0;
	bp = qp->q_next;
	if (newpkt == 0)
		cmd = mdpkt.p.o[unit].p_cmd;
	else
		cmd = mdpkt.p.n[unit].p_cmd;
	if ((sp->s_eventid & ERRS) == 0 || (cmd & DONE))
		bp->b_resid = 0;
	else {
		deverror(bp, sp->s_eventid, 0);
		if (++mderr[unit] < 4) {
			if (version >= 0x204)
				out(MDIEND, 0);
			else
				out(MDIACK, 0);
			mdstart(unit);
			return;
		}
		bp->b_flags |= B_ERROR;
	}
	bp->av_forw->av_back = bp->av_back;
	bp->av_back->av_forw = bp->av_forw;
	qp->q_next = qp->q_dir ? bp->av_forw : bp->av_back;
	if ((struct buf *)&mdutab[unit] == qp->q_next) {
		qp->q_dir = !qp->q_dir;
		qp->q_next = qp->q_dir ? bp->av_forw : bp->av_back;
	}
	bp->b_error = 0;
	mderr[unit] = 0;
	qp->q_active = 0;
	iodone(bp);
	if (version >= 0x204)
		out(MDIEND, 0);
	else
		out(MDIACK, 0);
	mdstart(unit);
}

mdread(dev)
dev_t dev;
{
	physio(mdstrategy, &rmdbuf, dev, B_READ);
}

mdwrite(dev)
dev_t dev;
{
	physio(mdstrategy, &rmdbuf, dev, B_WRITE);
}
