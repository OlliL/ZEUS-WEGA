/*
 * the driver md of the boot program (ZEUS 3.21): the disks of ../dev/md.c, without interrupts
 */
#include <sys/param.h>
#include <sys/inode.h>
#include "saio.h"

extern long bsbase;		/* the physical address of this program: M.s, srt0.s */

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
} pack_buf;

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

static int	newpkt = 1;		/* 0: firmware 1.xx, short packets */

mdopen(io)
register struct iob *io;
{
	static int first = 0;
	unsigned i;
	long pa, pp;
	register tries, err, stat, cmd, ok, mask;

	if (io->i_unit >= NMD) {
		printf("md: no unit %d\n", io->i_unit);
		return(-1);
	}
	if (first == 0) {
		mask = 3 << io->i_unit * 2;
		while (pack_buf.p_go & mask)
			;
		pa = (unsigned)&pack_buf + bsbase;
		for (i = 0; i < NMD; i++) {
			pack_buf.p.n[i].p_cmd = -1;
			pack_buf.p.n[i].p_blk = -1;
			pack_buf.p.n[i].p_cnt = -1;
			pack_buf.p.n[i].p_adrl = -1;
			pack_buf.p.n[i].p_adrh = -1;
			pack_buf.p.n[i].p_stat = -1;
		}
		pack_buf.p_go = -1;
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
			while (pack_buf.p_go) {
				i = 0;
				while (++i < TIMEOUT)
					;
				if (++tries >= 180) {
					printf("md reset time out 0x%x\n", pack_buf.p_go);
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
		if ((pack_buf.p_go & 0xff00) == 0x100)
			newpkt = 0;
		else
			newpkt = 1;
		pack_buf.p_go = 0;
		if (newpkt == 0) {
			stat = pack_buf.p.o[io->i_unit].p_stat;
			cmd = pack_buf.p.o[io->i_unit].p_cmd;
		} else {
			stat = pack_buf.p.n[io->i_unit].p_stat;
			cmd = pack_buf.p.n[io->i_unit].p_cmd;
		}
		if (stat & ERRS && (cmd & DONE) == 0) {
			printf("md reset error 0x%x\n", stat);
			return(-1);
		}
		mask = 0;
		for (i = 0; i < NMD; i++) {
			mask |= 3 << i * 2;
			pack_buf.p_go |= 1 << i * 2;
			if (newpkt == 0) {
				pack_buf.p.o[i].p_cmd = 0;
				pack_buf.p.o[i].p_blk = 0;
				pack_buf.p.o[i].p_cnt = 0;
				pack_buf.p.o[i].p_adrl = 0;
				pack_buf.p.o[i].p_adrh = 0;
				pack_buf.p.o[i].p_stat = 0;
			} else {
				pack_buf.p.n[i].p_cmd = 0;
				pack_buf.p.n[i].p_blk = 0;
				pack_buf.p.n[i].p_cnt = 0;
				pack_buf.p.n[i].p_adrl = 0;
				pack_buf.p.n[i].p_adrh = 0;
				pack_buf.p.n[i].p_stat = 0;
			}
		}
		out(MDGO, 0);
		while (pack_buf.p_go & mask)
			;
		for (i = 0; i < NMD; i++) {
			if (newpkt == 0) {
				stat = pack_buf.p.o[i].p_stat;
				cmd = pack_buf.p.o[i].p_cmd;
			} else {
				stat = pack_buf.p.n[i].p_stat;
				cmd = pack_buf.p.n[i].p_cmd;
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
		pack_buf.p_go = 0;
		for (i = 0; i < NMD; i++) {
			if (newpkt == 0 && param_buf.o[i].o_ok == 1 || newpkt == 1 && param_buf.n[i].n_ok == 1) {
				mask |= 3 << i * 2;
				pack_buf.p_go |= 1 << i * 2;
				if (newpkt == 0) {
					pack_buf.p.o[i].p_cmd = SIZE;
					pack_buf.p.o[i].p_blk = 0;
					pack_buf.p.o[i].p_cnt = 0;
					pp = (unsigned)&param_buf.o[i] + bsbase;
					pack_buf.p.o[i].p_adrl = (int)pp;
					pack_buf.p.o[i].p_adrh = (int)(pp >> 16) & 0xff;
					pack_buf.p.o[i].p_stat = 0;
				} else {
					pack_buf.p.n[i].p_cmd = SIZE;
					pack_buf.p.n[i].p_blk = 0;
					pack_buf.p.n[i].p_cnt = 0;
					pp = (unsigned)&param_buf.n[i] + bsbase;
					pack_buf.p.n[i].p_adrl = (int)pp;
					pack_buf.p.n[i].p_adrh = pp >> 16 & 0xff;
					pack_buf.p.n[i].p_stat = 0;
				}
			}
		}
		out(MDGO, 0);
		while (pack_buf.p_go & mask)
			;
		for (i = 0; i < NMD; i++) {
			if (newpkt == 0 && param_buf.o[i].o_ok == 1 || newpkt == 1 && param_buf.n[i].n_ok == 1) {
				if (newpkt == 0) {
					stat = pack_buf.p.o[i].p_stat;
					cmd = pack_buf.p.o[i].p_cmd;
				} else {
					stat = pack_buf.p.n[i].p_stat;
					cmd = pack_buf.p.n[i].p_cmd;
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
	return(0);
}

mdstrategy(io, func)
register struct iob *io;
{
	long bn, addr;
	register unsigned count, n;
	register mask;
	register unsigned retry;
	register stat, cmd;

	retry = 0;
	mask = 3 << io->i_unit * 2;
	bn = io->i_bn;
	count = io->i_cc;
	addr = (unsigned)io->i_ma + bsbase;
	while (count) {
		n = count < 512 ? count : 512;
		if (newpkt == 0) {
			pack_buf.p.o[io->i_unit].p_cmd = func == WRITE ? MDWRITE : MDREAD;
			pack_buf.p.o[io->i_unit].p_blk = (int)bn;
			pack_buf.p.o[io->i_unit].p_cnt = n + 511 >> 9 & 0x7f;
			pack_buf.p.o[io->i_unit].p_adrl = (int)addr;
			pack_buf.p.o[io->i_unit].p_adrh = (int)(addr >> 16) & 0xff;
			pack_buf.p.o[io->i_unit].p_stat = 0;
		} else {
			pack_buf.p.n[io->i_unit].p_cmd = func == WRITE ? MDWRITE : MDREAD;
			pack_buf.p.n[io->i_unit].p_blk = bn;
			pack_buf.p.n[io->i_unit].p_cnt = n + 511 >> 9 & 0x7fL;
			pack_buf.p.n[io->i_unit].p_adrl = (int)addr;
			pack_buf.p.n[io->i_unit].p_adrh = addr >> 16 & 0xff;
			pack_buf.p.n[io->i_unit].p_stat = 0;
		}
		pack_buf.p_go |= 1 << io->i_unit * 2;
		out(MDGO, 0);
		while (pack_buf.p_go & mask)
			;
		if (newpkt == 0) {
			stat = pack_buf.p.o[io->i_unit].p_stat;
			cmd = pack_buf.p.o[io->i_unit].p_cmd;
		} else {
			stat = pack_buf.p.n[io->i_unit].p_stat;
			cmd = pack_buf.p.n[io->i_unit].p_cmd;
		}
		if ((stat & ERRS) == 0 || cmd & DONE) {
			count -= n;
			addr += n;
			bn += 1;
		} else {
			printf("md: io error 0x%x\n", stat);
			if (++retry >= 4) {
				printf("md: fatal error 0x%x on unit %d\n", stat, io->i_unit);
				return(-1);
			}
		}
	}
	return(io->i_cc);
}

mdcommand(io, cmd)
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
