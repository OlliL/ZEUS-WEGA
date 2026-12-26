char mainwstr[] = "@[$]main.c\t\tRev : 4.14 \t08/28/84 15:52:45";

#include "sys/param.h"
#include "sys/signal.h"
#include "sys/state.h"
#include "sys/conf.h"
#include "sys/dir.h"
#include "sys/filsys.h"
#include "sys/file.h"
#include "sys/mount.h"
#include "sys/map.h"
#include "sys/utsname.h"
#include "sys/proc.h"
#include "sys/inode.h"
#include "sys/mmu.h"
#include "sys/buf.h"
#include "sys/s.out.h"
#include "sys/tty.h"
#include "sys/ioctl.h"
#include "sys/sysinfo.h"
#include "sys/systm.h"
#include "sys/user.h"
#include "sys/sched.h"


/*--------------------------------------- Vereinbarungen --------------------*/

extern int	Nbuf1, Nbuf2, Nbuf3, Nbuf4, Nbuf5, Nhbuf;
extern int	Nclist;
extern int	Maxmem;
extern char	utsysname[], utsnodename[], utsversion[];
extern int	rootdev;

extern char	version[], copyrit[], utsrelease[];

extern int	kclicks;
extern int	mmut;

struct chead cfreelist;

extern int	Nproc;
extern struct rq	run_q[];
extern int	fpp, fpe;
extern int	numterms;
extern unsigned char	hpcpu, cache;
extern int	eccmem;
extern struct fpstate	*fpstate;
#ifdef WEGA
extern struct vd_size	md_sizes[];
#endif
 
/* Konstanten */
#define SEGM_3C		0x3C
#define SEGM_3D		0x3D
#define SEGM_3F		0x3F000000


/*----------------------------------------- Funktionen ----------------------*/


/*---------------------------------------------------------------------------*/
/*
 * main
 */
/*---------------------------------------------------------------------------*/

main ()
{
static int	RST_FLAG	=0;

	register unsigned	i;
	register unsigned	j;
	register unsigned	n;
	register unsigned	k;
	register long		pa;
	char 			bt;
	struct   segd		sdr;
#ifdef ZEUS
	dev_t			dev;
#endif
	
	if (RST_FLAG++ != 0)
		panic("restart");

	printf ("--------------------------------------------------\
-----------------------------\n");

	printf ("%s%s", &version[4], &copyrit[0]);

	k=0;
	do {
		utsname.sysname[k] = utsysname[k];
		utsname.nodename[k] = utsnodename[k];
		utsname.version[k] = utsversion[k];
		utsname.release[k] = utsrelease[k];
		k++;
	} while (k<UTS_LENGTH);
	
	printf ("\nSystem:%s  \tNode:%s  \tRelease:%s  \tVersion:%s\n\n",
		&utsname.sysname[0], &utsname.nodename[0],
		&utsname.release[0], &utsname.version[0]);
	
#ifdef ZEUS
	if (fpp == 0 && fpe == 0)
		panic ("no floating point processor or emulator");

#endif
	printf ("number of users         = %d\n", numterms);
#ifdef ZEUS
	printf ("fpp                     = %x\n", fpp);
	if (hpcpu) {
		printf ("hpcpu                   = %d\n", hpcpu);
		printf ("cache                   = %d\n", cache);
	}
#endif
	printf ("size of user struct     = (%d/0x%x) bytes\n", 
						sizeof (u), sizeof (u));
	printf ("address of user struct  = 0x%X\n", &u);
	printf ("kernel memory size      = (%D/0x%X) bytes\n", 
					   ctob((long)kclicks),
					   ctob((long)kclicks));
	invsdrs ();

	sdr.sg_limit = 0xFF;
	sdr.sg_attr  = 0x02;
	loadsd (mmut, SEGM_3C, &sdr);
	loadsd (mmut, SEGM_3D, &sdr);	

	for (i=kclicks,j=0; ; i++){
		pa = ctob ((long)i);
		bt = 0;
		spbyte (pa, 0x19);
		fpbyte (pa, &bt);
		if (bt != 0x19) break;
		clearseg (i);
		j++;
		mfree (coremap, 1, i);
	}
#ifdef ZEUS
	eccinit();
#endif

	printf ("user memory size        = (%D/0x%X) bytes\n",
					 ctob ((long)j), ctob ((long)j));
#ifdef ZEUS
	printf ("type of memory          = %s\n", eccmem ? "ecc" : "parity");
	printf ("default boot device     = ");
	switch ((in(SCR) >> 6) & 3) {
	case 1:
		printf ("smd\n");
		break;
	case 2:
		printf ("md\n");
		break;
	case 3:
		printf ("zd\n");
		break;
	default:
		printf ("BAD CONFIGURATION SWITCH SETTING\n");
		for (;;);
	}
#else
	printf ("file system /usr        = offset %D, %D blocks\n",
		md_sizes[0].vd_blkoff, md_sizes[0].vd_nblocks);
	printf ("swap space              = offset %D, %D blocks\n",
		md_sizes[1].vd_blkoff, md_sizes[1].vd_nblocks);
	printf ("file system /           = offset %D, %D blocks\n",
		md_sizes[2].vd_blkoff, md_sizes[2].vd_nblocks);
	printf ("file system /tmp        = offset %D, %D blocks\n",
		md_sizes[3].vd_blkoff, md_sizes[3].vd_nblocks);
	printf ("file system /z          = offset %D, %D blocks\n",
		md_sizes[4].vd_blkoff, md_sizes[4].vd_nblocks);
#endif
	printf ("--------------------------------------------------\
-----------------------------\n\n");

	maxmem = j;
	umemory = j;
	if (Maxmem < maxmem)
		maxmem = Maxmem;

	proc[0].p_addr = kclicks - USIZE;
	proc[0].p_size = USIZE;
	proc[0].p_stat = SRUN;
	proc[0].p_flag |= SLOAD | SSYS;
	proc[0].p_nice = NZERO;
	proc[0].p_rqh = &run_q[1];

	u.u_procp = &proc[0];
	u.u_cmask = CMASK;
	u.u_segmented =0;
#ifdef ZEUS
	fpstate = &u.u_fpstate;
#endif

	clkstart();
	ihinit();
	cinit();
	binit();

#ifdef ZEUS
	switch ((in(SCR) >> 6) & 3) {
	case 2:
		dev = makedev(10, 0);
		break;
	case 3:
		dev = makedev(0, 0);
		break;
	case 1:
		dev = makedev(8, 0);
		break;
	default:
		panic ("Invalid boot device configured");
	}
	boot = 1;
	(*bdevsw[major(dev)].d_open)(dev, 1);
	(*bdevsw[major(dev)].d_close)(dev, 1);
	boot = 0;
	if (u.u_error == ENODEV) {
		switch ((in(SCR) >> 6) & 3) {
		case 2:
			printf ("MD ");
			break;
		case 3:
			printf ("ZD ");
			break;
		case 1:
			printf ("SMD ");
			break;
		}
		printf ("driver not included\n");
		for (;;);
	}
#endif
	(*bdevsw[major(swapdev)].d_open)(swapdev, 2);
	(*bdevsw[major(pipedev)].d_open)(pipedev, 2);
	schedinit();
	iinit();
#ifdef ZEUS
	if (fpp)
		fppinit();
#endif
#ifdef WEGA
	hwprobe();
#endif

	mfree (swapmap, nswap, 1);
	swplo--;

	(rootdir = iget (rootdev, (ino_t)ROOTINO))->i_flag &= ~ILOCK;
	u.u_cdir = iget (rootdev, (ino_t)ROOTINO);
	u.u_cdir->i_flag &= ~ILOCK;

	u.u_rdir = NULL;
	u.u_stakseg = 0x007f;

#ifdef INET
	netstart ();
#endif
	if (newproc() != 0) {
		expand (USIZE + btoc (szicode));
		estabur (0, btoc (szicode), 0, 1);
		((char *)icode)[bfoff] = manboot ? 's' : 'm';
		copyout (icode, SEGM_3F, szicode);
		return;
	}
#ifdef INET
	if (newproc() != 0) {
		u.u_procp->p_flag |= SSYS;
		netproc ();		/* does not return */
	}
#endif
	sched ();
}


/*---------------------------------------------------------------------------*/
/*
 * iinit
 * Eroeffnen und mounten des root-file-Systems
 */
/*---------------------------------------------------------------------------*/

iinit ()
{
	register struct buf	*cp, *bp;
	register struct filsys 	*fp;
#ifdef WEGA
	extern long gettime();
#endif

	(*bdevsw[major(rootdev)].d_open)(rootdev,1);
	bp = bread(rootdev, SUPERB);

	cp = geteblk();
	if (u.u_error != 0)
		panic ("iinit");

	bcopy (bp->b_un.b_addr, cp->b_un.b_addr, sizeof(struct filsys));
	brelse(bp);

	mount[0].m_bufp = cp;
	mount[0].m_dev = rootdev;
	mount[0].m_flags = MINUSE;

	fp = cp->b_un.b_filsys;
	fp->s_flock = 0;
	fp->s_ilock = 0;
	fp->s_ronly = 0;
#ifdef WEGA
	if ((time = gettime()) == 0)	/* the clock module */
#endif
	time = fp->s_time;
}



/*---------------------------------------------------------------------------*/
/*
 * binit
 * Initialisierung des Device-Puffer-Bereichs
 */
/*---------------------------------------------------------------------------*/

binit ()
{
	register struct buf *bp;
	register struct buf *dp;
	register int i;
	struct bdevsw *bdp;

	bfreelist.av_back = &bfreelist;
	bfreelist.av_forw = &bfreelist;
	bfreelist.b_back  = &bfreelist;
	bfreelist.b_forw  = &bfreelist;

	for (i = 0; i < Nbuf1; ++i) {
		bp = &buf1[i];
		bp->b_dev = NODEV;
		bp->b_un.b_addr = buffer1[i];
		bp->b_paddr = physaddr(buffer1[i]);
		bp->b_back = &bfreelist;
		bp->b_forw = bfreelist.b_forw;
		bfreelist.b_forw->b_back = bp;
		bfreelist.b_forw = bp;
		bp->b_flags = B_BUSY;
		brelse (bp);
	}
	for (i = 0; i < Nbuf2; ++i) {
		bp = &buf2[i];
		bp->b_dev = NODEV;
		bp->b_un.b_addr = buffer2[i];
		bp->b_paddr = physaddr(buffer2[i]);
		bp->b_back = &bfreelist;
		bp->b_forw = bfreelist.b_forw;
		bfreelist.b_forw->b_back = bp;
		bfreelist.b_forw = bp;
		bp->b_flags = B_BUSY;
		brelse (bp);
	}
	for (i = 0; i < Nbuf3; ++i) {
		bp = &buf3[i];
		bp->b_dev = NODEV;
		bp->b_un.b_addr = buffer3[i];
		bp->b_paddr = physaddr(buffer3[i]);
		bp->b_back = &bfreelist;
		bp->b_forw = bfreelist.b_forw;
		bfreelist.b_forw->b_back = bp;
		bfreelist.b_forw = bp;
		bp->b_flags = B_BUSY;
		brelse (bp);
	}
	for (i = 0; i < Nbuf4; ++i) {
		bp = &buf4[i];
		bp->b_dev = NODEV;
		bp->b_un.b_addr = buffer4[i];
		bp->b_paddr = physaddr(buffer4[i]);
		bp->b_back = &bfreelist;
		bp->b_forw = bfreelist.b_forw;
		bfreelist.b_forw->b_back = bp;
		bfreelist.b_forw = bp;
		bp->b_flags = B_BUSY;
		brelse (bp);
	}
	for (i = 0; i < Nbuf5; ++i) {
		bp = &buf5[i];
		bp->b_dev = NODEV;
		bp->b_un.b_addr = buffer5[i];
		bp->b_paddr = physaddr(buffer5[i]);
		bp->b_back = &bfreelist;
		bp->b_forw = bfreelist.b_forw;
		bfreelist.b_forw->b_back = bp;
		bfreelist.b_forw = bp;
		bp->b_flags = B_BUSY;
		brelse (bp);
	}

	nblkdev = 0;

	for (bdp = bdevsw; bdp->d_open != 0; bdp++)
		nblkdev++;

	for (i = 0; i < Nhbuf; ++i) 
		hbuf[i].b_forw = hbuf[i].b_back = (struct buf *)&hbuf[i];
}

/*---------------------------------------------------------------------------*/
/*
 * cinit
 */
/*---------------------------------------------------------------------------*/

cinit ()
{
	register int		ccp;
	register struct cblock	*cp;
	register struct cdevsw	*cdp;

	for (ccp=0,cp=cfree; ccp<Nclist; ccp++,cp++){
		cp->c_next = cfreelist.c_next;
		cfreelist.c_next = cp;
	}

	cfreelist.c_size = CLSIZE;

	nchrdev = 0;
	for (cdp=cdevsw; cdp->d_open!=0; cdp++) nchrdev++;
}


/*---------------------------------------------------------------------------*/
/*
 * schedinit
 * Verketten der freien Elemente der run queue
 */
/*---------------------------------------------------------------------------*/

schedinit ()
{
	register struct rq	*rp;

	rp = run_q;
	rp->rq_nxt = rp + 2;
	for (rp += 2; rp < &run_q[Nproc]; rp++) {
		rp->rq_prev = rp - 1;
		rp->rq_nxt = rp + 1;
	}
	run_q[2].rq_prev = run_q;
	run_q[Nproc].rq_nxt = 0;
}


#ifdef ZEUS
/*---------------------------------------------------------------------------*/
/*
 * fppinit
 */
/*---------------------------------------------------------------------------*/

fppinit ()
{
	long	syscon;

	syscon = ((long)ffppsyscon() & 0xffffe100L) | 0x80fcL;
	sfppsyscon (syscon);
}
#endif
