char zdwstr[] = "@[$]zd.c		Rev : 4.7	06/14/84 19:53:39";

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

/* registers of the controller, relative to zdioaddr */
#define ZDCMD	0		/* command			*/
#define ZDUNIT	1		/* unit				*/
#define ZDHEAD	2		/* head				*/
#define ZDCYLL	3		/* cylinder, low byte		*/
#define ZDCYLH	4		/* cylinder, high byte		*/
#define ZDSEC	5		/* sector; at the start: interrupt vector */
#define ZDCNTL	8		/* byte count / 2, low byte	*/
#define ZDCNTH	9		/* byte count / 2, high byte	*/
#define ZDADRL	10		/* physical address, low byte	*/
#define ZDADRM	11		/* physical address, middle byte */
#define ZDADRH	12		/* physical address, high byte	*/
#define ZDSTAT	16		/* status			*/

#define READY	0x80
#define DONE	8
#define REJECT	2

#define ZDRAW	32		/* major number of the raw device */
#define NZD	4
#define MAXCNT	0xfc00		/* the largest transfer		*/

static int nzd = NZD;
static int nzdvd = NZD*MAXFS;

struct vd_size zdlayout[NZD][MAXFS];
struct opn_tbl vd_zd[NZD] = {
	0, 0, vd_dflt,
	0, 0, vd_dflt,
	0, 0, vd_dflt,
	0, 0, vd_dflt
};

extern struct iostat hpstat[];
extern union iobusy hpbusy;
struct iobuf zdtab;
struct buf rzdbuf;
struct drive {
	int	d_cyl;
	char	d_head;
	char	d_sec;
	int	d_flag;
} drive[NZD];
int zd_spc[NZD];
char zd_bucket[6];
unsigned long addr;

static struct buf *zdnext = (struct buf *)&zdtab;

extern unsigned zdioaddr;
extern zdintv;
extern zd_flag;
extern last_int_serv;
int zdstrategy();

zdopen(dev, flag)
dev_t dev;
{
	static int first = 0;
	int i;

	if (first == 0) {
		first++;
		for (i = 0; i < nzd; i++) {
			drive[i].d_head = 3;
			drive[i].d_sec = 24;
		}
		addr = physaddr(drive);
		outb(zdioaddr+ZDADRL, (int)(addr & 0xff));
		outb(zdioaddr+ZDADRM, (int)(addr >> 8) & 0xff);
		outb(zdioaddr+ZDADRH, (int)(addr >> 16) & 0xff);
		polled_command(0x16);
		for (i = 0; i < nzd; i++)
			zd_spc[i] = drive[i].d_head * drive[i].d_sec;
		zdtab.b_actl = (struct buf *)&zdtab;
		zdtab.b_actf = (struct buf *)&zdtab;
		addr = physaddr(zd_bucket);
		out(zdioaddr+ZDUNIT, 0);
		out(zdioaddr+ZDSEC, zdintv);
		polled_command(12);
	}
	if (!VD_ACTIVE(vd_zd, dev))
		if (b0rd(dev & UNMASK, vd_zd, zdstrategy, zdlayout[DSK_UNIT(dev)]))
			return;
	if (major(dev) == ZDRAW)
		VD_RAWOPEN(vd_zd, dev);
	else
		VD_BLKOPEN(vd_zd, dev);
}

zdclose(dev, flag)
dev_t dev;
{
	if (major(dev) == ZDRAW)
		VD_RAWCLOSE(vd_zd, dev);
	else
		VD_BLKCLOSE(vd_zd, dev);
	if (!VD_ACTIVE(vd_zd, dev))
		VD_RESET(vd_zd, dev);
}

zdstrategy(bp)
register struct buf *bp;
{
	register struct buf *ptr;
	register unsigned blk;
	register unsigned cyl;
	int unit;

	if ((bp->b_paddr & 1) || (bp->b_bcount & 1)) {
		u.u_error = EFAULT;
		iodone(bp);
		return;
	}
	if (minor(bp->b_dev) >= nzdvd ||
	    bp->b_blkno + (((long)bp->b_bcount+BSIZE-1)>>BSHIFT) > VD_SIZ(vd_zd, bp->b_dev)) {
		bp->b_flags |= B_ERROR;
		bp->b_error = ENXIO;
		iodone(bp);
		return;
	}
	unit = DSK_UNIT(bp->b_dev);
	blk = (unsigned)bp->b_blkno + (unsigned)VD_OFF(vd_zd, bp->b_dev);
	cyl = bp->b_error = blk / zd_spc[unit];
	bp->b_resid = bp->b_bcount;

	dvi();
	/* from the end, where most blocks belong: with a long queue the interrupts were off too long for a line at 19200 baud (issue #906) */
	for (ptr = zdtab.b_actl; ptr != (struct buf *)&zdtab; ptr = ptr->av_back)
		if (cyl >= ptr->b_error)
			break;
	ptr = ptr->av_forw;
	bp->av_forw = ptr;
	(bp->av_back = ptr->av_back)->av_forw = bp;
	ptr->av_back = bp;
	if (zdnext == (struct buf *)&zdtab)
		zdnext = bp;
	evi();
	if (zdtab.b_active == 0)
		zdstart();
}

zdstart()
{
	register struct buf *bp;
	register unsigned blk;
	register unsigned n;
	register int unit;
	register struct iostat *hp;
	int cnt;

	if ((bp = zdnext) == (struct buf *)&zdtab)
		return;
	zdtab.b_active++;
	blk = (unsigned)bp->b_blkno + (unsigned)VD_OFF(vd_zd, bp->b_dev);
	if ((inb(zdioaddr+ZDSTAT) & READY) == 0)
		printf("zd: cntrlr may be busy\n");
	unit = DSK_UNIT(bp->b_dev);
	out(zdioaddr+ZDUNIT, unit);
	out(zdioaddr+ZDHEAD, (blk / drive[unit].d_sec) % drive[unit].d_head);
	out(zdioaddr+ZDCYLL, (n = blk / zd_spc[unit]) & 0xff);
	out(zdioaddr+ZDCYLH, (n >> 8) & 0xff);
	out(zdioaddr+ZDSEC, blk % drive[unit].d_sec);
	n = min(bp->b_resid, MAXCNT);
	hpbusy.io_drive[unit] = 1;
	hp = &hpstat[unit];
	hp->io_ops++;
	if (zdtab.b_errcnt == 0)	/* not for a repetition */
		hp->io_blks += (((long)n & 0xffffL)+BSIZE-1)>>BSHIFT;
	cnt = (n >> 1) & 0xff;
	out(zdioaddr+ZDCNTL, cnt);
	out(zdioaddr+ZDCNTH, ((n >> 1) >> 8) & 0xff);
	out(zdioaddr+ZDADRL, (int)bp->b_paddr & 0xfe);
	out(zdioaddr+ZDADRM, (int)(bp->b_paddr >> 8) & 0xff);
	out(zdioaddr+ZDADRH, (int)(bp->b_paddr >> 16) & 0xff);
	out(zdioaddr+ZDCMD, (bp->b_flags & B_READ) ? 0x21 : 0x22);
	zd_flag = 1;
}

zdint(sp)
register struct state *sp;
{
	register struct buf *bp;
	static int dir = 1;

	zd_flag = 0;
	last_int_serv = ZDINT;
	evi();
	if (zdtab.b_active == 0) {
		printf("zd: unexpected intrpt 0x%x ignored\n", sp->s_eventid);
		return;
	}
	zdtab.b_active = 0;
	bp = zdnext;
	hpbusy.io_drive[DSK_UNIT(bp->b_dev)] = 0;
	if ((sp->s_eventid & 0x100) == 0) {
		if ((bp->b_resid -= min(bp->b_resid, MAXCNT)) != 0) {
			bp->b_blkno += MAXCNT/BSIZE;
			bp->b_paddr += MAXCNT;
			zdtab.b_errcnt = 0;
			goto start;
		}
	} else {
		read_status(DSK_UNIT(bp->b_dev));
		if (zd_bucket[5] & 4) {
			outb(zdioaddr+ZDUNIT, DSK_UNIT(bp->b_dev));
			polled_command(0x13);
			read_status(DSK_UNIT(bp->b_dev));
			if (zd_bucket[5] & 1)
				panic("zd: defect mapping gone astray");
		}
		if (zdtab.b_errcnt)
			deverror(bp, sp->s_eventid, 0);
		polled_command(4);
		if (++zdtab.b_errcnt < 4)
			goto start;
		printf("zd: fatal error\n");
		bp->b_flags |= B_ERROR;
	}
	(bp->av_forw->av_back = bp->av_back)->av_forw = bp->av_forw;
	if ((zdnext = dir ? bp->av_forw : bp->av_back) == (struct buf *)&zdtab) {
		dir = !dir;
		zdnext = dir ? bp->av_forw : bp->av_back;
	}
	zdtab.b_errcnt = bp->b_error = 0;
	iodone(bp);
start:
	zdstart();
	dvi();
	out(zdioaddr+ZDSTAT, 0);
}

zdread(dev)
dev_t dev;
{
	physio(zdstrategy, &rzdbuf, dev, B_READ);
}

zdwrite(dev)
dev_t dev;
{
	physio(zdstrategy, &rzdbuf, dev, B_WRITE);
}

read_status(unit)
int unit;
{
	out(zdioaddr+ZDUNIT, unit);
	outb(zdioaddr+ZDADRL, (int)(addr & 0xffL));
	outb(zdioaddr+ZDADRM, (int)((addr >> 8) & 0xffL));
	outb(zdioaddr+ZDADRH, (int)((addr >> 16) & 0xffL));
	polled_command(3);
}

polled_command(cmd)
char cmd;
{
	outb(zdioaddr+ZDCMD, cmd);
	while ((inb(zdioaddr+ZDSTAT) & READY) == 0)
		;
	if (inb(zdioaddr+ZDSTAT) & REJECT) {
		printf("zd: command rejected : %x\n", (unsigned char)cmd);
		return(-1);
	}
	while ((inb(zdioaddr+ZDSTAT) & DONE) == 0)
		;
	return(0);
}
