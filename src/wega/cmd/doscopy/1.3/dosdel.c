/**************************************************************************
***************************************************************************
 
	W E G A - Quelle	(C) TU KMSt / ZFT/KEAW  Abt. WAE - 1988
	Programm: dosdel.c
 
	Bearbeiter	: P. Hoge
	Datum		: 24.11.89
	Version		: 1.3
 
***************************************************************************
**************************************************************************/

#include "dos.h"

/* dosdel
 * Loescht die DCP-Datei fn auf dem Datentraeger dp.
 * Liefert 0, wenn nicht gefunden,
 *	  -1, bei Lesefehler,
 *	  -2, bei Schreibfehler und
 *	  -3, falls fn ein Verzeichnis bzw
 *	      schreibgeschuetzt ist.
 */
dosdel(fn,dp)
char *fn;
register struct dosdisc *dp;
{
 struct dostat fnrec;
 unsigned char delsign=0xe5;
 int res;

 if ((res=dosopn(fn,dp,&fnrec)) < 1)
	return(res);
 if ((fnrec.attr & SUBDIR) || fnrec.flag == RO)
	return(-3);
 lseek(dp->fd,fnrec.adr,0);
 if (write(dp->fd,&delsign,1) != 1)
	return(-2);
 return(fatdel(&fnrec,dp));
}
