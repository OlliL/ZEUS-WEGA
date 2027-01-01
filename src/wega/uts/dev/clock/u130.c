/******************************************************************************
*******************************************************************************
 
	W E G A - Quelle	(C) ZFT/KEAW Abt. Basissoftware - 1988
 
	KERN 3.2	Modul:	u130.c
 
	Bearbeiter:	P. Hoge
	Datum:		10.5.88
	Version:	1.1
 
*******************************************************************************

	Datum/Zeit des Uhrmoduls U130
	Gueltig: 1.1.70 - 31.12.2037

*******************************************************************************
******************************************************************************/
 

#include "clock.h"

int
u130fnd()
{
	return(inb(U130BASE) == U130ID);
}

long
u130get()
{
	register d1, d2, d3;
	register i, n;
	int year, month;
	long time;

	for (n = 0; n < 3; n++) {
		outvalue(0x02);			/* Umschalten auf Datum */
		year = rdvalue(U130D1);
		i = rdvalue(U130D3);		/* Tag */
		month = rdvalue(U130D5);
		outvalue(0x00);
		if (clksec(year, month, i, 0, 0, 1) == 0)
			return(0L);
		if (year == 0 && month == 1 && i == 1)
			return(0L);		/* 1.1.2000: here it starts without a battery, nobody has set it */

		d1 = inb(U130D6) & 0x28;	/* Umschalten auf Zeit */
		if (d1 == 0x08 || d1 == 0x20) {
			outvalue(0x02);
			outvalue(0x00);
		}
		for (d3 = 30000; (d1 = rdvalue(U130D1)) == 59; d3--)	/* Sekunden */
			if (d3 == 0)
				return(0L);		/* die Uhr steht */
		d2 = rdvalue(U130D3);		/* Minuten */
		d3 = rdvalue(U130D5);		/* Stunden */
		time = clksec(year, month, i, d3, d2, d1);
		if (time == 0)
			return(0L);

		outvalue(0x02);			/* Mitternacht dazwischen: noch einmal */
		d2 = rdvalue(U130D3);
		outvalue(0x00);
		if (d2 == i)
			break;
	}
	return(time);
}

/* die Tasten: Bit 0 VT, Bit 1 HT */
outvalue(t)
register t;
{
	outb(U130BASE, t);
	t = 10000;
	while (t--)
		;
}

rdvalue(addr)
unsigned addr;
{
	register d1, d2;

	d1 = invalue(addr, 0);
	d2 = invalue(addr+2, 0);
	if (d1 > 9 || d2 > 9)		/* unlesbar */
		return(-1);
	return(d1 + d2*10);
}

/* eine Stelle; 0xff: unlesbar. flag: beim Stellen blinkt die Stelle, dunkel ist sie keine 0 */
invalue(addr, flag)
register addr;
register flag;
{
	register seg7, takt;

	seg7 = inb(addr);
	if (seg7 != inb(addr))
		seg7 = inb(addr);
	takt = seg7 & 0x80;		/* nur gueltig bei 6. Stelle */
	if (seg7 & 0x20)
		seg7 = ~seg7;
	if (addr == U130D6)
		seg7 &= 0x07;
	seg7 &= 0x1f;
	if (seg7 == 0x0f)		/* case ist wesentlich laenger */
		return(0);
	if (seg7 == 0x00 && (flag == 0 || (addr == U130D6 && takt)))
		return(0);
	if (seg7 == 0x02)
		return(1);
	if (seg7 == 0x17 || seg7 == 0x05)
		return(2);
	if (seg7 == 0x13)
		return(3);
	if (seg7 == 0x1a)
		return(4);
	if (seg7 == 0x19)
		return(5);
	if (seg7 == 0x1d)
		return(6);
	if (seg7 == 0x03)
		return(7);
	if (seg7 == 0x1f)
		return(8);
	if (seg7 == 0x1b)
		return(9);
	return(0xff);
}
