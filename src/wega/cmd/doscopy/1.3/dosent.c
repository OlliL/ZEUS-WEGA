/**************************************************************************
***************************************************************************
 
	W E G A - Quelle	(C) TU KMSt / ZFT/KEAW  Abt. WAE - 1988
	Programm: dosent.c
 
	Bearbeiter	: P. Hoge
	Datum		: 24.11.89
	Version		: 1.3
 
***************************************************************************
**************************************************************************/

/* Anlegen von Verzeichniseintraegen */

#include <time.h>
#include "dos.h"

/* dosslot
 * Sucht im Verzeichnis mit dem Cluster first (0: Stammverzeichnis)
 * einen freien Eintrag und legt seine Adresse in *adr ab.
 * Ein volles Unterverzeichnis bekommt einen Cluster dazu.
 * Liefert -1 bei Lesefehler, -2 bei Schreibfehler und
 * -5 falls kein Platz ist.
 */
dosslot(first,dp,adr)
unsigned first;
register struct dosdisc *dp;
long *adr;
{
 register int res;
 unsigned c, last;
 struct dospos pos;
 struct dostat st;

 dirbeg(dp,first,&pos);
 while ((res=dirget(dp,&pos,&st)) > 0)
	if (st.name[0] == 0xe5)
		break;
 if (res < 0)
	return(res);
 *adr = st.adr;
 if (*adr != 0)
	return(1);
 if ((last = pos.clust) == 0)
	return(-5);		/* Stammverzeichnis voll */
 if ((c=fatfree(dp)) == 0)
	return(faterr ? -1 : -5);
 if (dosclr(c,dp) < 0)
	return(-2);
 if ((res=fatput(c,0xffff,dp)) < 0 || (res=fatput(last,c,dp)) < 0)
	return(res);
 *adr = DOSADR(c,dp->clustsiz) + dp->data;
 return(1);
}

/* dosclr
 * Loescht den Inhalt des Clusters c.
 */
dosclr(c,dp)
unsigned c;
struct dosdisc *dp;
{
 register unsigned i, n;
 char buf[512];

 for (i = 0; i < sizeof(buf); i++)
	buf[i] = 0;
 lseek(dp->fd,DOSADR(c,dp->clustsiz) + dp->data,0);
 for (i = 0; i < dp->clustsiz; i += n) {
	n = dp->clustsiz < sizeof(buf) ? dp->clustsiz : sizeof(buf);
	if (write(dp->fd,buf,n) != n)
		return(-2);
 }
 return(1);
}

/* settime
 * Belegt Datum und Zeit mit den Werten von t.
 * Eine DCP-Disk kennt die Jahre von 1980 bis 2107.
 */
settime(stp,t)
register struct dostat *stp;
long *t;
{
 register struct tm *tp;
 struct tm *localtime();

 tp = localtime(t);
 stp->time.sec = tp->tm_sec;
 stp->time.min = tp->tm_min;
 stp->time.hour = tp->tm_hour;
 stp->date.day = tp->tm_mday;
 stp->date.month = tp->tm_mon + 1;
 stp->date.year = tp->tm_year + 1900;
 if (stp->date.year < 1980) {
	stp->date.year = 1980;
	stp->date.month = stp->date.day = 1;
	stp->time.sec = stp->time.min = stp->time.hour = 0;
 }
}

/* putde
 * Schreibt fuer das File stp auf dem Datentraeger dp
 * einen 32-Byte Verzeichniseintrag mit dem Attribut
 * stp->attr an die Adresse adr.
 * Liefert -2 bei Schreibfehler.
 */
putde(stp,adr,dp)
register struct dostat *stp;
long adr;
struct dosdisc *dp;
{
 register i;
 register unsigned tv;
 unsigned char buf[32];

 for (i = 0; i < 11; i++)
	buf[i] = stp->name[i];
 buf[11] = stp->attr;
 for (i = 12; i < 22; i++)
	buf[i] = '\0';

 tv = stp->time.hour * 2048 + stp->time.min * 32 + stp->time.sec / 2;
 buf[22] = tv % 256;
 buf[23] = tv / 256;
 tv = (stp->date.year - 1980) * 512 + stp->date.month * 32 + stp->date.day;
 buf[24] = tv % 256;
 buf[25] = tv / 256;
 buf[26] = stp->first % 256;
 buf[27] = stp->first / 256;
 buf[28] = stp->dim;
 buf[29] = stp->dim >> 8;
 buf[30] = stp->dim >> 16;
 buf[31] = stp->dim >> 24;
 lseek(dp->fd,adr,0);
 if (write(dp->fd,buf,32) != 32)
	return(-2);
 return(1);
}
