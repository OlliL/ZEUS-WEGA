char ctdwstr[] = "@[$]ctdump.c		Rev : 4.1	06/14/84 19:33:50";

/*
 * Dump of the memory to the cartridge tape, without interrupts.
 */

#include <sys/param.h>
#include <sys/mmu.h>

#define CTSTAT	0x40		/* status */
#define CTCMD	0x42		/* command */
#define CTADLO	0x44		/* memory address, low word */
#define CTADHI	0x46		/* memory address, high byte */
#define CTCNT	0x48		/* byte count */
#define CTERR	0x4A		/* error status */
#define CTCTL	0x4E		/* reset */

#define BUSY	0x200
#define ERROR	0x800

extern int mmut, mmud, mmus;
extern int kclicks, umemory;
long physaddr();

dump(addr)
caddr_t addr;
{
	ctdsetup();
	ctdwall(addr);
	ctdeof();
	ctdeof();
	ctdrewind();
	out(CTCTL, 3);
}

ctdsetup()
{
	out(CTCTL, 0);
	ctdwait();
	ctdctl(11);
	ctdctl(9);
	ctdctl(3);
	ctdctl(0x40c);
	ctdctl(15);
}

ctdctl(cmd)
register cmd;
{
	out(CTCMD, cmd);
	ctdwait();
}

/*
 * the block at addr (the registers), the descriptors of the three MMUs, the whole memory
 */
ctdwall(addr)
caddr_t addr;
{
	register long n;
	register long pa;
	register i;
	struct segd buf[64];
	struct segd *sp;

	pa = physaddr(addr);
	ctdwrite(pa);
	sp = buf;
	pa = physaddr(sp);
	for (i = 0; i < 63; i++)
		getsd(mmut, i, sp++);
	ctdwrite(pa);
	sp = buf;
	for (i = 0; i < 63; i++)
		getsd(mmud, i, sp++);
	ctdwrite(pa);
	sp = buf;
	for (i = 0; i < 63; i++)
		getsd(mmus, i, sp++);
	ctdwrite(pa);
	pa = 0;
	n = kclicks + umemory;
	while (n--) {
		ctdwrite(pa);
		pa += 256;
	}
}

ctdwrite(pa)
long pa;
{
	register unsigned nerr;
	register stat;
	register err;
	int i;

	nerr = 0;
loop:
	out(CTADLO, (int)pa);
	out(CTADHI, (int)(pa >> 8) & 0xff00);
	out(CTCNT, 256);
	out(CTCMD, 2);
	i = 300;
	do
		i--;
	while (i);
	while ((stat = in(CTSTAT)) & BUSY)
		;
	err = in(CTERR);
	if (stat & ERROR) {
		if (nerr == 0)
			printf("tape write error...  ");
		if (++nerr > 10) {
			printf("fatal\n");
			return(-1);
		}
		for (i = nerr; i; i--)
			ctdctl(13);
		goto loop;
	}
	return(in(CTCNT));
}

ctdwait()
{
	register stat;
	register i;
	int unused;		/* guess: 2 bytes of the frame */

	i = 300;
	while (--i > 0)
		;
	while ((stat = in(CTSTAT)) & BUSY)
		;
}

ctdrewind()
{
	ctdctl(3);
}

ctdeof()
{
	ctdctl(8);
}
