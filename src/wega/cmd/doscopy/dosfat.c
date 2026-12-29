/**************************************************************************
***************************************************************************
 
	W E G A - Quelle	(C) TU KMSt / ZFT/KEAW  Abt. WAE - 1988
	Programm: dosfat.c
 
	Bearbeiter	: P. Hoge
	Datum		: 24.11.89
	Version		: 1.3
 
***************************************************************************
**************************************************************************/

#include "dos.h"

/* der zuletzt gelesene Teil der FAT */
static unsigned char fatbuf[1024];
static long fatpos = -1;
static int fatlen;
int faterr = 0;

/* fatrst
 * Der gemerkte Teil der FAT gilt nicht mehr.
 */
fatrst()
{
 fatpos = -1;
}

/* fatget
 * Liefert den Wert des FAT-Eintrages ent.
 * Bei Lesefehler ist der Wert 1 (den gibt es in keiner FAT)
 * und faterr gesetzt.
 */
unsigned fatget(dp,ent)
register struct dosdisc *dp;
register unsigned ent;
{
 register unsigned i;
 long off;

 if (dp->fatlen == 12)
	off = (long)ent + ent/2;
 else
	off = 2L*ent;
 if (fatpos < 0 || off < fatpos || off+2 > fatpos+fatlen) {
	fatpos = off - off%512;
	lseek(dp->fd,(long)dp->fat1+fatpos,0);
	fatlen = read(dp->fd,fatbuf,1024);
	if (off+2 > fatpos+fatlen) {
		fatpos = -1;
		faterr = 1;
		return(1);
	}
 }
 i = off - fatpos;
 if (dp->fatlen != 12)
	return(fatbuf[i+1]*256 + fatbuf[i]);
 if (ent % 2 == 0)
	return((fatbuf[i+1]&0x0f)*256 + fatbuf[i]);
 return(fatbuf[i+1]*16 + fatbuf[i]/16);
}

/* dosnxt
 * Bereitstellen der naechsten Clusternummer,
 * liefert 0 bei Dateiende (und wenn der Eintrag
 * auf keinen Cluster des Datenbereiches zeigt)
 */
unsigned dosnxt(dp,clust)
struct dosdisc *dp;
unsigned clust;
{
 register unsigned nxt;

 nxt = fatget(dp,clust);
 if (nxt < 2 || nxt-2 >= dp->nclust)
	return(0);
 return(nxt);
}

/* fatput
 * Schreibt in alle FAT-Versionen fuer den Wert
 * des Eintrages ent den Wert val.
 * Liefert -1 bei Lesefehler
 * und -2 bei Schreibfehler.
 */
fatput(ent,val,dp)
register unsigned ent,val;
register struct dosdisc *dp;
{
 long off, fat, len;
 unsigned char b[2];
 int n;

 fatrst();
 len = (dp->maindir - dp->fat1) / dp->fatnum;
 fat = dp->fat1;
 off = dp->fatlen == 12 ? (long)ent + ent/2 : 2L*ent;
 for (n = 0; n < dp->fatnum; n++, fat += len) {
	b[0] = val%256;
	b[1] = val/256;
	if (dp->fatlen == 12) {
		val &= 0x0fff;
		lseek(dp->fd,fat+off,0);
		if (read(dp->fd,b,2) != 2)
			return(-1);
		if (ent % 2 == 0) {
			b[0] = val%256;
			b[1] = (b[1]&0xf0) + val/256;
		}
		else {
			b[1] = val/16;
			b[0] = (val%16)*16 + (b[0]&0x0f);
		}
	}
	lseek(dp->fd,fat+off,0);
	if (write(dp->fd,b,2) != 2)
		return(-2);
 }
 if (val == 0 && ent < dp->free)
	dp->free = ent;
 return(1);
}

/* fatfree
 * Liefert die naechste freie Clusternummer
 * auf dem Datentraeger dp, 0 falls die Disk voll
 * ist oder bei Lesefehler (faterr).
 */
unsigned fatfree(dp)
register struct dosdisc *dp;
{
 register unsigned c;

 for (c = dp->free; c-2 < dp->nclust; c++)
	if (fatget(dp,c) == 0) {
		dp->free = c;
		return(c);
	}
	else if (faterr)
		return(0);
 dp->free = c;
 return(0);
}

/* fatcnt
 * Liefert die Anzahl der freien Cluster
 */
unsigned fatcnt(dp)
register struct dosdisc *dp;
{
 register unsigned c, n = 0;

 for (c = dp->free; c-2 < dp->nclust; c++)
	if (fatget(dp,c) == 0)
		n++;
	else if (faterr)
		break;
 return(n);
}

/* fatdel
 * Gibt die Belegungskette der DCP-Datei stp
 * frei. Liefert -1 bei Lese- und -2 bei Schreibfehler.
 */
fatdel(stp,dp)
struct dostat *stp;
register struct dosdisc *dp;
{
 register int res;
 register unsigned first, next;

 next = stp->first;
 if (next < 2 || next-2 >= dp->nclust)	/* Datei ohne Cluster */
	return(1);
 while (next) {
	first = next;
	next = dosnxt(dp,first);
	if (faterr)
		return(-1);
	if ((res=fatput(first,0,dp)) < 0)
		return(res);
 }
 return(1);
}
