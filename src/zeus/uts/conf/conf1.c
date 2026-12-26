char conf1wstr[] = "@[$]conf1.c		Rev : 4.11	06/14/84 19:02:48";

/*
 * The switches of the block devices, the character devices and the terminal lines (ZEUS 3.21, usr/sys/conf/conf1.o,
 * increment 250). A driver that is not linked is replaced by its dummy (NAME.d.o): sysgen chooses.
 */

#include <sys/param.h>
#include <sys/conf.h>

daddr_t	swplo = 1;

int	nodev(), nulldev();

int	zdopen(), zdclose(), zdstrategy();
int	ctopen(), ctclose(), ctstrategy();
int	usr1open(), usr1close(), usr1strategy();
int	usr2open(), usr2close(), usr2strategy();
int	usr3open(), usr3close(), usr3strategy();
int	usr4open(), usr4close(), usr4strategy();
int	usr5open(), usr5close(), usr5strategy();
int	usr6open(), usr6close(), usr6strategy();
int	smdopen(), smdclose(), smdstrategy();
int	mtopen(), mtclose(), mtstrategy();
int	mdopen(), mdclose(), mdstrategy();

struct bdevsw bdevsw[] = {
/*  0 */	zdopen,    zdclose,   zdstrategy,
/*  1 */	ctopen,    ctclose,   ctstrategy,
/*  2 */	usr1open,  usr1close, usr1strategy,
/*  3 */	usr2open,  usr2close, usr2strategy,
/*  4 */	usr3open,  usr3close, usr3strategy,
/*  5 */	usr4open,  usr4close, usr4strategy,
/*  6 */	usr5open,  usr5close, usr5strategy,
/*  7 */	usr6open,  usr6close, usr6strategy,
/*  8 */	smdopen,   smdclose,  smdstrategy,
/*  9 */	mtopen,    mtclose,   mtstrategy,
/* 10 */	mdopen,    mdclose,   mdstrategy,
/* 11 */	0,         0,         0,
};

int	ctread(), ctwrite(), ctioctl();
int	smdread(), smdwrite(), smdioctl();
int	mtread(), mtwrite(), mtioctl();
int	mdread(), mdwrite(), mdioctl();
int	mmread(), mmwrite();
int	syopen(), syread(), sywrite(), sysioctl();
int	sioopen(), sioclose(), sioread(), siowrite(), sioioctl();
int	lp_open(), lp_close(), lp_write(), lp_sgtty();
int	u1open(), u1close(), u1read(), u1write(), u1ioctl();
int	u2open(), u2close(), u2read(), u2write(), u2ioctl();
int	u3open(), u3close(), u3read(), u3write(), u3ioctl();
int	u4open(), u4close(), u4read(), u4write(), u4ioctl();
int	u5open(), u5close(), u5read(), u5write(), u5ioctl();
int	u6open(), u6close(), u6read(), u6write(), u6ioctl();
int	icpopen(), icpclose(), icpread(), icpwrite(), icpioctl();
int	ttzopen(), ttzclose(), ttzread(), ttzwrite(), ttzioctl();
int	ilpopen(), ilpclose(), ilpwrite(), ilp_sgtty();
int	x25open(), x25close(), x25read(), x25write(), x25ioctl();
int	bscopen(), bscclose(), bscread(), bscwrite(), bscioctl();
int	snaopen(), snaclose(), snaread(), snawrite(), snaioctl();
int	olyopen(), olyclose(), olyread(), olywrite(), olyioctl();
int	acuopen(), acuclose(), acuread(), acuwrite(), acuioctl();
int	aptopen(), aptclose(), aptread(), aptwrite(), aptioctl();
int	bs3open(), bs3close(), bs3read(), bs3write(), bs3ioctl();
int	zdread(), zdwrite();

#ifdef INET
int	seltrue(), syselect(), sioselect(), ptcselect(), ptsselect();
int	ptcopen(), ptcclose(), ptcread(), ptcwrite(), ptcioctl();	/* pseudo terminal: the side of telnetd */
int	ptsopen(), ptsclose(), ptsread(), ptswrite(), ptsioctl();	/* the side of the session */
#define	SEL(f)	f,
#else
#define	SEL(f)
#endif

struct cdevsw cdevsw[] = {
/*  0 */	nodev,     nodev,     nodev,     nodev,     nodev,     nulldev,   0, SEL(seltrue)
/*  1 */	ctopen,    ctclose,   ctread,    ctwrite,   ctioctl,   nulldev,   0, SEL(seltrue)
/*  2 */	smdopen,   smdclose,  smdread,   smdwrite,  smdioctl,  nulldev,   0, SEL(seltrue)
/*  3 */	mtopen,    mtclose,   mtread,    mtwrite,   mtioctl,   nulldev,   0, SEL(seltrue)
/*  4 */	mdopen,    mdclose,   mdread,    mdwrite,   mdioctl,   nulldev,   0, SEL(seltrue)
/*  5 */	nodev,     nodev,     nodev,     nodev,     nodev,     nulldev,   0, SEL(seltrue)
/*  6 */	nulldev,   nulldev,   mmread,    mmwrite,   nodev,     nulldev,   0, SEL(seltrue)
/*  7 */	syopen,    nulldev,   syread,    sywrite,   sysioctl,  nulldev,   0, SEL(syselect)
/*  8 */	sioopen,   sioclose,  sioread,   siowrite,  sioioctl,  nulldev,   0, SEL(sioselect)
/*  9 */	lp_open,   lp_close,  nodev,     lp_write,  lp_sgtty,  nulldev,   0, SEL(seltrue)
/* 10 */	lp_open,   lp_close,  nodev,     lp_write,  lp_sgtty,  nulldev,   0, SEL(seltrue)
/* 11 */	nodev,     nodev,     nodev,     nodev,     nodev,     nulldev,   0, SEL(seltrue)
/* 12 */	nodev,     nodev,     nodev,     nodev,     nodev,     nulldev,   0, SEL(seltrue)
/* 13 */	nodev,     nodev,     nodev,     nodev,     nodev,     nulldev,   0, SEL(seltrue)
/* 14 */	nodev,     nodev,     nodev,     nodev,     nodev,     nulldev,   0, SEL(seltrue)
/* 15 */	nodev,     nodev,     nodev,     nodev,     nodev,     nulldev,   0, SEL(seltrue)
/* 16 */	u1open,    u1close,   u1read,    u1write,   u1ioctl,   nulldev,   0, SEL(seltrue)
/* 17 */	u2open,    u2close,   u2read,    u2write,   u2ioctl,   nulldev,   0, SEL(seltrue)
/* 18 */	u3open,    u3close,   u3read,    u3write,   u3ioctl,   nulldev,   0, SEL(seltrue)
/* 19 */	u4open,    u4close,   u4read,    u4write,   u4ioctl,   nulldev,   0, SEL(seltrue)
/* 20 */	u5open,    u5close,   u5read,    u5write,   u5ioctl,   nulldev,   0, SEL(seltrue)
/* 21 */	u6open,    u6close,   u6read,    u6write,   u6ioctl,   nulldev,   0, SEL(seltrue)
/* 22 */	icpopen,   icpclose,  icpread,   icpwrite,  icpioctl,  nulldev,   0, SEL(seltrue)
/* 23 */	ttzopen,   ttzclose,  ttzread,   ttzwrite,  ttzioctl,  nulldev,   0, SEL(seltrue)
/* 24 */	ilpopen,   ilpclose,  nodev,     ilpwrite,  ilp_sgtty, nulldev,   0, SEL(seltrue)
/* 25 */	x25open,   x25close,  x25read,   x25write,  x25ioctl,  nulldev,   0, SEL(seltrue)
/* 26 */	bscopen,   bscclose,  bscread,   bscwrite,  bscioctl,  nulldev,   0, SEL(seltrue)
/* 27 */	snaopen,   snaclose,  snaread,   snawrite,  snaioctl,  nulldev,   0, SEL(seltrue)
/* 28 */	olyopen,   olyclose,  olyread,   olywrite,  olyioctl,  nulldev,   0, SEL(seltrue)
/* 29 */	acuopen,   acuclose,  acuread,   acuwrite,  acuioctl,  nulldev,   0, SEL(seltrue)
/* 30 */	aptopen,   aptclose,  aptread,   aptwrite,  aptioctl,  nulldev,   0, SEL(seltrue)
/* 31 */	bs3open,   bs3close,  bs3read,   bs3write,  bs3ioctl,  nulldev,   0, SEL(seltrue)
/* 32 */	zdopen,    zdclose,   zdread,    zdwrite,   nodev,     nulldev,   0, SEL(seltrue)
#ifdef INET
/* 33 */	ptcopen,   ptcclose,  ptcread,   ptcwrite,  ptcioctl,  nulldev,   0, SEL(ptcselect)
/* 34 */	ptsopen,   ptsclose,  ptsread,   ptswrite,  ptsioctl,  nulldev,   0, SEL(ptsselect)
#endif
	0,         0,         0,         0,         0,         0,         0, SEL(0)
};

#ifdef INET
int	linecnt = 2;

int	slkclose(), slkinput(), slkstart();
#else
int	linecnt = 1;
#endif

int	ttopen(), ttclose(), ttread(), ttwrite(), ttin(), ttout();

struct linesw linesw[] = {
/*  0 */	ttopen,    ttclose,   ttread,    ttwrite,   nulldev,   ttin,      ttout,     nulldev,   nulldev,
#ifdef INET
/*  1 */	nodev,     slkclose,  nodev,     nodev,     nulldev,   slkinput,  ttout,     slkstart,  nulldev,
#endif
	0,         0,         0,         0,         0,         0,         0,         0,         0,
};
