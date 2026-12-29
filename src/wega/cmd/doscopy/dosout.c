/**************************************************************************
***************************************************************************
 
	W E G A - Quelle	(C) TU KMSt / ZFT/KEAW  Abt. WAE - 1988
	Programm: dosout.c
 
	Bearbeiter	: P. Hoge
	Datum		: 24.11.89
	Version		: 1.3
 
***************************************************************************
**************************************************************************/

#include "dos.h"

/* dosout
 * Gibt die Datei, welche durch 'file'
 * gekennzeichnet wird, in das File 'out' aus.
 * 'conv' zeigt Newlinekonvertierung an.
 * dosout liefert -1 bei Lesefehler und
 *		  -2 bei Schreibfehler
 */
dosout(file,out,dp,conv)
struct dostat *file;
int out;
register struct dosdisc *dp;
int conv;
{
 register i, j, len;
 unsigned next, n, max;
 long rest = file->dim;
 int cr = 0, end = 0;		/* CR gelesen, Dateiende gelesen */
 char buf[512], outbuf[513];

 max = dp->clustsiz < 512 ? dp->clustsiz : 512;
 next = file->first;
 if (next < 2 || next-2 >= dp->nclust)
	next = 0;
 for (; rest > 0 && !end; next = dosnxt(dp,next)) {
	if (next == 0 || faterr)
		return(-1);	/* die Kette ist kuerzer als die Datei */
	lseek(dp->fd,DOSADR(next,dp->clustsiz) + dp->data,0);
	for (n = 0; n < dp->clustsiz && rest > 0 && !end; n += max) {
		len = rest < max ? rest : max;
		if (read(dp->fd,buf,len) != len)
			return(-1);
		rest -= len;
		if (!conv) {		/* Binary-Copy */
			if (write(out,buf,len) != len)
				return(-2);
			continue;
		}
		for (i = j = 0; i < len; i++) {	/* CR LF -> LF */
			if (cr && buf[i] != '\n')
				outbuf[j++] = '\r';
			cr = 0;
			if (buf[i] == 0x1a) {	/* Dateiende */
				end++;
				break;
			}
			if (buf[i] == '\r')
				cr++;
			else
				outbuf[j++] = buf[i];
		}
		if (j && write(out,outbuf,j) != j)
			return(-2);
	}
 }
 if (cr && write(out,"\r",1) != 1)
	return(-2);
 return(1);
}
