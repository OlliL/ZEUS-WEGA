/******************************************************************************
*******************************************************************************
 
	W E G A - Quelle	(C) ZFT/KEAW Abt. Basissoftware - 1988
 
	Standalone	Modul:	u130set.c
 
	Bearbeiter:	P. Hoge
	Datum:		10.5.88
	Version:	1.1
 
*******************************************************************************

	Datum/Zeit des Uhrmoduls U130 setzen
	Gueltig: 1.1.80 - 31.12.2019

*******************************************************************************
******************************************************************************/
 

#include "../../../uts/dev/clock/clock.h"

/* das Datum (Jahr 0 bis 99); die Zeit laeuft weiter */
int
u130dat(year, month, day)
register year, month, day;
{
	outvalue(0x02);		/* Datum einstellen */
	outvalue(0x03);		/* Korrektur Monat */
	outvalue(0x00);
	while ((invalue(U130D5,1) + invalue(U130D6,1)*10) != month)
		;
	outvalue(0x01);		/* Korrektur Zehnerstelle Tag */
	outvalue(0x00);
	while (invalue(U130D3+2,1) != day/10)
		;
	outvalue(0x01);		/* Korrektur Einerstelle Tag */
	outvalue(0x00);
	while (invalue(U130D3,1) != day%10)
		;
	outvalue(0x01);		/* Korrektur Zehnerstelle Jahr */
	outvalue(0x00);
	while (invalue(U130D1+2,1) != year/10)
		;
	outvalue(0x01);		/* Korrektur Einerstelle Jahr */
	outvalue(0x00);
	while (invalue(U130D1,1) != year%10)
		;
	outvalue(0x02);		/* Korrektur Ende */
	outvalue(0x00);
	return(1);
}

/* die Zeit; sie steht bis u130go() */
int
u130tim(hour, mins)
register hour, mins;
{
	outvalue(0x01);		/* Zeit stellen */
	outvalue(0x00);
	outvalue(0x02);		/* Sekunden auf Null */
	outvalue(0x00);
	outvalue(0x01);
	outvalue(0x00);
	outvalue(0x01);		/* Korrektur Stunden */
	outvalue(0x00);
	while ((invalue(U130D5,1) + invalue(U130D6,1)*10) != hour)
		;
	outvalue(0x01);		/* Korrektur Zehner-Minuten */
	outvalue(0x00);
	while (invalue(U130D3+2,1) != mins/10)
		;
	outvalue(0x01);		/* Korrektur Einer-Minuten */
	outvalue(0x00);
	while (invalue(U130D3,1) != mins%10)
		;
	outvalue(0x01);		/* Korrektur Stop */
	outvalue(0x00);
	return(1);
}

u130go()
{
	outvalue(0x01);		/* Start der Zeit */
	outvalue(0x00);
}
