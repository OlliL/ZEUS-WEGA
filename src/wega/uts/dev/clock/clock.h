/*
 * clock.h: the two clock modules of the P8000, U130 and RTC-72421 (Epson). What reads them is here and goes into the kernel (LIB2) and into
 * sa.timer; what sets them is in cmd/standalone/sa.timer
 */

/* U130: a quartz clock with a display of six digits. Read: the segments of a digit; written to U130BASE: its three keys */
#define U130BASE	0xfef1		/* the keys; read: U130ID */
#define U130ID		0xbf
#define U130D1		0xfef5		/* the digits, from the right: year or seconds, */
#define U130D3		0xfef9		/* day or minutes, */
#define U130D5		0xfefd		/* month or hours */
#define U130D6		0xfeff

/* RTC-72421: 16 registers of 4 bits, at every second address. The bits 4 to 7 of a byte that is read are open */
#define R421REG(n)	(0xfde1 + 2 * (n))
#define R421SEC		0		/* the digits, the low one first: seconds, minutes, hours, day, month, year */
#define R421MIN		2
#define R421HOUR	4
#define R421DAY		6
#define R421MON		8
#define R421YEAR	10
#define R421WDAY	12		/* the day of the week, 0: Sunday */
#define R421D		13		/* control register D: */
#define R421HOLD	01
#define R421BUSY	02
#define R421IRQF	04		/* the manual: always write 1 */
#define R421E		14		/* control register E: */
#define R421MASK	01		/* no pulses, no interrupts */
#define R421F		15		/* control register F: */
#define R421RST		01
#define R421STOP	02
#define R42124H		04		/* a change of this bit can destroy hour, day, month and year */

int	u130fnd(), r421fnd();		/* 1: the module is there */
long	u130get(), r421get();		/* the seconds since 1.1.1970; 0: no valid time */
long	clksec();
