/*
 * the console of the boot program (ZEUS 3.21): a serial port, no interrupts
 */
char	siowstr[] = "@[$]sio.c		Rev : 4.4	06/28/84 17:45:09";

extern struct {
	int	s_port, s_x;
} ttyaddrs[];
extern int console;
extern unsigned char hpcpu;		/* M.s: which CPU board */

char	echoon = 1;
char	crlfon = 1;
int	mask = 0177;

/* the time constants of the baud rates: of the CPU board, of the HPCPU */
static unsigned baudtab[][2] = {
	0x0000,	0x0000,
	0x0000,	0x05fe,
	0x0000,	0x03fe,
	0x00af,	0x02b8,
	0x008f,	0x0239,
	0x0080,	0x01fe,
	0x0060,	0x017e,
	0x0040,	0x00fe,
	0x0020,	0x007e,
	0x0010,	0x003e,
	0x000c,	0x0028,
	0x0008,	0x001e,
	0x0004,	0x000e,
	0x0002,	0x0006,
	0x0001,	0x0002,
	0x0001,	0x0002
};
static unsigned char swbaud[] = { 0x0e, 0x0d, 0x09, 0x07 };	/* the switches of the board */
static char	sioinit0[] = { 0x18, 0x02, 0x00, 0x14, 0xcc, 0x03, 0xc1, 0x05, 0xea, 0x11, 0x04 };
static char	sioinit1[] = { 0x18, 0x14, 0xcc, 0x03, 0xc1, 0x05, 0xea, 0x11, 0x00 };
static char	sioinit2[] = { 0x00, 0x00, 0x02, 0x20, 0x03, 0xc1, 0x04, 0x44, 0x05, 0xea, 0x0b, 0x56, 0x0c, 0x00, 0x0d, 0x00, 0x0e, 0x01, 0x10, 0x10 };
static int	siodone = 0;

ttyinit()
{
	int spare[26];			/* not used */
	register port, baud;

	if (siodone == 0) {
		port = ttyaddrs[console].s_port;
		if (hpcpu) {
			baud = in(0xffc1) >> 4 & 3;
			sioinit2[13] = baudtab[swbaud[baud]][hpcpu] & 0xff;
			sioinit2[15] = baudtab[swbaud[baud]][hpcpu] >> 8 & 0xff;
			outb(port | 6, 9);
			outb(port | 6, 0xc0);
			otirb(port | 6, sioinit2, 20);
			otirb((port | 4) & ~2, sioinit2, 20);
		} else {
			otirb(port | 6, sioinit0, 11);
			otirb((port | 4) & ~2, sioinit1, 9);
		}
		siodone = 1;
	}
}

putchar(c)
register c;
{
	register port;

	ttyinit();
	port = ttyaddrs[console].s_port;
	if (crlfon && c == '\n')
		putchar('\r');
	while ((inb(port | 4) & 4) == 0)
		;
	outb(port & ~4, c);
	return(c);
}

getchar()
{
	register c;
	register port;

	ttyinit();
	port = ttyaddrs[console].s_port;
	while ((inb(port | 4) & 1) == 0)
		;
	c = inb(port & ~4) & mask;
	if (crlfon && c == '\r')
		c = '\n';
	if (echoon)
		putchar(c);
	return(c);
}
