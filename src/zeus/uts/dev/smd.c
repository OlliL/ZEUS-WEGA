char smdwstr[] = "@[$]smd.c	Rev : 4.13	06/14/84 19:49:49";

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

/* bits of the status register */
#define SMDBUSY	1
#define SMDINTR	4

#define SMDRAW	2		/* major number of the raw device */
#define NSMD	4
#define PKTDONE	4		/* status of a packet		*/
#define SMDSIZE	0x6400		/* ioctl: the size of the drive	*/

/* the place on the disk, worked out by smdstrategy */
#define b_smdsec	b_error

static int nsmd = NSMD;
static int nsmdvd = NSMD*MAXFS;

struct vd_size smdlayout[NSMD][MAXFS];
struct opn_tbl vd_smd[NSMD] = {
	0, 0, vd_dflt,
	0, 0, vd_dflt,
	0, 0, vd_dflt,
	0, 0, vd_dflt
};

static struct {
	int	d_hd;		/* heads			*/
	int	d_sec;		/* sectors of a track		*/
	int	d_spc;		/* sectors of a cylinder	*/
	int	d_online;
	unsigned long	d_size;	/* sectors of the drive		*/
} smddrive[NSMD] = {0};

static struct buf rsmdbuf = {0};
extern struct iostat hpstat[];
extern union iobusy hpbusy;
static struct iobuf smdtab[NSMD] = {0};
/* the table the controller reads: status and address of every packet */
static struct {
	int	i_stat[NSMD];
	unsigned long	i_addr[NSMD];
} smddsp = {0};

static struct packet {
	struct bytes {
		char	b_hi;
		char	b_lo;
	} p_cmd;
	int	p_st;
	int	p_sb;
	struct bytes	p_ds;
	int	p_ct;
	int	p_ah;
	int	p_al;
	int	p_un;
	int	p_cy;
	int	p_hd;
	int	p_vs;
	int	p_sc;
	int	p_of;
	int	p_x[3];
} pkt[NSMD] = {0};

static struct buf *smdnext[NSMD] = {0};

extern unsigned smdioaddr;
extern unsigned smdintv;
extern smd_flag;
extern smdcount;
extern eccount, rtcount, rzcount;
extern last_int_serv;
int smdstrategy();

smdopen(dev, flag)
dev_t dev;
{
	static int first = 0;
	int i, unit, code;
	unsigned long pa;

	if (minor(dev) >= nsmdvd) {
		u.u_error = ENXIO;
		return;
	}
	if (first == 0) {
		for (i = 0; i < nsmd; i++) {
			smdtab[i].b_actf = smdtab[i].b_actl = (struct buf *)&smdtab[i];
			smdtab[i].b_active = 0;
			smdnext[i] = (struct buf *)&smdtab[i];
		}
		out(smdioaddr, 0x80);
		while (in(smdioaddr) & SMDBUSY)
			;
		for (i = 0; i < NSMD; i++) {
			smddsp.i_stat[i] = 0;
			smddsp.i_addr[i] = physaddr(&pkt[i]);
		}
		pa = physaddr(&smddsp);
		for (i = 0; i < 3; i++) {
			unit = (int)((pa & 0xffL) << 8);
			unit |= i+4;
			pa >>= 8;
			out(smdioaddr, unit);
			while (in(smdioaddr) & SMDBUSY)
				;
		}
		out(smdioaddr, (smdintv << 8) | 7);
		while (in(smdioaddr) & SMDBUSY)
			;
		out(smdioaddr, 1);
		while (in(smdioaddr) & SMDBUSY)
			;
		for (i = 0; i < nsmd; i++) {
			pkt[i].p_un = i;
			pkt[i].p_cmd.b_lo = 0xf;
			smddsp.i_stat[i] = 1;
			out(smdioaddr, 0x28);
			while (!((code = in(smdioaddr)) & SMDINTR))
				;
			unit = (code >> 14) & 3;
			code = (code >> 8) & 0x3f;
			if (smddsp.i_stat[unit] == PKTDONE || code == 3)
				goto size;
			printf("Cannot size smd %d; packet != DONE\n", unit);
offline:
			smddrive[unit].d_online = 0;
next:
			out(smdioaddr, 0x40);
		}
		first++;
	}
	if (!VD_ACTIVE(vd_smd, dev))
		if (b0rd((dev & UNMASK) | (SMDRAW << 8), vd_smd, smdstrategy, smdlayout[DSK_UNIT(dev)]))
			return;
	if (major(dev) == SMDRAW) {
		VD_RAWOPEN(vd_smd, dev);
		return;
size:
		/* the drive has answered: its size out of the packet */
		smddsp.i_stat[unit] = 0;
		if (smdchk(code, unit, 0))
			goto offline;
		smddrive[unit].d_hd = pkt[unit].p_hd;
		smddrive[unit].d_sec = pkt[unit].p_sc;
		smddrive[unit].d_spc = pkt[unit].p_hd * pkt[unit].p_sc;
		smddrive[unit].d_size = (unsigned long)(unsigned)pkt[unit].p_hd *
			(unsigned)pkt[unit].p_sc * (unsigned)pkt[unit].p_cy;
		smddrive[unit].d_online = 1;
		goto next;
	}
	VD_BLKOPEN(vd_smd, dev);
}

smdclose(dev, flag)
dev_t dev;
{
	if (major(dev) == SMDRAW)
		VD_RAWCLOSE(vd_smd, dev);
	else
		VD_BLKCLOSE(vd_smd, dev);
	if (!VD_ACTIVE(vd_smd, dev))
		VD_RESET(vd_smd, dev);
}

smdioctl(dev, cmd, arg)
register dev_t dev;
register cmd;
register arg;
{
	int unit;

	unit = DSK_UNIT(dev);
	switch (cmd) {
	case SMDSIZE:
		if (smddrive[unit].d_online)
			u.u_r.r_val1 = smddrive[unit].d_size >> 11;
		else
			u.u_error = ENODEV;
		break;
	default:
		u.u_error = EINVAL;
	}
}

smdstrategy(bp)
register struct buf *bp;
{
	register struct buf *ptr;
	unsigned long pos;
	daddr_t bn;
	register unit;

	if ((bp->b_paddr & 1) || (bp->b_bcount & 1)) {
		u.u_error = EFAULT;
		iodone(bp);
		return;
	}
	bn = bp->b_blkno + (((long)bp->b_bcount+BSIZE-1)>>BSHIFT);
	if (minor(bp->b_dev) >= nsmdvd || bn > VD_SIZ(vd_smd, bp->b_dev)) {
bad:
		bp->b_flags |= B_ERROR;
		bp->b_error = 0;
		iodone(bp);
		return;
	}
	unit = DSK_UNIT(bp->b_dev);
	if (smddrive[unit].d_online == 0) {
		bp->b_flags |= B_ERROR;
		bp->b_error = 0;
		iodone(bp);
		return;
	}
	if (bn + VD_OFF(vd_smd, bp->b_dev) > smddrive[unit].d_size)
		goto bad;
	pos = bp->b_blkno + VD_OFF(vd_smd, bp->b_dev);
	bp->b_resid = bp->b_bcount;
	dskparm(smddrive[unit].d_spc, smddrive[unit].d_sec, pos,
		&((int *)&bp->b_pblkno)[1], &((int *)&bp->b_pblkno)[0], &bp->b_smdsec);

	dvi();
	/* from the end, where most blocks belong: with a long queue the interrupts were off too long for a line at 19200 baud (issue #906) */
	for (ptr = smdtab[unit].b_actl; ptr != (struct buf *)&smdtab[unit]; ptr = ptr->av_back)
		if (((unsigned *)&bp->b_pblkno)[1] >= ((unsigned *)&ptr->b_pblkno)[1])
			break;
	ptr = ptr->av_forw;
	bp->av_forw = ptr;
	(bp->av_back = ptr->av_back)->av_forw = bp;
	ptr->av_back = bp;
	if (smdnext[unit] == (struct buf *)&smdtab[unit])
		smdnext[unit] = bp;
	evi();
	if (smdtab[unit].b_active == 0)
		smdstart(unit);
}

smdstart(unit)
register unit;
{
	register struct buf *bp;
	register struct iostat *hp;

	if ((bp = smdnext[unit]) == (struct buf *)&smdtab[unit])
		return;
	if (smdtab[unit].b_active) {
		printf("smd: unit %d marked as busy\n", unit);
		return;
	}
	smdtab[unit].b_active = 1;
	hpbusy.io_drive[unit] = 1;
	hp = &hpstat[unit];
	hp->io_ops++;
	if (smdtab[unit].b_errcnt == 0)		/* not for a repetition */
		hp->io_blks += (((long)bp->b_bcount & 0xffffL)+BSIZE-1)>>BSHIFT;
	pkt[unit].p_hd = ((int *)&bp->b_pblkno)[0];
	pkt[unit].p_cy = ((int *)&bp->b_pblkno)[1];
	pkt[unit].p_sc = bp->b_smdsec;
	pkt[unit].p_al = ((int *)&bp->b_paddr)[1];
	pkt[unit].p_ah = ((int *)&bp->b_paddr)[0];
	pkt[unit].p_ct = bp->b_bcount;
	pkt[unit].p_un = unit;
	pkt[unit].p_cmd.b_lo = (bp->b_flags & B_READ) ? 0xe : 0xa;
	smddsp.i_stat[unit] = 1;
	out(smdioaddr, 0x18);
	smdcount++;
	smd_flag = 1;
}

smdint(sp)
register struct state *sp;
{
	register struct buf *bp;
	register unit;
	int code;
	static int dir = 1;

	smd_flag = 0;
	last_int_serv = SMDINT;
	evi();
	unit = (sp->s_eventid >> 14) & 3;
	code = (sp->s_eventid >> 8) & 0x3f;
	if (unit >= nsmd) {
		printf("smd: invalid unit number %d\n", unit);
		smdcount--;
		goto done;
	}
	if (smdtab[unit].b_active) {
		smdtab[unit].b_active = 0;
		hpbusy.io_drive[unit] = 0;
	} else {
		printf("smd: unexpected intrpt, unit %d - ignored\n", unit);
		smdcount--;
		goto done;
	}
	if (code)
		if (++smdtab[unit].b_errcnt < 4) {
			smdcount--;
			goto start;
		}
	bp = smdnext[unit];
	if (smddsp.i_stat[unit] != PKTDONE && code != 3) {
		printf("Smd drive %d interrupted\n", unit);
		prdev("dispatch packet status != DONE\n", bp->b_dev);
		printf("dispatch packet status = 0x%x\n", smddsp.i_stat[unit]);
		bp->b_flags |= B_ERROR;
		prpack(unit);
	}
	smddsp.i_stat[unit] = 0;
	smdcount--;
	bp->b_resid = 0;
	if (smdchk(code, unit, 1))
		bp->b_flags |= B_ERROR;
	(bp->av_forw->av_back = bp->av_back)->av_forw = bp->av_forw;
	if ((smdnext[unit] = dir ? bp->av_forw : bp->av_back) == (struct buf *)&smdtab[unit]) {
		dir = !dir;
		smdnext[unit] = dir ? bp->av_forw : bp->av_back;
	}
	smdtab[unit].b_errcnt = bp->b_error = 0;
	iodone(bp);
start:
	smdstart(unit);
done:
	dvi();
	out(smdioaddr, 0x40);
}

smdchk(code, unit, flag)
register unit;
{
	struct buf *bp;
	int dev;

	bp = smdnext[unit];
	if (flag == 0)
		dev = unit << 8;
	else
		dev = bp->b_dev;
	switch (code) {
	case 0:
		if (flag == 0) {
			if (pkt[unit].p_sb & 1)
				eccount++;
			if ((pkt[unit].p_sb >> 1) & 1)
				rtcount++;
			if ((pkt[unit].p_sb >> 2) & 1)
				rzcount++;
		} else if ((pkt[unit].p_sb & 1) || ((pkt[unit].p_sb >> 1) & 1))
			printf("bn=%D\n", bp->b_blkno);
		return(0);
	case 1:
		prdev("Initialization error", dev);
		break;
	case 2:
		prdev("Sector overrun", dev);
		break;
	case 3:
		prdev("DMA memory error", dev);
		if (flag == 1)
			printf("b_paddr = 0x%X\n", bp->b_paddr);
		break;
	case 4:
		if (boot && (flag || unit))
			break;
		prdev("Select error", dev);
		printf("packet UN = %d\n", pkt[unit].p_un);
		break;
	case 5:
		prdev("Bad xfer count", dev);
		printf("packet CT = %d\n", pkt[unit].p_ct);
		break;
	case 6:
		prdev("Smd dual access busy", dev);
		break;
	case 7:
		prdev("Controller multiple rezero error", dev);
		break;
	case 8:
		prdev("SMD status error", dev);
		printf("packet DS = 0x%x\n", pkt[unit].p_ds);
		break;
	case 9:
		prdev("Odd DMA address", dev);
		if (flag == 1)
			printf("packet dma addr = 0x%X\n", bp->b_paddr);
		break;
	case 10:
		prdev("Pack overflow", dev);
		break;
	case 11:
		prdev("Power fail detected during xfer", dev);
		break;
	case 12:
		prdev("Undefined operation", dev);
		printf("packet CMD = 0x%x\n", pkt[unit].p_cmd);
		break;
	case 13:
		if (flag == 1)
			deverror(bp, 0, 0);
		else
			prdev("Unrecoverable data error", dev);
		break;
	case 14:
		prdev("Sector not found", dev);
		printf("packet SC = 0x%x\n", pkt[unit].p_sc);
		break;
	case 15:
		prdev("Write protect violation", dev);
		break;
	case 32:
	case 33:
	case 34:
	case 35:
	case 36:
	case 37:
	case 38:
	case 39:
	case 40:
		prdev("Timeout error", dev);
		printf("error = %d\n", code);
		break;
	default:
		prdev("Undefined reason for interrupting", dev);
		break;
	}
	if (flag == 0 && boot && unit == 0) {
		prpack(unit);
		panic("smd: error");
	} else if (flag)
		prpack(unit);
	return(1);
}

smdread(dev)
dev_t dev;
{
	physio(smdstrategy, &rsmdbuf, dev, B_READ);
}

smdwrite(dev)
dev_t dev;
{
	physio(smdstrategy, &rsmdbuf, dev, B_WRITE);
}

prpack(unit)
int unit;
{
	printf(" packet status : %x\n", smddsp.i_stat[unit]);
	printf("   cm   st   sb   ds   ct   ah   al   un   cy   hd   vs   sc   of\n");
	printf(" %x", *(int *)&pkt[unit].p_cmd);
	printf(" %x", pkt[unit].p_st);
	printf(" %x", pkt[unit].p_sb);
	printf(" %x", *(int *)&pkt[unit].p_ds);
	printf(" %x", pkt[unit].p_ct);
	printf(" %x", pkt[unit].p_ah);
	printf(" %x", pkt[unit].p_al);
	printf(" %x", pkt[unit].p_un);
	printf(" %x", pkt[unit].p_cy);
	printf(" %x", pkt[unit].p_hd);
	printf(" %x", pkt[unit].p_vs);
	printf(" %x", pkt[unit].p_sc);
	printf(" %x\n", pkt[unit].p_of);
}
