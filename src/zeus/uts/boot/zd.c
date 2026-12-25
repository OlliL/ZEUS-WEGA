/*
 * the driver zd of the boot program (ZEUS 3.21): the disks of ../dev/zd.c, without interrupts
 */
#include <sys/param.h>
#include <sys/inode.h>
#include "saio.h"

char	zdwstr[] = "@[$]zd.c		Rev : 4.1	06/28/84 17:45:55";

/* registers of the controller, as in ../dev/zd.c */
#define	ZDCMD	0
#define	ZDUNIT	1
#define	ZDHEAD	2
#define	ZDCYLL	3
#define	ZDCYLH	4
#define	ZDSEC	5
#define	ZDCNTL	8
#define	ZDCNTH	9
#define	ZDADRL	10
#define	ZDADRM	11
#define	ZDADRH	12
#define	ZDSTAT	16

#define	NZD	4

struct drive {
	int	d_cyl;
	char	d_head;
	char	d_sec;
	int	d_flag;
} drive[NZD];

extern unsigned zdbase;
extern long physbase;

zdstrategy(io, func)
register struct iob *io;
{
	long addr;
	int retry, i, unit;
	unsigned spc, heads, secs;
	register unsigned count, bn, n, cyl;

	for (i = 0; i < NZD; i++) {
		drive[i].d_head = 3;
		drive[i].d_sec = 24;
	}
	addr = (unsigned)drive + physbase;
	outb(zdbase + ZDADRL, (int)(addr & 0xff));
	outb(zdbase + ZDADRM, (int)(addr >> 8 & 0xff));
	outb(zdbase + ZDADRH, (int)(addr >> 16 & 0xff));
	zdcommand(0x16);
	unit = io->i_unit;
	secs = drive[unit].d_sec;
	heads = drive[unit].d_head;
	spc = heads * secs;
	retry = 0;
	bn = io->i_bn;
	count = io->i_cc;
	addr = (unsigned)io->i_ma + physbase;
	while (count) {
		n = count < 512 ? count : 512;
		out(zdbase + ZDUNIT, unit);
		out(zdbase + ZDHEAD, bn / secs % heads);
		out(zdbase + ZDCYLL, (cyl = bn / spc) & 0xff);
		out(zdbase + ZDCYLH, cyl >> 8 & 0xff);
		out(zdbase + ZDSEC, bn % secs);
		out(zdbase + ZDCNTL, n >> 1 & 0xff);
		out(zdbase + ZDCNTH, n >> 1 >> 8 & 0xff);
		out(zdbase + ZDADRL, (int)(addr & 0xfe));
		out(zdbase + ZDADRM, (int)(addr >> 8 & 0xff));
		out(zdbase + ZDADRH, (int)(addr >> 16 & 0xff));
		out(zdbase, func == WRITE ? 2 : 1);
		while ((in(zdbase + ZDSTAT) & 0x80) == 0)
			;
		if ((in(zdbase + ZDSTAT) & 1) == 0) {
			printf("zd: command rejected\n");
			return(-1);
		}
		while ((in(zdbase + ZDSTAT) & 8) == 0)
			;
		if (in(zdbase + ZDSTAT) & 4) {
			out(zdbase + ZDUNIT, io->i_unit);
			out(zdbase, 4);
			while ((in(zdbase + ZDSTAT) & 0x80) == 0)
				;
			if ((in(zdbase + ZDSTAT) & 1) == 0) {
				printf("zd: command rejected\n");
				return(-1);
			}
			while ((in(zdbase + ZDSTAT) & 8) == 0)
				;
			if (retry)
				printf("zd: io error\n");
			if (retry++ >= 10) {
				printf("zd: fatal error\n");
				return(-1);
			}
			continue;
		}
		count -= n;
		addr += n;
		bn++;
	}
	return(io->i_cc);
}

zdcommand(cmd)
char cmd;
{
	char status;

	outb(zdbase, cmd);
	while ((inb(zdbase + ZDSTAT) & 0x80) == 0)
		;
	status = inb(zdbase + ZDSTAT);
	if (status & 2) {
		printf("zd: command rejected : %x\n", (unsigned char)cmd);
		return(-1);
	}
	while ((inb(zdbase + ZDSTAT) & 8) == 0)
		;
	return(0);
}
