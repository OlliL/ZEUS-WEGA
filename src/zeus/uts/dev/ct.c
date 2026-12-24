char ctwstr[] = "@[$]ct.c		Rev : 4.13 	08/01/84 10:44:59";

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
#include <sys/ct.h>

/* minor device: rrrrrrrr = R..DDTTT: no rewind, drive, track (4: any) */
#define CTUNIT(d)	((minor(d) >> 3) & 3)
#define CTTRK	7
#define ANYTRK	4
#define NOREW	0x80
#define NCT	4

/* registers of the controller, relative to ctioaddr */
#define CTSTAT	0		/* status; at the start: interrupt vector */
#define CTCMD	2		/* command, count << 8		*/
#define CTADRL	4		/* physical address		*/
#define CTADRH	6
#define CTCNT	8		/* byte count, the rest of it	*/
#define CTERR	10		/* status of the drive		*/
#define CTDONE	12		/* blocks or files done << 8	*/
#define CTCTL	14

/* commands (b_error of the buffer) */
#define READ	1
#define WRITE	2
#define REWIND	3
#define FBLK	4
#define BBLK	5
#define FFILE	6
#define BFILE	7
#define WFILE	8
#define LOAD	9
#define UNLOAD	10
#define SELECT	11
#define SETUP	12
#define ERASE	13
#define TRACK	14
#define THREADS	15

struct ctuinfo {
	char	ct_flag;
	int	ct_err;
	unsigned	ct_blk;		/* block of the file		*/
	unsigned	ct_last;	/* the last block written	*/
	unsigned	ct_file;
	int	ct_trk;
} ctuinfo[NCT];

/* ct_flag */
#define OPEN	1
#define WOPEN	2
#define TRKSEL	4
#define WPROT	8
#define ATEND	0x10
#define ROPEN	0x20
#define WRITTEN	0x40

struct buf ctctab;		/* queue: b_bcount active, b_resid tries */
struct buf rctbuf[NCT];
struct buf ctcmbuf;

/* b_flags of ctctab */
#define INIT	1
#define THREAD	4
#define SELDRV	8
#define SELTHR	0x10

extern unsigned ctioaddr;
extern ctvec;
extern ct_flag;
extern last_int_serv;
int ctstrategy();

ctopen(dev, flag)
dev_t dev;
{
	register unsigned m;
	register unit;
	register struct buf *tp;
	register struct ctuinfo *cp;

	m = minor(dev);
	unit = (m >> 3) & 3;
	if ((m & CTTRK) > ANYTRK) {
		u.u_deverr = 1;
		u.u_error = ENXIO;
		return;
	}
	tp = &ctctab;
	if (!(tp->b_flags & INIT)) {
		out(ctioaddr+CTSTAT, ctvec);
		out(ctioaddr+CTCTL, 3);
		tp->b_flags |= INIT;
	}
	cp = &ctuinfo[unit];
	if (cp->ct_flag & OPEN) {
		u.u_deverr = 3;
		u.u_error = ENXIO;
		return;
	}
	cp->ct_flag |= OPEN;
	if (flag & FWRITE)
		cp->ct_flag |= WOPEN;
	if (flag & FREAD)
		cp->ct_flag |= ROPEN;
	ctcommand(dev, LOAD, 1);
	if (cp->ct_err == 5) {
		u.u_deverr = 5;
bad:
		u.u_error = ENXIO;
		cp->ct_flag = 0;
		cp->ct_err = 0;
		return;
	}
	if ((m & CTTRK) != ANYTRK) {
		cp->ct_flag |= TRKSEL;
		if ((m & CTTRK) != cp->ct_trk)
			ctcommand(dev, TRACK, m & CTTRK);
	}
	if ((flag & (FWRITE|FAPPEND)) && (cp->ct_flag & WPROT)) {
		ctcommand(dev, UNLOAD, 1);
		u.u_deverr = 4;
		goto bad;
	}
	ctcommand(dev, SETUP, THREADS);
	if (flag & FAPPEND)
		while (!(cp->ct_flag & ATEND))
			ctcommand(dev, FBLK, 255);
	cp->ct_last = 0;
	cp->ct_blk = 0;
	u.u_deverr = 0;
	u.u_error = 0;
}

ctclose(dev, flag)
dev_t dev;
{
	register struct ctuinfo *cp;
	int m;

	m = minor(dev);
	cp = &ctuinfo[(m >> 3) & 3];
	if ((cp->ct_flag & WOPEN) && (!(cp->ct_flag & ROPEN) || (cp->ct_flag & WRITTEN))) {
		ctcommand(dev, WFILE, 1);
		ctcommand(dev, ERASE, 20);
		ctcommand(dev, (m & NOREW) ? BBLK : UNLOAD, 1);
	} else
		ctcommand(dev, (m & NOREW) ? FFILE : UNLOAD, 1);
	if (!(m & NOREW))
		cp->ct_file = 0;
	cp->ct_flag = 0;
	cp->ct_err = 0;
	u.u_deverr = 0;
	u.u_error = 0;
}

ctioctl(dev, cmd, arg, mode)
register dev_t dev;
register cmd;
register unsigned arg;
{
	register unsigned save;
	register struct ctuinfo *cp;

	cp = &ctuinfo[CTUNIT(dev)];
	switch (cmd) {
	case ('c'<<8)|0:
		save = cp->ct_file;
		ctcommand(dev, FFILE, arg);
		u.u_r.r_val1 = cp->ct_file - save;
		break;
	case ('c'<<8)|1:
		save = cp->ct_file;
		ctcommand(dev, BFILE, arg);
		u.u_r.r_val1 = save - cp->ct_file;
		break;
	case ('c'<<8)|2:
		save = cp->ct_blk;
		ctcommand(dev, FBLK, arg);
		u.u_r.r_val1 = cp->ct_blk - save;
		break;
	case ('c'<<8)|3:
		save = cp->ct_blk;
		ctcommand(dev, BBLK, arg);
		u.u_r.r_val1 = save - cp->ct_blk;
		break;
	case ('c'<<8)|6:
		ctcommand(dev, REWIND, arg);
		u.u_r.r_val1 = cp->ct_blk;
		break;
	case ('c'<<8)|9:
		if (arg > cp->ct_blk)
			ctcommand(dev, FBLK, arg - cp->ct_blk);
		else if (arg < cp->ct_blk)
			ctcommand(dev, BBLK, cp->ct_blk - arg);
		u.u_r.r_val1 = cp->ct_blk;
		break;
	case ('c'<<8)|10:
		ctcommand(dev, WFILE, arg);
		u.u_r.r_val1 = cp->ct_blk;
		break;
	case ('c'<<8)|11:
		ctcommand(dev, ERASE, arg);
		u.u_r.r_val1 = cp->ct_blk;
		break;
	default:
		u.u_error = EINVAL;
		return;
	}
	if (cp->ct_err) {
		u.u_error = ENXIO;
		u.u_deverr = cp->ct_err;
	}
}

ctcommand(dev, cmd, count)
dev_t dev;
{
	register struct buf *bp;
	register struct ctuinfo *cp;
	int unit;

	unit = CTUNIT(dev);
	cp = &ctuinfo[unit];
	if (cp->ct_err == 5)
		return;
	bp = &ctcmbuf;
	dvi();
	while (bp->b_flags & B_BUSY) {
		bp->b_flags |= B_WANTED;
		sleep(bp, PRIBIO+1);
	}
	bp->b_flags |= B_BUSY;
	evi();
	bp->b_dev = dev;
	bp->b_error = cmd;
	bp->b_resid = count;
	bp->b_paddr = 0;
	ctstrategy(bp);
	iowait(bp);
	bp->b_error = 0;
	if (bp->b_flags & B_WANTED)
		wakeup(bp);
	bp->b_flags = 0;
}

ctstrategy(bp)
register struct buf *bp;
{
	register struct ctuinfo *cp;
	register struct buf *tp;

	if ((bp->b_paddr & 1) || ((bp->b_flags & B_READ) && (bp->b_bcount & 1))) {
		u.u_error = EFAULT;
		iodone(bp);
		return;
	}
	cp = &ctuinfo[CTUNIT(bp->b_dev)];
	if (cp->ct_err == 5) {
		bp->b_flags |= B_ERROR;
		bp->b_error = 5;
		iodone(bp);
		return;
	}
	tp = &ctctab;
	bp->av_forw = NULL;
	if (bp != &ctcmbuf) {
		bp->b_resid = 0;
		if (bp->b_flags & B_PHYS)
			bp->b_error = (bp->b_flags & B_READ) ? READ : WRITE;
		else
			bp->b_error = 0;
	}
	dvi();
	if (tp->av_forw == NULL)
		tp->av_forw = bp;
	else
		tp->av_back->av_forw = bp;
	tp->av_back = bp;
	evi();
	if (tp->b_bcount == NULL)
		ctstart();
}

ctstart()
{
	register struct buf *tp;
	register struct buf *bp;
	register struct ctuinfo *cp;
	long x1;		/* not used */
	int cmd, unit;

	tp = &ctctab;
	if ((bp = tp->av_forw) == NULL)
		return;
	tp->b_bcount++;
	cp = &ctuinfo[CTUNIT(bp->b_dev)];
	unit = CTUNIT(bp->b_dev);
	if (CTUNIT(tp->b_dev) != unit) {
		tp->b_flags |= SELDRV;
		out(ctioaddr+CTCMD, (unit << 8) | SELECT);
		ct_flag = 1;
		return;
	}
	if (((cp->ct_flag & TRKSEL) ? 1 : 0) != ((tp->b_flags & THREAD) ? 1 : 0)) {
		tp->b_flags |= SELTHR;
		out(ctioaddr+CTCMD, (((cp->ct_flag & TRKSEL) ? 1 : 0) << 8) | THREADS);
		ct_flag = 1;
		return;
	}
	if (bp->b_error == 0) {
		if ((bp->b_flags & B_READ) && cp->ct_last && bp->b_blkno >= cp->ct_last) {
			clrbuf(bp);
			tp->b_bcount = 0;
			bp->b_resid = bp->b_bcount;
			tp->av_forw = bp->av_forw;
			tp->b_resid = 0;
			bp->b_error = 0;
			iodone(bp);
			ctstart();
			return;
		}
		if (bp->b_blkno > cp->ct_blk) {
			bp->b_error = FBLK;
			bp->b_resid = bp->b_blkno - cp->ct_blk;
		} else if (bp->b_blkno < cp->ct_blk) {
			bp->b_error = BBLK;
			bp->b_resid = cp->ct_blk - bp->b_blkno;
		} else {
			bp->b_error = (bp->b_flags & B_READ) ? READ : WRITE;
			bp->b_resid = 0;
		}
	}
	switch (cmd = bp->b_error) {
	case READ:
	case WRITE:
		out(ctioaddr+CTADRL, (int)bp->b_paddr);
		out(ctioaddr+CTADRH, (int)(bp->b_paddr >> 8) & 0xff00);
		out(ctioaddr+CTCNT, bp->b_bcount);
		break;
	case FBLK:
	case BBLK:
	case FFILE:
	case BFILE:
		cmd |= min(bp->b_resid, 0xff) << 8;
		break;
	case SELECT:
	case SETUP:
	case TRACK:
		cmd |= bp->b_resid << 8;
		break;
	}
	out(ctioaddr+CTCMD, cmd);
	ct_flag = 1;
}

ctint(sp)
struct state *sp;
{
	register struct buf *tp;
	register struct buf *bp;
	register struct ctuinfo *cp;
	unsigned st, err;
	int done, cmd;

	ct_flag = 0;
	last_int_serv = CTINT;
	tp = &ctctab;
	if (tp->b_bcount == 0) {
		printf("ct: unexpected intrpt 0x%x ignored\n", sp->s_eventid);
		goto ret;
	}
	tp->b_bcount--;
	evi();
	bp = tp->av_forw;
	cp = &ctuinfo[CTUNIT(bp->b_dev)];
	if (tp->b_flags & SELDRV) {
		tp->b_flags &= ~SELDRV;
		tp->b_dev = bp->b_dev;
		goto start;
	}
	if (tp->b_flags & SELTHR) {
		tp->b_flags &= ~SELTHR;
		if (cp->ct_flag & TRKSEL)
			tp->b_flags |= THREAD;
		else
			tp->b_flags &= ~THREAD;
		goto start;
	}
	cmd = bp->b_error & 0xff;
	switch (cmd) {
	case READ:
	case WRITE:
		bp->b_resid = bp->b_bcount;
		break;
	case SETUP:
	case TRACK:
		bp->b_resid = 0;
		break;
	}
	bp->b_error = 0;
	st = in(ctioaddr+CTSTAT);
	err = in(ctioaddr+CTERR);
	done = (in(ctioaddr+CTDONE) >> 8) & 0xff;
	cp->ct_trk = (err >> 14) & 3;
	if (st & 0x400) {
		if (err & 1)
			cp->ct_err = 5;
		else if (err & 2)
			goto ok;
		else if (cmd == LOAD)
			goto fin;
		else if (err & 0x400)
			cp->ct_err = 6;
		else if (err & 0x100)
			cp->ct_err = 4;
		else if (err & 0x200) {
			if (cmd == BFILE)
				goto ok;
			cp->ct_err = 6;
		} else
			cp->ct_err = 0;
		bp->b_flags |= B_ERROR;
		goto fin;
	}
ok:
	if (err & 0x100)
		cp->ct_flag |= WPROT;
	switch (cmd) {
	case READ:
		if (((st & 0x800) && (err & 0x80) == 0) || (st & 0x2000) || (st & 0x4000)) {
			++cp->ct_blk;
			bp->b_flags |= B_ERROR;
			if (st & 0x800)
				cp->ct_err = 2;
			else
				cp->ct_err = 0;
			break;
		}
		if ((st & 0x800) && (err & 0x80)) {
			bp->b_flags |= B_ERROR;
			cp->ct_err = 7;
			bp->b_error = BBLK;
			bp->b_resid = 1;
			goto start;
		}
		bp->b_resid -= in(ctioaddr+CTCNT);
		++cp->ct_blk;
		break;
	case WRITE:
		if ((st & 0x800) || (st & 0x4000)) {
			if (++tp->b_resid > 1) {
				bp->b_flags |= B_ERROR;
				if (st & 0x800)
					cp->ct_err = 2;
				else
					cp->ct_err = 0;
				break;
			}
			bp->b_error = ERASE;
			bp->b_resid = tp->b_resid + 1;
			goto start;
		}
		bp->b_resid -= in(ctioaddr+CTCNT);
		cp->ct_last = ++cp->ct_blk;
		cp->ct_flag |= WRITTEN;
		break;
	case WFILE:
		if (st & 0x800) {
			if (++tp->b_resid > 1) {
				bp->b_flags |= B_ERROR;
				cp->ct_err = 2;
				break;
			}
			bp->b_error = ERASE;
			bp->b_resid = tp->b_resid;
			goto start;
		}
		cp->ct_flag |= WRITTEN;
		break;
	case FFILE:
		cp->ct_file += done;
		cp->ct_blk = 0;
		cp->ct_last = 0;
		if (err & 0x80) {
			bp->b_flags |= B_ERROR;
			cp->ct_err = 7;
			bp->b_error = BBLK;
			bp->b_resid = 1;
			goto start;
		}
		if (done)
			if (bp->b_resid -= done) {
				bp->b_error = FFILE;
				goto start;
			}
		break;
	case BFILE:
		cp->ct_file -= done;
		cp->ct_blk = 0;
		cp->ct_last = 0;
		if (cp->ct_err == 6)
			break;
		if (done)
			if (bp->b_resid -= done) {
				bp->b_error = BFILE;
				goto start;
			}
		break;
	case FBLK:
		cp->ct_blk += done;
		if (err & 0x80) {
			bp->b_flags |= B_ERROR;
			cp->ct_err = 7;
			bp->b_error = BBLK;
			bp->b_resid = 1;
			goto start;
		}
		if (err & 2) {
			cp->ct_flag |= ATEND;
			break;
		}
		if (done)
			if (bp->b_resid -= done) {
				bp->b_error = FBLK;
				goto start;
			}
		if (bp != &ctcmbuf && (bp->b_flags & B_ERROR) == 0) {
			bp->b_error = (bp->b_flags & B_READ) ? READ : WRITE;
			goto start;
		}
		break;
	case BBLK:
		cp->ct_blk -= done;
		if (done)
			if (bp->b_resid -= done) {
				bp->b_error = BBLK;
				goto start;
			}
		if (cp->ct_err == 7 && done == 1) {
			bp->b_error = FBLK;
			bp->b_resid = 1;
			goto start;
		}
		if (bp != &ctcmbuf && (bp->b_flags & B_ERROR) == 0) {
			bp->b_error = (bp->b_flags & B_READ) ? READ : WRITE;
			goto start;
		}
		break;
	case ERASE:
		if (--bp->b_resid) {
			bp->b_error = ERASE;
			goto start;
		}
		break;
	case REWIND:
		cp->ct_blk = 0;
		if (tp->b_resid == 0)
			break;
		if (bp == &ctcmbuf) {
			bp->b_error = WFILE;
			bp->b_resid = 1;
		} else
			bp->b_error = WRITE;
		goto start;
	}
fin:
	if (bp->b_flags & B_ERROR) {
		bp->b_error = cp->ct_err;
		if (cp->ct_err != 5)
			cp->ct_err = 0;
	}
	tp->av_forw = bp->av_forw;
	tp->b_resid = 0;
	iodone(bp);
start:
	ctstart();
ret:
	out(ctioaddr+CTCTL, 3);
}

ctread(dev)
dev_t dev;
{
	physio(ctstrategy, &rctbuf[CTUNIT(dev)], dev, B_READ);
}

ctwrite(dev)
dev_t dev;
{
	physio(ctstrategy, &rctbuf[CTUNIT(dev)], dev, B_WRITE);
}
