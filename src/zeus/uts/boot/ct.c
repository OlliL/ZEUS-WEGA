/*
 * the cartridge tape of the boot program (ZEUS 3.21), without interrupts
 */
#include <sys/param.h>
#include <sys/inode.h>
#include "saio.h"

extern long bsbase;		/* the physical address of this program: M.s, srt0.s */

char	ctwstr[] = "@[$]ct.c		Rev : 4.3	06/28/84 17:46:56";

/* registers of the controller */
#define	CTIV	0x40
#define	CTCMD	0x42
#define	CTADRL	0x44
#define	CTADRH	0x46
#define	CTCNT	0x48
#define	CTSTAT0	0x4a
#define	CTSTAT1	0x4c
#define	CTRESET	0x4e


static int	ctreset = 0;

ctopen(io)
register struct iob *io;
{
	if (ctreset == 0) {
		out(CTRESET, 0);
		ctreset++;
	}
	if (ctcommand(io, 11) == -1)
		return(-1);
	ctcommand(io, 9);
	ctcommand(io, 3);
	ctcommand(io, 0x40c);
	ctcommand(io, 15);
	ctcommand(io, (int)io->i_boff << 8 | 6);
	return(0);
}

ctclose(io)
register struct iob *io;
{
	ctcommand(io, 10);
	return(0);
}

ctstrategy(io, func)
register struct iob *io;
register func;
{
	return(ctcommand(io, func == READ ? 1 : 2));
}

ctcommand(io, cmd)
register struct iob *io;
register cmd;
{
	int i;
	long addr;
	register unsigned retry;
	register iv, stat;

	retry = 0;
again:
	switch (cmd & 0xff) {
	case 1:
	case 2:
		addr = (unsigned)io->i_ma + bsbase;
		out(CTADRL, (int)addr);
		out(CTADRH, (int)(addr >> 8) & 0xff00);
		out(CTCNT, io->i_cc);
	case 11:
		out(CTCMD, io->i_unit << 8 | cmd);
		break;
	default:
		out(CTCMD, cmd);
	}
	for (i = 300; i; i--)
		;
	while ((iv = in(CTIV)) & 0x200)
		;
	stat = in(CTSTAT0);
	switch (cmd & 0xff) {
	case 1:
		if (iv & 0xff00) {
			if (iv & 0x400 && stat & 0x400)
				return(0);
			printf("ct: read error on unit #%d\n", io->i_unit);
			cterr();
			if (++retry > 10) {
				printf("ct: fatal error\n");
				return(-1);
			}
			ctcommand(io, 0x105);
			goto again;
		} else
			return(in(CTCNT));
	case 2:
		if (iv & 0xff00) {
			printf("ct: write error on unit #%d", io->i_unit);
			cterr();
			if (++retry > 10) {
				printf("ct: fatal error\n");
				return(-1);
			}
			for (i = retry; i; i--)
				ctcommand(io, 13);
			goto again;
		} else
			return(in(CTCNT));
	case 4:
	case 6:
		if (iv & 0xff00) {
			printf("ct: unable to skip foreward");
			if (stat & 0x80)
				printf(" - at end of data");
			printf(" on unit #%d\n", io->i_unit);
			cterr();
			return(-1);
		}
		break;
	case 5:
	case 7:
		if (iv & 0xff00) {
			printf("ct: unable to skip backward");
			if (stat & 0x200)
				printf(" - at beginning of tape");
			printf(" on unit #%d\n", io->i_unit);
			cterr();
			return(-1);
		}
		break;
	case 11:
		if (iv & 0x100) {
			printf("ct: unit #%d not available\n", io->i_unit);
			cterr();
			out(CTCMD, cmd);
			i = 300;
			do
				i--;
			while (i);
			while ((iv = in(CTIV)) & 0x200)
				;
			return(-1);
		}
		break;
	}
}

cterr()
{
	register iv, stat0, stat1;

	iv = in(CTIV);
	stat0 = in(CTSTAT0);
	stat1 = in(CTSTAT1);
	printf("ct status: IV = 0x%x  STAT0 = 0x%x  STAT1 = 0x%x\n", iv, stat0, stat1);
}
