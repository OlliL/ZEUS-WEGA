/*
 * the driver smd of the boot program (ZEUS 3.21): the disks of ../dev/smd.c, without interrupts
 */
#include <sys/param.h>
#include <sys/inode.h>
#include "saio.h"

extern long bsbase;		/* the physical address of this program: M.s, srt0.s */

char	smdwstr[] = "@[$]smd.c	Rev : 4.3	06/28/84 17:48:00";

#define	SMDIO	0x7f00		/* the only register of the controller */
#define	SMDBUSY	1
#define	SMDDONE	4
#define	SMDCODE	0x3f00
#define	NSMD	4
#define	SMDTIME	0x3ffffL	/* turns of a loop that waits for the controller */

/* commands of a packet */
#define	SMDSTAT	3
#define	SMDREST	6
#define	SMDREAD	14
#define	SMDWRIT	10
#define	SMDSIZE	15


/* the table the controller reads: status and address of every packet */
struct {
	int	i_stat[NSMD];
	long	i_pkt[NSMD];
} dt;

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
} packets[NSMD];

/* the sizes of the drives */
int	spt[NSMD];
int	heads[NSMD];
int	spc[NSMD];
int	cyls[NSMD];

smdopen(io)
register struct iob *io;
{
	static int first = 0;
	int i, stat;
	int cmd[3];
	long pa, t;

	if (io->i_unit >= NSMD) {
		printf("smd: no unit %d\n", io->i_unit);
		return(-1);
	}
	if (first == 0) {
		out(SMDIO, 0x80);
		for (i = 0; i < NSMD; i++) {
			dt.i_stat[i] = 0;
			dt.i_pkt[i] = (unsigned)&packets[i] + bsbase;
		}
		pa = (unsigned)&dt + bsbase;
		for (i = 0; i < 3; i++) {
			cmd[i] = (pa & 0xff) << 8 | i + 4;
			pa >>= 8;
		}
		for (t = 0; t < SMDTIME; t++) {
			stat = in(SMDIO);
			if ((stat & SMDBUSY) == 0)
				break;
		}
		if (t == SMDTIME) {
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

/* the size of a drive; spt 0: there is none */
sizing(unit)
{
	packets[0].p_un = unit;
	packets[0].p_cmd = SMDSTAT;
	packets[0].p_ds = 0;
	if (sendit(0) == 0 && 0x100 << unit & packets[0].p_ds) {
		packets[0].p_un = unit;
		packets[0].p_cmd = SMDSIZE;
		if (sendit(0) == 0) {
			spt[unit] = packets[0].p_sc;
			heads[unit] = packets[0].p_hd;
			spc[unit] = spt[unit] * heads[unit];
			cyls[unit] = packets[0].p_cy;
			return;
		}
	}
	spt[unit] = 0;
}

/* run packet n, return the code of the controller */
sendit(n)
{
	int stat;
	long t;

	dt.i_stat[n] = 1;
	out(SMDIO, 8);
	for (t = 0; t < SMDTIME; t++) {
		stat = in(SMDIO);
		if (stat & SMDDONE)
			break;
	}
	if (t == SMDTIME) {
		printf(" smd: no answer of the controller.");
		return(-1);
	}
	if ((stat & SMDCODE) == 0x300) {
		dt.i_stat[n] = 0;
		packets[n].p_st = 3;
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

	if (spt[io->i_unit] == 0) {
		sizing(io->i_unit);
		if (spt[io->i_unit] == 0) {
			printf("non existence or unformatted drive %d\n", io->i_unit);
			return(-1);
		}
	}
	retry = 0;
	count = io->i_cc;
	bn = io->i_bn;
	addr = (unsigned)io->i_ma + bsbase;
	while (count) {
		n = count < 512 ? count : 512;
		packets[1].p_un = io->i_unit;
		packets[1].p_hd = bn / (spt[io->i_unit] & 0xffffL) % heads[io->i_unit];
		packets[1].p_cy = bn / (spc[io->i_unit] & 0xffffL);
		packets[1].p_sc = bn % (spt[io->i_unit] & 0xffffL);
		packets[1].p_ct = n;
		packets[1].p_al = addr & 0xffffL;
		packets[1].p_ah = addr >> 16 & 0xffffL;
		packets[1].p_cmd = func == WRITE ? SMDWRIT : SMDREAD;
		err = sendit(1);
		if (err) {
			packets[1].p_un = io->i_unit;
			packets[1].p_cmd = SMDREST;
			sendit(1);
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

smdcommand(io, cmd)
register struct iob *io;
register cmd;
{
	switch (cmd &= 0xff) {
	case 0:
		if (spt[io->i_unit] == 0) {
			sizing(io->i_unit);
			if (spt[io->i_unit] == 0)
				break;
		}
		return((long)spc[io->i_unit] * (long)cyls[io->i_unit] / 2048);
	default:
		break;
	}
	return(-1);
}
