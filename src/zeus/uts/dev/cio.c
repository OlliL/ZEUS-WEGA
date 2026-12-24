char ciowstr[] = "@[$]cio.c		Rev : 1.2	06/14/84 19:15:26";

/*
 * The Z8036 CIO: counter 3 is the clock of the system.
 */

#include <sys/param.h>
#include <sys/sysinfo.h>
#include <sys/systm.h>

#define CIO	0xFFA1		/* control port: register number, then value */

/* registers and values: mode and time constant of counter 3, vector */
int ciodata[] = {
	0x1d,	0x80,
	0x18,	0xb4,
	0x19,	0xd8,
	0x04,	0x08
};

cioinit()
{
	int unused;		/* guess: 2 bytes of the frame */
	unsigned char i;

	inb(CIO);			/* to state 0 */
	outb(CIO, 0);
	inb(CIO);
	outb(CIO, 0);
	outb(CIO, 1);			/* reset */
	i = 1000;			/* 232: i is a byte, issue #713 */
	do
		i--;
	while (i);
	outb(CIO, 0);
	for (i = 0; i < 8; i += 2) {
		outb(CIO, ciodata[i]);
		outb(CIO, ciodata[i+1]);
	}
	outb(CIO, 0x0a);
	outb(CIO, 0xe0);
	outb(CIO, 0x0a);
	outb(CIO, 0xa0);
	outb(CIO, 0x0a);
	outb(CIO, 0x60);
	outb(CIO, 0x0b);
	outb(CIO, 0xa0);
	outb(CIO, 0x0b);
	outb(CIO, 0x60);
	outb(CIO, 0x0b);
	outb(CIO, 0xc0);
	outb(CIO, 0x01);
	outb(CIO, 0x20);
	evi();
	outb(CIO, 0x0b);
	outb(CIO, 0x06);
	outb(CIO, 0x00);
	outb(CIO, 0x84);
}

/*
 * stop the clock
 */
clkstop()
{
	unsigned char c;

	outb(CIO, 0x01);
	c = inb(CIO);
	outb(CIO, 0x01);
	outb(CIO, c & ~0x60);
}
