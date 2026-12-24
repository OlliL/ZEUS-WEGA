char conf2wstr[] = "@[$]conf2.c		Rev : 4.12	10/02/84 14:53:48";

/*
 * The variables and tables of the kernel (ZEUS 3.21, usr/sys/conf/conf2.icp.o and conf2.nicp.o, increment 250). The two
 * objects differ in the number of the SIO channels only: -DICP is the kernel with an ICP, which has the second serial board.
 * The arrays without a size are in z.c, which sysgen compiles.
 */

#include <sys/param.h>
#include <sys/sysinfo.h>
#include <sys/systm.h>
#include <sys/inode.h>
#include <sys/acct.h>
#include <sys/conf.h>
#include <sys/buf.h>
#include <sys/file.h>
#include <sys/proc.h>
#include <sys/text.h>
#include <sys/tty.h>
#include <sys/block0.h>

struct buf	buf1[];
struct buf	buf2[];
struct buf	buf3[];
struct buf	buf4[];
struct buf	buf5[];
struct file	file[];
struct inode	inode[];
struct proc	proc[];
struct text	text[];

struct buf	bfreelist;		/* head of the available list */
struct acct	acctbuf;
struct inode	*acctp;			/* inode of the accounting file */

/* the serial channels: the ports of a SIO channel (data) and of the CTC that makes its speed */
#ifdef ICP
unsigned	nsiochan = 16;
#else
unsigned	nsiochan = 24;
#endif
struct {
	unsigned	sio;
	unsigned	ctc;
} sioaddrs[] = {
	{ 0xff81, 0xffa1 }, { 0xff83, 0xffa3 }, { 0xff89, 0xffa5 }, { 0xff8b, 0xffa9 },
	{ 0xff91, 0xffab }, { 0xff93, 0xffad }, { 0xff99, 0xffb1 }, { 0xff9b, 0xffb3 },
	{ 0xff41, 0xff61 }, { 0xff43, 0xff63 }, { 0xff49, 0xff65 }, { 0xff4b, 0xff69 },
	{ 0xff51, 0xff6b }, { 0xff53, 0xff6d }, { 0xff59, 0xff71 }, { 0xff5b, 0xff73 },
	{ 0xff01, 0xff21 }, { 0xff03, 0xff23 }, { 0xff09, 0xff25 }, { 0xff0b, 0xff29 },
	{ 0xff11, 0xff2b }, { 0xff13, 0xff2d }, { 0xff19, 0xff31 }, { 0xff1b, 0xff33 },
	{ 0xfe41, 0xfe61 }, { 0xfe43, 0xfe63 }, { 0xfe49, 0xfe65 }, { 0xfe4b, 0xfe69 },
	{ 0xfe51, 0xfe6b }, { 0xfe53, 0xfe6d }, { 0xfe59, 0xfe71 }, { 0xfe5b, 0xfe73 },
};
unsigned	siovec = 0x20;		/* the interrupt vectors of the SIOs */
struct tty	sio[24];
int	console = 1;
int	siomajor = 8;
int	cio_intv[4] = { 8, 10, 12, 14 };

int	ctvec = 0xe4;			/* cartridge tape */
unsigned	ctioaddr = 0x40;

unsigned	zdioaddr = 0x8000;	/* Winchester disks */
int	zdintv = 0xe0;

int	mdintv = 0xe2;			/* mini Winchester disks */

unsigned	smdioaddr = 0x7f00;	/* SMD disks */
int	smdcount = 0;
int	eccount = 0;
int	rtcount = 0;
int	rzcount = 0;
unsigned	smdintv = 0xea;

/* nine track tapes: controllers and drives */
#define	NMTU	4
#define	NCTL	2
unsigned	nmtcntrlr = 2;
unsigned	nmtu = 4;
struct mt_info {
	int	m_info[5];		/* the driver has 6: issue #718 */
} mt_info[NMTU][NCTL];
struct buf	mt_sp_cmd[NMTU][NCTL];
struct buf	rmtbuf2[NMTU][NCTL];
struct buf	rmtbuf[NMTU][NCTL];
struct buf	mtqueue[NMTU][NCTL];
unsigned	mt_prt_addr[NCTL] = { 0x1000, 0 };
int	mt_intr_vec[NCTL] = { 0xec, 0 };

/* the layout of a disk without a block 0 */
struct vd_size	vd_dflt[16] = {
	{ 0L, 1L, "block0" },
};
