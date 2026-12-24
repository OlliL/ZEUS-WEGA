char mtwstr[] = "@[$]mt.c		Rev : 4.10 	08/13/84 13:01:14";

#include <sys/param.h>
#include <sys/sysparm.h>
#include <sys/sysinfo.h>
#include <sys/systm.h>
#include <sys/dir.h>
#include <sys/mmu.h>
#include <sys/state.h>
#include <sys/buf.h>
#include <sys/conf.h>
#include <sys/file.h>
#include <sys/s.out.h>
#include <sys/signal.h>
#include <sys/user.h>

/* minor device: DRBUUUCC: density, no rewind, byte order, drive, controller */
#define CTL(m)	((m) & 3)
#define DRV(m)	(((m) >> 2) & 7)
#define NOREW(m)	(((m) >> 6) & 1)
#define DENS(m)	(((m) >> 7) & 1)
#define SWAB(m)	(((m) >> 5) & 1)
#define NCTL	2		/* controllers in the tables	*/

/* registers of a controller, relative to mt_prt_addr[]; 0-14: the command, a word for each drive */
#define MTADRL	0x10		/* physical address, low word	*/
#define MTCNT	0x12		/* byte or block count		*/
#define MTVEC	0x14		/* interrupt vector		*/
#define MTENAB	0x16
#define MTIACK	0x18
#define MTSTAT	0x1a
#define MTADRH	0x1c

/* status of the drive */
#define S_WPROT	0x800
#define S_BOT	0x1000
#define S_EOT	0x2000
#define S_EOF	0x4000

/* commands (b_error of the buffer) */
#define READ	0
#define SFB	1
#define SFF	3
#define WRITE	4
#define WEOF	6
#define ERASE	7
#define SBB	9
#define SBF	0xb
#define SWAP	0x20
#define HIDENS	0x40
#define REWIND	0x100
#define RESET	0x200
#define BLOCK	0xe000		/* of the block device: the command is still to be found */

struct mt_info {
	int	m_flag;
	int	m_err;
	unsigned	m_last;		/* the last block written	*/
	unsigned	m_blk;		/* block of the file		*/
	int	m_file;
	int	m_size;			/* block size of the raw device	*/
};

/* m_flag; the last ones for the controller, in mt_info[0] */
#define OPEN	1
#define WRITTEN	2
#define BLKDEV	4
#define WPROT	8
#define ATEOT	0x10
#define ATEOF	0x20
#define INIT	0x40
#define BUSY	0x80
#define WANTED	0x100
#define ATBOT	0x200

/* m_err */
#define E_FATAL	1
#define E_EOT	2
#define E_FMARK	4
#define E_RETRY	0x10
#define E_WR	0x200
#define E_WRHI	0x400
#define E_W14	0x800
#define E_W54	0x1000
#define E_WF	0x2000
#define E_WFHI	0x4000
#define E_BACK	0x8000

/* in the place of b_pblkno */
#define B_SIZE(bp)	(((unsigned *)&(bp)->b_pblkno)[0])
#define B_REP(bp)	(((int *)&(bp)->b_pblkno)[1])

#define RELEASE(m) \
	dvi(); \
	if (mt_info[0][CTL(m)].m_flag & WANTED) { \
		mt_info[0][CTL(m)].m_flag &= ~(BUSY|WANTED); \
		wakeup(&mt_info[0][CTL(m)]); \
	} \
	mt_info[0][CTL(m)].m_flag &= ~BUSY; \
	evi()

static int second = 0;
static int x1 = 0;		/* not used */
static int x2 = 0;		/* not used */

extern unsigned nmtcntrlr;
extern unsigned nmtu;
extern struct mt_info mt_info[][NCTL];
extern struct buf mtqueue[][NCTL];
extern struct buf mt_sp_cmd[][NCTL];
extern struct buf rmtbuf[][NCTL];
extern struct buf rmtbuf2[][NCTL];
extern unsigned mt_prt_addr[];
extern mt_intr_vec[];
extern mt_flag;
extern last_int_serv;
int mtstrategy();
int chkstat();

mtopen(dev, flag)
dev_t dev;
{
	register unsigned m;
	register unsigned ctl;
	register unsigned unit;
	register s;
	register struct mt_info *ip;
	struct buf *qp;

	m = minor(dev);
	ctl = CTL(m);
	unit = DRV(m);
	if (ctl > nmtcntrlr || unit > nmtu) {
		u.u_deverr = 1;
		u.u_error = ENODEV;
		goto bad;
	}
	ip = &mt_info[DRV(m)][CTL(m)];
	s = dvi();
	if (ip->m_flag & OPEN) {
		u.u_deverr = 3;
		u.u_error = EBUSY;
		return;
	}
	ip->m_flag |= OPEN;
	evi(s);
	ip->m_err = 0;
	ip->m_last = 0;
	ip->m_blk = 0;
	ip->m_size = 0;
	qp = &mtqueue[DRV(m)][CTL(m)];
	qp->b_bcount = 0;
	qp->b_resid = 0;
	qp->av_forw = NULL;
	qp->av_back = NULL;
	if ((mt_info[0][CTL(m)].m_flag & INIT) == 0) {
		out(mt_prt_addr[CTL(m)]+MTVEC, mt_intr_vec[CTL(m)]);
		mt_info[0][CTL(m)].m_flag |= INIT;
	}
	out(mt_prt_addr[CTL(m)]+MTENAB, 1);
	mtcommand(dev, RESET, 0);
	if (ip->m_err & E_FATAL)
		goto eio;
	if (flag & (FWRITE|FAPPEND)) {
		if ((flag & FWRITE) && !(flag & FREAD))
			ip->m_flag |= WRITTEN;
		if (ip->m_flag & WPROT) {
			u.u_deverr = 4;
			u.u_error = EACCES;
			goto bad;
		}
		if (flag & FAPPEND) {
			mtcommand(dev, SFF, 1);
			if (ip->m_err & E_FATAL) {
eio:
				u.u_deverr = 0;
				u.u_error = EIO;
bad:
				mtclose(dev, flag);
			}
		}
	}
}

mtclose(dev, flag)
dev_t dev;
{
	register struct mt_info *ip;
	register unsigned m;
	register x;		/* not used */

	m = minor(dev);
	ip = &mt_info[DRV(m)][CTL(m)];
	if (ip->m_flag & WRITTEN) {
		mtcommand(dev, DENS(m) ? WEOF|HIDENS : WEOF, 0);
		mtcommand(dev, DENS(m) ? WEOF|HIDENS : WEOF, 0);
	}
	if (NOREW(m))
		mtcommand(dev, REWIND, 0);
	else if (ip->m_flag & WRITTEN)
		mtcommand(dev, SBF, 1);
	else
		mtcommand(dev, SFF, 1);
	ip->m_blk = 0;
	ip->m_last = 0;
	ip->m_flag = 0;
}

mtioctl(dev, cmd, arg, mode)
register dev_t dev;
register cmd;
register unsigned arg;
register mode;
{
	register struct mt_info *ip;
	unsigned save;

	ip = &mt_info[DRV(minor(dev))][CTL(minor(dev))];
	switch (cmd) {
	case ('c'<<8)|2:
		save = ip->m_blk;
		mtcommand(dev, SFB, arg);
		u.u_r.r_val1 = ip->m_blk - save;
		u.u_r.r_val1 = ip->m_blk;
		break;
	case ('c'<<8)|3:
		save = ip->m_blk;
		mtcommand(dev, SBB, arg);
		u.u_r.r_val1 = save - ip->m_blk;
		break;
	case ('c'<<8)|0:
		save = ip->m_file;
		mtcommand(dev, SFF, arg);
		u.u_r.r_val1 = ip->m_file - save;
		break;
	case ('c'<<8)|1:
		save = ip->m_file;
		mtcommand(dev, SBF, arg);
		u.u_r.r_val1 = save - ip->m_file;
		break;
	case ('c'<<8)|5:
		mtcommand(dev, DENS(minor(dev)) ? WEOF|HIDENS : WEOF, 0);
		u.u_r.r_val1 = 0;
		break;
	case ('c'<<8)|4:
		mtcommand(dev, 0x17, 0);
		u.u_r.r_val1 = 0;
		break;
	case ('c'<<8)|6:
		mtcommand(dev, REWIND, 0);
		u.u_r.r_val1 = 0;
		break;
	case ('c'<<8)|7:
		mtcommand(dev, 0x80, arg);
		u.u_r.r_val1 = 0;
		break;
	case ('c'<<8)|8:
		mtcommand(dev, RESET, 0);
		u.u_r.r_val1 = 0;
		break;
	case ('c'<<8)|10:
		ip->m_size = arg;
		return;
	case ('c'<<8)|9:
		if (arg > ip->m_blk)
			mtcommand(dev, SFB, arg - ip->m_blk);
		else if (arg < ip->m_blk)
			mtcommand(dev, SBB, ip->m_blk - arg);
		u.u_r.r_val1 = ip->m_blk;
		break;
	case ('c'<<8)|11:
		ip->m_err = 0;
		return;
	default:
		u.u_error = EINVAL;
		return;
	}
	if (ip->m_err & E_FATAL) {
		u.u_error = ENXIO;
		u.u_deverr = 0;
	}
}

mtcommand(dev, cmd, count)
dev_t dev;
{
	register m;
	register struct buf *bp;
	register struct mt_info *ip;
	int ctl, n, st;

	m = minor(dev);
	ip = &mt_info[DRV(m)][CTL(m)];
	bp = &mt_sp_cmd[DRV(m)][CTL(m)];
	dvi();
	while (bp->b_flags & B_BUSY) {
		bp->b_flags |= B_WANTED;
		sleep(bp, PRIBIO+1);
	}
	bp->b_flags |= B_BUSY;
	evi();
	bp->b_dev = dev;
	bp->b_error = cmd;
	B_REP(bp) = count;
	bp->b_paddr = 0;
	mtstrategy(bp);
	iowait(bp);
	if (cmd == REWIND) {
		ctl = CTL(m);
		for (n = 360; --n > 0; ) {
			st = in(mt_prt_addr[ctl]+MTSTAT);
			if (st & S_BOT) {
				ip->m_flag |= ATBOT;
				ip->m_file = 0;
				break;
			}
			timeout(chkstat, bp, 60);
			sleep(bp, PRIBIO+1);
		}
		if (n == 0) {
			u.u_error = EIO;
			u.u_deverr = 3;
		}
	}
	bp->b_error = 0;
	if (bp->b_flags & B_WANTED) {
		dvi();
		bp->b_flags = 0;
		wakeup(bp);
		evi();
	} else
		bp->b_flags = 0;
}

mtstrategy(bp)
struct buf *bp;
{
	register struct mt_info *ip;
	register struct buf *qp;
	register unsigned m;

	m = minor(bp->b_dev);
	ip = &mt_info[DRV(m)][CTL(m)];
	if (&mt_sp_cmd[DRV(m)][CTL(m)] != bp) {
		bp->b_resid = bp->b_bcount;
		if (bp->b_flags & B_PHYS) {
			B_SIZE(bp) = ip->m_size;
			bp->b_error = (bp->b_flags & B_READ) ? READ : DENS(m) ? WRITE|HIDENS : WRITE;
		} else {
			bp->b_error = BLOCK;
			ip->m_flag |= BLKDEV;
			B_SIZE(bp) = 0;
		}
	}
	qp = &mtqueue[DRV(m)][CTL(m)];
	bp->av_forw = NULL;
	dvi();
	if (qp->av_forw == NULL)
		qp->av_forw = bp;
	else
		qp->av_back->av_forw = bp;
	qp->av_back = bp;
	evi();
	if (u.u_lastfp)
		bp->b_flags |= B_SEQ;
	if (qp->b_bcount == NULL)
		mtstart(qp);
}

mtstart(qp)
struct buf *qp;
{
	register struct mt_info *ip;
	register unsigned m;
	register err;
	struct buf *bp;

	if ((bp = qp->av_forw) == NULL)
		return;
	m = minor(bp->b_dev);
	dvi();
	while (mt_info[0][CTL(m)].m_flag & BUSY) {
		mt_info[0][CTL(m)].m_flag |= WANTED;
		sleep(&mt_info[0][CTL(m)], PRIBIO+1);
	}
	mt_info[0][CTL(m)].m_flag |= BUSY;
	evi();
	qp->b_bcount += 1;
	ip = &mt_info[DRV(m)][CTL(m)];
	err = 0;
	if ((ip->m_err & E_FATAL) && bp->b_error != REWIND && bp->b_error != WEOF)
		err = 1;
	else if ((bp->b_flags & B_DONE) || (ip->m_err & E_FATAL))
		err = 1;
	else if ((ip->m_flag & ATEOT) || (ip->m_err & E_EOT)) {
		switch (bp->b_error & ~SWAP) {
		case READ:
		case SFB:
		case SFF:
		case WRITE:
		case 5:
		case ERASE:
		case 0x14:
		case WRITE|HIDENS:
		case 0x54:
			err = 1;
			break;
		case SBF:
		case REWIND:
			ip->m_err &= ~E_EOT;
			break;
		}
	} else if (ip->m_flag & ATEOF) {
		switch (bp->b_error & ~SWAP) {
		case READ:
		case SFB:
			err = 1;
		}
	} else if (ip->m_flag & ATBOT) {
		switch (bp->b_error & ~SWAP) {
		case SBB:
		case SBF:
			err = 1;
		}
	}
	if (err == 1) {
		RELEASE(m);
		if ((ip->m_flag & ATEOT) || (ip->m_err & E_EOT)) {
			bp->b_error = ENXIO;
			bp->b_flags |= B_ERROR;
		} else if (!(ip->m_flag & ATEOF) && (ip->m_err & E_FATAL) && !(bp->b_flags & B_ERROR)) {
			bp->b_error = 0;
			bp->b_flags |= B_ERROR;
		}
		dvi();
		qp->av_forw = bp->av_forw;
		evi();
		iodone(bp);
		qp->b_bcount -= 1;
		if (qp->av_forw)
			mtstart(qp);
		return;
	}
	if (bp->b_error == BLOCK) {
		if (((bp->b_flags & B_READ) && ip->m_last && bp->b_blkno >= ip->m_last) || (ip->m_flag & ATEOF)) {
			clrbuf(bp);
			qp->b_bcount = 0;
			bp->b_resid = bp->b_bcount;
			qp->b_resid = 0;
			bp->b_error = 0;
			qp->av_forw = bp->av_forw;
			RELEASE(m);
			iodone(bp);
			mtstart(qp);
			return;
		}
		if (bp->b_blkno < ip->m_blk) {
			B_REP(bp) = ip->m_blk - bp->b_blkno;
			bp->b_error = SBB;
		} else if (ip->m_blk < bp->b_blkno) {
			B_REP(bp) = bp->b_blkno - ip->m_blk;
			bp->b_error = SFB;
		} else {
			if (bp->b_flags & B_READ)
				bp->b_error = READ;
			else
				bp->b_error = DENS(m) ? WRITE|HIDENS : WRITE;
			bp->b_resid = bp->b_bcount;
		}
	}
	if (SWAB(m))
		bp->b_error |= SWAP;
	else
		switch (bp->b_error) {
		case SFB:
		case SFF:
		case SBB:
		case SBF:
		case 0x17:
		case 0x80:
		case REWIND:
			bp->b_error |= SWAP;
		}
	switch (bp->b_error & ~SWAP) {
	case READ:
	case 2:
	case WRITE:
	case 5:
	case 8:
	case 10:
	case 0x14:
	case 0x18:
	case WRITE|HIDENS:
	case 0x54:
		outb(mt_prt_addr[CTL(m)]+MTADRH, (unsigned char)((int *)&bp->b_paddr)[0]);
		out(mt_prt_addr[CTL(m)]+MTADRL, ((int *)&bp->b_paddr)[1]);
		if (B_SIZE(bp))
			switch (bp->b_error & ~SWAP) {
			case READ:
			case WRITE:
			case 0x14:
			case WRITE|HIDENS:
			case 0x54:
				out(mt_prt_addr[CTL(m)]+MTCNT, min(bp->b_resid, B_SIZE(bp)));
				break;
			default:
				out(mt_prt_addr[CTL(m)]+MTCNT, bp->b_resid);
			}
		else
			out(mt_prt_addr[CTL(m)]+MTCNT, bp->b_bcount);
		break;
	default:
		out(mt_prt_addr[CTL(m)]+MTCNT, 1);
	}
	out(mt_prt_addr[CTL(m)]+DRV(m)*2, bp->b_error);
	mt_flag++;
}

mtint(sp)
struct state *sp;
{
	register struct buf *qp;
	register struct buf *bp;
	register struct mt_info *ip;
	int ctl, unit, x1, m, id, st;	/* x1, x2: not used */
	int x2;

	mt_flag--;
	last_int_serv = MTINT;
	id = sp->s_eventid;
	ctl = (unsigned)((id & 0xff) - mt_intr_vec[0]) / 2;
	st = in(mt_prt_addr[ctl]+MTSTAT);
	unit = st & 7;
	ip = &mt_info[unit][ctl];
	qp = &mtqueue[unit][ctl];
	if (qp->b_bcount == NULL) {
		out(mt_prt_addr[ctl]+MTIACK, 0xffff);
		printf("mt: unexpected intrpt 0x%x ignored\n", sp->s_eventid);
		return;
	}
	qp->b_bcount--;
	evi();
	bp = qp->av_forw;
	m = minor(bp->b_dev);
	if ((st & 0x180) || (id & 0x200)) {
		ip->m_err = E_FATAL;
		RELEASE(m);
		goto done;
	}
	RELEASE(m);
	if ((st & 0x400) == 0) {
		ip->m_err = E_FATAL;
		goto done;
	}
	if (id & 0x4100) {
		ip->m_err = E_FATAL;
		goto done;
	}
	if (st & S_WPROT)
		ip->m_flag |= WPROT;
	if ((ip->m_flag & ATEOT) && !(st & S_EOT))
		ip->m_flag &= ~ATEOT;
	if (st & S_BOT) {
		ip->m_flag |= ATBOT;
		ip->m_file = 0;
	} else
		ip->m_flag &= ~ATBOT;
	if ((ip->m_flag & ATEOF) && !(st & S_EOF))
		ip->m_flag &= ~ATEOF;
	switch (bp->b_error & ~SWAP) {
	case READ:
		++ip->m_blk;
		if ((id & 0x3c00) || (st & 0x60)) {
			if (++qp->b_resid > 6) {
				if (id & 0x400)
					ip->m_err &= ~E_RETRY;
				else
					ip->m_err |= E_FATAL;
				bp->b_resid = ~in(mt_prt_addr[CTL(m)]+MTCNT);
				goto done;
			}
			ip->m_err |= E_RETRY;
			B_REP(bp) = 1;
			bp->b_error = SBB;
		} else if (st & S_EOF) {
			ip->m_blk--;
			ip->m_flag |= ATEOF;
			ip->m_err |= E_RETRY;
			B_REP(bp) = 1;
			bp->b_error = SBF;
		} else if (st & S_EOT) {
			ip->m_flag |= ATEOT;
			goto done;
		} else if (B_SIZE(bp)) {
			bp->b_resid -= B_SIZE(bp) - ~in(mt_prt_addr[CTL(m)]+MTCNT);
			if (bp->b_resid < B_SIZE(bp))
				goto done;
			bp->b_paddr += B_SIZE(bp);
		} else {
			bp->b_resid = ~in(mt_prt_addr[CTL(m)]+MTCNT);
			goto done;
		}
more:
		out(mt_prt_addr[ctl]+MTIACK, 0xffff);
		goto start;
	case WRITE:
	case 0x14:
	case WRITE|HIDENS:
	case 0x54:
		++ip->m_blk;
		ip->m_flag |= WRITTEN;
		if ((id & 0x3800) || (st & 0x20)) {
			if (++qp->b_resid > 6 && (ip->m_flag & BLKDEV)) {
				ip->m_err |= E_FATAL;
				goto done;
			}
			switch (bp->b_error & ~SWAP) {
			case WRITE:
				ip->m_err |= E_WR;
				break;
			case 0x14:
				ip->m_err |= E_W14;
				break;
			case WRITE|HIDENS:
				ip->m_err |= E_WRHI;
				break;
			case 0x54:
				ip->m_err |= E_W54;
				break;
			}
			B_REP(bp) = 1;
			bp->b_error = SBB;
			goto more;
		}
		if (st & 0x8000) {
			ip->m_err |= 8|E_FATAL;
			goto done;
		}
		if (st & S_EOT) {
			ip->m_flag |= ATEOT;
			if (B_SIZE(bp))
				B_REP(bp) = (bp->b_bcount - bp->b_resid) / B_SIZE(bp) + 1;
			else
				B_REP(bp) = 1;
			ip->m_err |= E_EOT;
			bp->b_error = SBB;
			goto more;
		}
		if (B_SIZE(bp)) {
			bp->b_resid -= B_SIZE(bp) - ~in(mt_prt_addr[CTL(m)]+MTCNT);
			if (bp->b_resid >= B_SIZE(bp)) {
				bp->b_paddr += B_SIZE(bp);
				goto more;
			}
		} else
			bp->b_resid = ~in(mt_prt_addr[CTL(m)]+MTCNT);
		ip->m_last = ip->m_blk;
		goto done;
	case WEOF:
	case WEOF|HIDENS:
		if ((id & 0x3800) || (st & 0x20))
			if (++qp->b_resid > 6 && (ip->m_flag & BLKDEV)) {
				ip->m_err |= ((bp->b_error & ~SWAP) == WEOF ? E_WF : E_WFHI) | E_FATAL;
				goto done;
			}
		if (st & 0x8000)
			ip->m_err |= 8|E_FATAL;
		goto done;
	case SFB:
		++ip->m_blk;
		--B_REP(bp);
		if (st & S_EOT) {
			ip->m_flag |= ATEOT;
			bp->b_error = SBB;
			B_REP(bp) = 1;
			goto more;
		}
		if (st & S_EOF) {
			ip->m_blk--;
			ip->m_flag |= ATEOF;
			B_REP(bp) = 0;
			ip->m_err |= E_FMARK;
			B_REP(bp) = 1;
			bp->b_error = SBF;
			goto more;
		}
		if (B_REP(bp))
			goto more;
		if (bp == &mt_sp_cmd[unit][ctl])
			goto done;
		if (bp->b_flags & B_READ)
			bp->b_error = READ;
		else
			bp->b_error = DENS(m) ? WRITE|HIDENS : WRITE;
		goto more;
	case SFF:
		ip->m_last = 0;
		ip->m_blk = 0;
		if (st & S_EOT)
			ip->m_flag |= ATEOT;
		if (!(st & S_EOF)) {
			ip->m_err |= E_FATAL;
			goto done;
		}
		--B_REP(bp);
		if (ip->m_err & E_BACK) {
			bp->b_error = SBB;
			ip->m_err &= ~E_BACK;
			goto done;
		}
		++ip->m_file;
		if (B_REP(bp) == 0)
			goto done;
		goto more;
	case SBF:
		--B_REP(bp);
		if (st & S_BOT) {
			ip->m_flag |= ATBOT;
			ip->m_file = 0;
			B_REP(bp) = 0;
		}
		if (ip->m_err & E_RETRY) {
			bp->b_error = 0;
			ip->m_err &= ~E_RETRY;
			goto done;
		}
		if (ip->m_err & E_FMARK) {
			bp->b_error = SFB;
			ip->m_err &= ~E_FMARK;
			goto done;
		}
		--ip->m_file;
		if (B_REP(bp))
			goto more;
		ip->m_last = 0;
		ip->m_blk = 0;
		goto done;
	case 5:
		++ip->m_blk;
		if (st & S_EOT)
			ip->m_flag |= ATEOT;
		goto done;
	case ERASE:
		if (st & S_EOT) {
			ip->m_flag |= ATEOT;
			bp->b_error = DENS(m) ? WEOF|HIDENS : WEOF;
			goto more;
		}
		if (bp == &mt_sp_cmd[unit][ctl])
			goto done;
		switch (ip->m_err & (E_WR|E_WRHI|E_WF|E_WFHI)) {
		case E_WR:
			bp->b_error = WRITE;
			ip->m_err &= ~E_WR;
			break;
		case E_WRHI:
			bp->b_error = WRITE|HIDENS;
			ip->m_err &= ~E_WRHI;
			break;
		case E_WF:
			bp->b_error = WEOF;
			ip->m_err &= ~E_WF;
			break;
		case E_WFHI:
			bp->b_error = WEOF|HIDENS;
			ip->m_err &= ~E_WFHI;
			break;
		}
		goto more;
	case SBB:
		--ip->m_blk;
		--B_REP(bp);
		if (st & S_BOT) {
			B_REP(bp) = 0;
			ip->m_flag |= ATBOT;
			ip->m_blk = 0;
			ip->m_file = 0;
			goto done;
		}
		if (st & S_EOF) {
			ip->m_flag |= ATEOF;
			B_REP(bp) = 0;
			ip->m_blk = 0;
			ip->m_err |= E_BACK;
			B_REP(bp) = 1;
			bp->b_error = SFF;
			goto more;
		}
		if (B_REP(bp))
			goto more;
		if (bp == &mt_sp_cmd[unit][ctl])
			goto done;
		if (ip->m_flag & BLKDEV) {
			if (bp->b_flags & B_READ) {
				ip->m_err &= ~E_RETRY;
				bp->b_error = READ;
			} else if (ip->m_err & E_WRHI) {
				ip->m_err &= ~E_WRHI;
				bp->b_error = WRITE|HIDENS;
			} else {
				ip->m_err &= ~E_WRHI;
				bp->b_error = WRITE;
			}
			goto more;
		}
		if (ip->m_err & E_RETRY) {
			bp->b_error = READ;
			ip->m_err &= ~E_RETRY;
			goto more;
		}
		if (ip->m_err & (E_WR|E_WRHI|E_WF|E_WFHI)) {
			bp->b_error = ERASE;
			goto more;
		}
		if (ip->m_err & E_EOT) {
			bp->b_flags |= B_ERROR;
			bp->b_error = ENXIO;
			bp->b_error = DENS(m) ? WEOF|HIDENS : WEOF;
		}
		goto more;
	case REWIND:
		goto done;
	}
done:
	ip->m_err &= 8|E_EOT|E_FATAL;
	qp->b_resid = 0;
	out(mt_prt_addr[ctl]+MTIACK, 0xffff);
	bp->b_flags |= B_DONE;
start:
	mtstart(qp);
}

chkstat(bp)
struct buf *bp;
{
	wakeup(bp);
}

mtread(dev)
dev_t dev;
{
	if (second == 0) {
		second = 1;
		physio(mtstrategy, &rmtbuf[DRV(minor(dev))][CTL(minor(dev))], dev, B_READ);
	} else {
		second = 0;
		physio(mtstrategy, &rmtbuf2[DRV(minor(dev))][CTL(minor(dev))], dev, B_READ);
	}
}

mtwrite(dev)
dev_t dev;
{
	if (second == 0) {
		second = 1;
		physio(mtstrategy, &rmtbuf[DRV(minor(dev))][CTL(minor(dev))], dev, B_WRITE);
	} else {
		second = 0;
		physio(mtstrategy, &rmtbuf2[DRV(minor(dev))][CTL(minor(dev))], dev, B_WRITE);
	}
}
