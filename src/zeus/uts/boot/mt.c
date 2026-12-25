/*
 * the driver mt of the boot program (ZEUS 3.21): the tapes of ../dev/mt.c, without interrupts
 */
#include <sys/param.h>
#include <sys/inode.h>
#include "saio.h"

extern long bsbase;		/* the physical address of this program: M.s, srt0.s */

char	mtwstr[] = "@[$]mt.c		Rev : 4.2	06/28/84 17:49:29";

/* registers of the controller, as in ../dev/mt.c */
#define	MTCMD	0x1000
#define	MTADRL	0x1010
#define	MTCNT	0x1012
#define	MTERR	0x1014
#define	MTENAB	0x1016
#define	MTSTAT	0x101a
#define	MTADRH	0x101c

/* commands */
#define	MTREAD	0
#define	SFB	1
#define	SFF	3
#define	MTWRITE	4
#define	SBB	9
#define	SBF	11
#define	REWIND	0x100

#define	BUSY	0x100
#define	REWBUSY	0x200
#define	S_BAD	0x83e0
#define	E_BAD	0x7b00


mtopen(io)
register struct iob *io;
{
	static int first = 0;
	int i, stat;

	if (first == 0) {
		out(MTENAB, 0);
		first++;
	}
	mtcommand(io, REWIND);
	do
		stat = in(MTSTAT);
	while (stat & REWBUSY);
	io->i_cc = 0;
	for (i = 0; i < io->i_boff; i++)
		mtcommand(io, SFF);
	return(0);
}

mtclose(io)
register struct iob *io;
{
	int stat;

	mtcommand(io, REWIND);
	do
		stat = in(MTSTAT);
	while (stat & REWBUSY);
	return(0);
}

mtstrategy(io, func)
register struct iob *io;
register func;
{
	return(mtcommand(io, func == WRITE ? MTWRITE : MTREAD));
}

mtcommand(io, cmd)
register struct iob *io;
register cmd;
{
	int i;
	long addr;
	register unsigned retry;	/* never set (issue #721) */
	register stat;
	register x3;		/* not used */
	register err;

again:
	switch (cmd) {
	case MTREAD:
	case MTWRITE:
		addr = (unsigned)io->i_ma + bsbase;
		out(MTADRL, (int)addr);
		out(MTADRH, (int)(addr >> 16) & 0xff);
		out(MTCNT, io->i_cc);
	}
	out(io->i_unit + MTCMD, cmd);
	for (i = 300; i; i--)
		;
	do
		stat = in(MTSTAT);
	while (stat & BUSY);
	err = in(MTERR);
	switch (cmd) {
	case MTREAD:
		if (err & E_BAD || stat & S_BAD) {
			if (retry == 0)
				printf("tape read error...  ");
			if (++retry > 10) {
				printf("fatal\n");
				return(-1);
			}
			mtcommand(io, SBB);
			goto again;
		}
		if (stat & 0x1000)
			return(0);
		return(~in(MTCNT));
	case MTWRITE:
		if (err & E_BAD || stat & S_BAD)
			printf("tape write error...  fatal\n");
		return(~in(MTCNT));
	case SFB:
	case SFF:
		if (err & E_BAD || stat & S_BAD)
			printf("skip foreward: command rejected\n");
		return(-1);
	case SBB:
	case SBF:
		if (err & E_BAD || stat & S_BAD)
			printf("skip backward: command rejected\n");
		return(-1);
	}
}
