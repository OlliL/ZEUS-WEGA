/* devsw.c - the device switch (increment 162, layer 2): the tables of src/wega/uts/conf/conf.c by major. A major where conf.c
 * has a driver the emulator does not have yet (mt, cpu2, rd, usr1..6) is 0 here, as a nodev major: ENXIO. Those come
 * after increment 175 (162, "Scope"). */
#include "wega.h"

const Driver *const bdevsw[16] = {
	&drv_md,	/* 0 md */
	&drv_fd,	/* 1 fd */
	0,		/* 2 nodev */
	0,		/* 3 mt */
	0,		/* 4 cpu2 (MP 600) */
	0,		/* 5 rd */
	0, 0, 0, 0,	/* 6..9 nodev */
	0, 0, 0, 0, 0, 0	/* 10..15 usr1..usr6 */
};

const Driver *const cdevsw[16] = {
	&drv_md,	/* 0 md (raw) */
	&drv_fd,	/* 1 fd (raw) */
	&drv_ud,	/* 2 ud: the 8-bit part */
	0,		/* 3 mt */
	0,		/* 4 cpu2 */
	0,		/* 5 rd */
	&drv_mm,	/* 6 mm: mem, kmem, null */
	&drv_sy,	/* 7 sy: /dev/tty */
	&drv_sio,	/* 8 sio: tty0, console, tty2..tty7 */
	&drv_lp,	/* 9 lp */
	0, 0, 0, 0, 0, 0	/* 10..15 u1..u6 */
};

/* ZEUS 3.21 (src/zeus/uts/conf/conf1.c). zd, smd: the other disks; without a model there is none (drv_md.c) */
const Driver *const zbdevsw[NZDEV] = { [0] = &drv_md, [1] = &drv_tape, [8] = &drv_md, [9] = &drv_tape, [10] = &drv_md };
const Driver *const zcdevsw[NZDEV] = {
	[1] = &drv_tape, [2] = &drv_md, [3] = &drv_tape, [4] = &drv_md, [6] = &drv_mm, [7] = &drv_sy, [8] = &drv_sio, [9] = &drv_lp, [10] = &drv_lp,
	[32] = &drv_md
};

int drv_noioctl(Z8K *c, int e, int fd, unsigned cmd, Ad p)
{
	(void)c; (void)e; (void)fd; (void)cmd; (void)p;
	return -ENOTTY;
}
