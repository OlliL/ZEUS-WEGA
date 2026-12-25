/*
 * the driver md of the boot program (ZEUS 3.21): the disks of ../dev/md.c, without interrupts
 */
#include <sys/param.h>
#include <sys/inode.h>
#include "saio.h"

char	mdwstr[] = "@[$]md.c		Rev : 4.7	06/28/84 17:50:22";

/* the controller, as in ../dev/md.c */
#define	MDGO	0x80f0
#define	RESET	0xf1f1
#define	VERSION	0x1d1d
#define	SIZE	1
#define	MDREAD	0x10
#define	MDWRITE	0x11
#define	DONE	0x8000
#define	ERRS	0x1f00
#define	NMD	4
#define	TIMEOUT	0xffff

extern long physbase;

struct opkt {			/* packet of firmware 1.xx	*/
	int	p_cmd;
	int	p_blk;
	int	p_cnt;
	int	p_adrl;
	int	p_adrh;
	int	p_stat;
};
struct npkt {
	int	p_cmd;
	long	p_blk;
	long	p_cnt;
	int	p_adrl;
	int	p_adrh;
	int	p_stat;
};
struct {
	int	p_go;		/* two bits a unit		*/
	union {
		struct opkt o[NMD];
		struct npkt n[NMD];
	} p;
} mdpkt;

struct oparam {
	unsigned	o_x;
	int	x1[3];
	unsigned	o_size;
	int	x2[2];
	int	o_ok;
};
struct nparam {
	unsigned	n_x;
	int	x1[4];
	unsigned long	n_size;
	int	x2[2];
	int	n_ok;
};
union {
	struct oparam o[NMD];
	struct nparam n[NMD];
} param_buf;

int	newpkt = 1;		/* 0: firmware 1.xx, short packets */

mdopen(io)
register struct iob *io;
{
	static int first = 0;
	unsigned i;
	long pa, pp;
	register tries, err, stat, cmd, ok, mask;

	if (first == 0) {
		mask = 3 << io->i_unit * 2;
		while (mdpkt.p_go & mask)
			;
		pa = (unsigned)&mdpkt + physbase;
		for (i = 0; i < NMD; i++) {
			mdpkt.p.n[i].p_cmd = -1;
			mdpkt.p.n[i].p_blk = -1;
			mdpkt.p.n[i].p_cnt = -1;
			mdpkt.p.n[i].p_adrl = -1;
			mdpkt.p.n[i].p_adrh = -1;
			mdpkt.p.n[i].p_stat = -1;
		}
		mdpkt.p_go = -1;
		do {
			out(MDGO, RESET);
			i = 0;
			while (++i < TIMEOUT)
				;
			out(MDGO, (int)(pa >> 16) & 0xff);
			i = 0;
			while (++i < TIMEOUT)
				;
			out(MDGO, (int)pa);
			tries = 0;
			err = 0;
			while (mdpkt.p_go) {
				i = 0;
				while (++i < TIMEOUT)
					;
				if (++tries >= 180) {
					printf("md reset time out 0x%x\n", mdpkt.p_go);
					err++;
					break;
				}
			}
		} while (err);
		out(MDGO, VERSION);
		i = 0;
		while (++i < TIMEOUT)
			;
		i = 0;
		while (++i < TIMEOUT)
			;
		if ((mdpkt.p_go & 0xff00) == 0x100)
			newpkt = 0;
		else
			newpkt = 1;
		mdpkt.p_go = 0;
		if (newpkt == 0) {
			stat = mdpkt.p.o[io->i_unit].p_stat;
			cmd = mdpkt.p.o[io->i_unit].p_cmd;
		} else {
			stat = mdpkt.p.n[io->i_unit].p_stat;
			cmd = mdpkt.p.n[io->i_unit].p_cmd;
		}
		if (stat & ERRS && (cmd & DONE) == 0) {
			printf("md reset error 0x%x\n", stat);
			return(-1);
		}
		mask = 0;
		for (i = 0; i < NMD; i++) {
			mask |= 3 << i * 2;
			mdpkt.p_go |= 1 << i * 2;
			if (newpkt == 0) {
				mdpkt.p.o[i].p_cmd = 0;
				mdpkt.p.o[i].p_blk = 0;
				mdpkt.p.o[i].p_cnt = 0;
				mdpkt.p.o[i].p_adrl = 0;
				mdpkt.p.o[i].p_adrh = 0;
				mdpkt.p.o[i].p_stat = 0;
			} else {
				mdpkt.p.n[i].p_cmd = 0;
				mdpkt.p.n[i].p_blk = 0;
				mdpkt.p.n[i].p_cnt = 0;
				mdpkt.p.n[i].p_adrl = 0;
				mdpkt.p.n[i].p_adrh = 0;
				mdpkt.p.n[i].p_stat = 0;
			}
		}
		out(MDGO, 0);
		while (mdpkt.p_go & mask)
			;
		for (i = 0; i < NMD; i++) {
			if (newpkt == 0) {
				stat = mdpkt.p.o[i].p_stat;
				cmd = mdpkt.p.o[i].p_cmd;
			} else {
				stat = mdpkt.p.n[i].p_stat;
				cmd = mdpkt.p.n[i].p_cmd;
			}
			if ((stat & ERRS) == 0 || cmd & DONE)
				ok = 1;
			else
				ok = 0;
			if (newpkt == 0)
				param_buf.o[i].o_ok = ok;
			else
				param_buf.n[i].n_ok = ok;
		}
		mask = 0;
		mdpkt.p_go = 0;
		for (i = 0; i < NMD; i++) {
			if (newpkt == 0 && param_buf.o[i].o_ok == 1 || newpkt == 1 && param_buf.n[i].n_ok == 1) {
				mask |= 3 << i * 2;
				mdpkt.p_go |= 1 << i * 2;
				if (newpkt == 0) {
					mdpkt.p.o[i].p_cmd = SIZE;
					mdpkt.p.o[i].p_blk = 0;
					mdpkt.p.o[i].p_cnt = 0;
					pp = (unsigned)&param_buf.o[i] + physbase;
					mdpkt.p.o[i].p_adrl = (int)pp;
					mdpkt.p.o[i].p_adrh = (int)(pp >> 16) & 0xff;
					mdpkt.p.o[i].p_stat = 0;
				} else {
					mdpkt.p.n[i].p_cmd = SIZE;
					mdpkt.p.n[i].p_blk = 0;
					mdpkt.p.n[i].p_cnt = 0;
					pp = (unsigned)&param_buf.n[i] + physbase;
					mdpkt.p.n[i].p_adrl = (int)pp;
					mdpkt.p.n[i].p_adrh = pp >> 16 & 0xff;
					mdpkt.p.n[i].p_stat = 0;
				}
			}
		}
		out(MDGO, 0);
		while (mdpkt.p_go & mask)
			;
		for (i = 0; i < NMD; i++) {
			if (newpkt == 0 && param_buf.o[i].o_ok == 1 || newpkt == 1 && param_buf.n[i].n_ok == 1) {
				if (newpkt == 0) {
					stat = mdpkt.p.o[i].p_stat;
					cmd = mdpkt.p.o[i].p_cmd;
				} else {
					stat = mdpkt.p.n[i].p_stat;
					cmd = mdpkt.p.n[i].p_cmd;
				}
				if ((stat & ERRS) == 0 || cmd & DONE)
					ok = 1;
				else
					ok = 0;
				if (newpkt == 0) {
					param_buf.o[i].o_ok = ok;
					param_buf.o[i].o_x >>= 8;
				} else {
					param_buf.n[i].n_ok = ok;
					param_buf.n[i].n_x >>= 8;
				}
			}
		}
		first++;
	}
}

mdstrategy(io, func)
register struct iob *io;
{
	int x1;			/* not used */
	long bn, addr;
	register unsigned count, n;
	register mask;
	register unsigned retry;
	register stat, cmd;

	retry = 0;
	mask = 3 << io->i_unit * 2;
	bn = io->i_bn;
	count = io->i_cc;
	addr = (unsigned)io->i_ma + physbase;
	while (count) {
		n = count < 512 ? count : 512;
		if (newpkt == 0) {
			mdpkt.p.o[io->i_unit].p_cmd = func == WRITE ? MDWRITE : MDREAD;
			mdpkt.p.o[io->i_unit].p_blk = (int)bn;
			mdpkt.p.o[io->i_unit].p_cnt = n + 511 >> 9 & 0x7f;
			mdpkt.p.o[io->i_unit].p_adrl = (int)addr;
			mdpkt.p.o[io->i_unit].p_adrh = (int)(addr >> 16) & 0xff;
			mdpkt.p.o[io->i_unit].p_stat = 0;
		} else {
			mdpkt.p.n[io->i_unit].p_cmd = func == WRITE ? MDWRITE : MDREAD;
			mdpkt.p.n[io->i_unit].p_blk = bn;
			mdpkt.p.n[io->i_unit].p_cnt = n + 511 >> 9 & 0x7fL;
			mdpkt.p.n[io->i_unit].p_adrl = (int)addr;
			mdpkt.p.n[io->i_unit].p_adrh = addr >> 16 & 0xff;
			mdpkt.p.n[io->i_unit].p_stat = 0;
		}
		mdpkt.p_go |= 1 << io->i_unit * 2;
		out(MDGO, 0);
		while (mdpkt.p_go & mask)
			;
		if (newpkt == 0) {
			stat = mdpkt.p.o[io->i_unit].p_stat;
			cmd = mdpkt.p.o[io->i_unit].p_cmd;
		} else {
			stat = mdpkt.p.n[io->i_unit].p_stat;
			cmd = mdpkt.p.n[io->i_unit].p_cmd;
		}
		if ((stat & ERRS) == 0 || cmd & DONE) {
			count -= n;
			addr += n;
			bn += 1;
		} else {
			printf("md: io error 0x%x\n", stat);
			if (++retry >= 4) {
				/* the error is missing among the arguments (issue #721) */
				printf("md: fatal error 0x%x on unit %d\n", io->i_unit);
				return(-1);
			}
		}
	}
	return(io->i_cc);
}

mdioctl(io, cmd)
register struct iob *io;
register cmd;
{

	switch (cmd &= 0xff) {
	case 0:
		if (newpkt == 0) {
			if (param_buf.o[io->i_unit].o_ok == 1)
				return(param_buf.o[io->i_unit].o_size >> 11);
		} else {
			if (param_buf.n[io->i_unit].n_ok == 1)
				return(param_buf.n[io->i_unit].n_size >> 11);
		}
		break;
	default:
		break;
	}
	return(-1);
}
