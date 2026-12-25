/*
 * the driver smd of the boot program (ZEUS 3.21): the disks of ../dev/smd.c, without interrupts
 */
#include <sys/param.h>
#include <sys/inode.h>
#include "saio.h"

char	smdwstr[] = "@[$]smd.c	Rev : 4.3	06/28/84 17:48:00";

#define	SMDIO	0x7f00		/* the only register of the controller */
#define	SMDBUSY	1
#define	SMDDONE	4
#define	SMDCODE	0x3f00
#define	NSMD	4
#define	SMDTIME	0x3ffffL	/* no int reaches it: there is no time limit (issue #721) */

/* commands of a packet */
#define	SMDSTAT	3
#define	SMDREST	6
#define	SMDREAD	14
#define	SMDWRIT	10
#define	SMDSIZE	15

extern long physbase;

/* the table the controller reads: status and address of every packet */
struct {
	int	i_stat[NSMD];
	long	i_pkt[NSMD];
} smddsp;

struct packet {
	int	p_cmd;
	int	p_st;
	int	p_sb;
	int	p_ds;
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
} pkt[NSMD];

/* the sizes of the drives */
int	smdsec[NSMD];
int	smdhd[NSMD];
int	smdspc[NSMD];
int	smdcyl[NSMD];

smdopen(io)
register struct iob *io;
{
	static int first = 0;
	int i, stat;
	int cmd[3];
	long pa;

	if (first == 0) {
		out(SMDIO, 0x80);
		for (i = 0; i < NSMD; i++) {
			smddsp.i_stat[i] = 0;
			smddsp.i_pkt[i] = (unsigned)&pkt[i] + physbase;
		}
		pa = (unsigned)&smddsp + physbase;
		for (i = 0; i < 3; i++) {
			cmd[i] = (pa & 0xff) << 8 | i + 4;
			pa >>= 8;
		}
		for (i = 0; i < SMDTIME; i++) {
			stat = in(SMDIO);
			if ((stat & SMDBUSY) == 0)
				break;
		}
		if (i == SMDTIME) {
			printf("controller initialization timeout : ");
			switch ((stat & SMDCODE) >> 8) {
			case 8:
				printf("2910 sequencer error\n");
				break;
			case 9:
				printf("2901 ALU error\n");
				break;
			case 10:
				printf("internal memory error\n");
				break;
			default:
				printf("undefined error\n");
			}
			for (;;)
				;
		}
		for (i = 0; i < 3; i++) {
			out(SMDIO, cmd[i]);
			while (in(SMDIO) & SMDBUSY)
				;
		}
		out(SMDIO, 0xc207);
		while (in(SMDIO) & SMDBUSY)
			;
		out(SMDIO, 1);
		while (in(SMDIO) & SMDBUSY)
			;
		first++;
	}
	return(0);
}

/* the size of a drive; smdsec 0: there is none */
smdsize(unit)
{
	pkt[0].p_un = unit;
	pkt[0].p_cmd = SMDSTAT;
	pkt[0].p_ds = 0;
	if (smdcmd(0) == 0 && 0x100 << unit & pkt[0].p_ds) {
		pkt[0].p_un = unit;
		pkt[0].p_cmd = SMDSIZE;
		if (smdcmd(0) == 0) {
			smdsec[unit] = pkt[0].p_sc;
			smdhd[unit] = pkt[0].p_hd;
			smdspc[unit] = smdsec[unit] * smdhd[unit];
			smdcyl[unit] = pkt[0].p_cy;
			return;
		}
	}
	smdsec[unit] = 0;
}

/* run packet n, return the code of the controller */
smdcmd(n)
{
	int stat;
	register int i;

	smddsp.i_stat[n] = 1;
	out(SMDIO, 8);
	for (i = 0; i < SMDTIME; i++) {
		stat = in(SMDIO);
		if (stat & SMDDONE)
			break;
	}
	if ((stat & SMDCODE) == 0x300) {
		smddsp.i_stat[n] = 0;
		pkt[n].p_st = 3;
		printf(" host memory error.");
		for (;;)
			;
	}
	out(SMDIO, 0x40);
	return((stat & SMDCODE) >> 8);
}

smdstrategy(io, func)
register struct iob *io;
register func;
{
	long addr;
	int count, n, retry, err;
	unsigned long bn;

	if (smdsec[io->i_unit] == 0) {
		smdsize(io->i_unit);
		if (smdsec[io->i_unit] == 0) {
			printf("non existence or unformatted drive %d\n", io->i_unit);
			return(-1);
		}
	}
	retry = 0;
	count = io->i_cc;
	bn = io->i_bn;
	addr = (unsigned)io->i_ma + physbase;
	while (count) {
		n = count < 512 ? count : 512;
		pkt[1].p_un = io->i_unit;
		pkt[1].p_hd = bn / (smdsec[io->i_unit] & 0xffffL) % smdhd[io->i_unit];
		pkt[1].p_cy = bn / (smdspc[io->i_unit] & 0xffffL);
		pkt[1].p_sc = bn % (smdsec[io->i_unit] & 0xffffL);
		pkt[1].p_ct = n;
		pkt[1].p_al = addr & 0xffffL;
		pkt[1].p_ah = addr >> 16 & 0xffffL;
		pkt[1].p_cmd = func == WRITE ? SMDWRIT : SMDREAD;
		err = smdcmd(1);
		if (err) {
			/* the restore is never started: the next turn overwrites the packet (issue #721) */
			pkt[1].p_un = io->i_unit;
			pkt[1].p_cmd = SMDREST;
			if (retry++ < 10)
				continue;
			printf("smd fatal error\n");
			return(-1);
		}
		count -= n;
		addr += n;
		bn += 1;
	}
	return(io->i_cc);
}

smdioctl(io, cmd)
register struct iob *io;
register cmd;
{
	switch (cmd &= 0xff) {
	case 0:
		if (smdsec[io->i_unit] == 0) {
			smdsize(io->i_unit);
			if (smdsec[io->i_unit] == 0)
				break;
		}
		return((long)smdspc[io->i_unit] * (long)smdcyl[io->i_unit] / 2048);
	default:
		break;
	}
	return(-1);
}
