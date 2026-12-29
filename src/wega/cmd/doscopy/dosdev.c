/**************************************************************************
***************************************************************************
 
	W E G A - Quelle	(C) TU KMSt / ZFT/KEAW  Abt. WAE - 1988
	Programm: dosdev.c
 
	Bearbeiter	: P. Hoge
	Datum		: 24.11.89
	Version		: 1.3
 
***************************************************************************
**************************************************************************/

/* Bereitstellen von DCP-Disk Informationen */

#include "dos.h"
#include <signal.h>

/* dosdev() oeffnet DCP-Geraetefiles und
 * belegt Struktur dosdisc mit gueltigen Werten.
 * Das vorher geoeffnete Geraet wird geschlossen.
 */
dosdev(fn,mode,dp)
char *fn;
int mode;
register struct dosdisc *dp;
{
 register int i, bps, fat=0;
 unsigned long off=0;
 unsigned char b[17];	/* Boot-Record-Informationen */
 static int old = -1;
 unsigned res;		/* reservierte Sektoren am Anfang */
 long len;		/* Bytes einer FAT */

 if (old >= 0)
	close(old);
 fatrst();
 faterr = 0;

 if ((dp->fd=open(fn,mode)) < 0)
	return(-1);
 old = dp->fd;

 if (mode) {	/* nicht read only */
	signal(SIGALRM, SIG_IGN);
	signal(SIGHUP, SIG_IGN);
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	signal(SIGTERM, SIG_IGN);
 }

 /* Ermitteln ob Floppy oder Harddisk */

 lseek(dp->fd,(long)0,0);
 if (read(dp->fd,b,1) != 1)
	return(-1);
 if (b[0] != 0xeb) { /* Harddisk */
	lseek(dp->fd,(long)0x1be,0);
	i = 4;
	while (i--) {
		if (read(dp->fd,b,16) != 16)
			return(-1);
		if (b[4] == 1) { /* DCP-Partion */
			fat = 12;
			break;
		}
		if (b[4] == 4) {
			fat = 16;
			break;
		}
	}
	if (fat == 0)
		return(-1);
	off = (((long)b[10]<<16) + b[9]*256 + b[8]) * 512;
 }

 lseek(dp->fd,off+11,0);
 if (read(dp->fd,b,17) != 17)
	return(-1);
 bps = b[1]*256+b[0];
 res = b[4]*256+b[3];
 dp->fatnum = b[5];
 dp->dirnum = b[7]*256+b[6];
 dp->clustsiz = b[2] * bps;
 dp->vol = b[9]*256 + b[8];
 if (bps == 0 || dp->fatnum == 0 || dp->clustsiz == 0)
	return(-1);		/* keine DCP-Disk */
 len = (long)(b[12]*256+b[11]) * bps;
 dp->fat1 = (long)res*bps + off;
 dp->maindir = dp->fat1 + len*dp->fatnum;
 dp->data = dp->maindir + dp->dirnum*32L;
 if ((long)dp->vol*bps <= dp->data - off)
	return(-1);
 dp->nclust = ((long)dp->vol*bps - (dp->data - off)) / dp->clustsiz;

 if (fat == 0) {
	if (dp->nclust > 4095)
		fat = 16;
	else
		fat = 12;
 }
 /* nicht mehr Cluster, als die FAT Eintraege hat */
 len = fat == 12 ? len*2/3 : len/2;
 if (dp->nclust > len-2)
	dp->nclust = len-2;
 dp->free = 2;
 dp->fatlen = fat;
 return(0);
}
