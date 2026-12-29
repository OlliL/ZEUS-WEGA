/**************************************************************************
***************************************************************************
 
	W E G A - Quelle	(C) TU KMSt / ZFT/KEAW  Abt. WAE - 1988
	Programm: dosin.c
 
	Bearbeiter	: P. Hoge
	Datum		: 24.11.89
	Version		: 1.3
 
***************************************************************************
**************************************************************************/

#include "dos.h"
#include <sys/types.h>
#include <sys/stat.h>

/* der noch nicht geschriebene Cluster */
static char *cbuf = 0;
static unsigned cpos;			/* Bytes darin */
static unsigned clast;			/* letzter Cluster der Datei */

char *malloc();

/* dosin
 * Schreibt das WEGA-File 'in' auf den
 * Datentraeger dp unter dem Namen fn.
 * Ist fn schon vorhanden wird die alte
 * Version geloescht, aber erst, wenn das WEGA-File
 * lesbar ist und der Platz reicht.
 * Liefert 0 falls das uebergeordnete
 * Verzeichnis nicht existiert,
 *	  -1 bei Lesefehler,
 *	  -2 bei Schreibfehler und
 *	  -3 falls fn ein Verzeichnis oder
 *	     schreibgeschuetzt ist.
 *	  -4 Lesefehler in wega
 *	  -5 falls kein Platz ist
 */
dosin(in, fn, dp, conv)
char *in, *fn;
register struct dosdisc *dp;
int conv;
{
 register int i, len;
 int infd, res, old;
 long adr, need, have;
 unsigned dir;
 struct stat instat;
 struct dostat fnrec, dirrec;
 char *file, s[LMAX], buf[512];
 char *strrchr();

 if (strlen(fn) >= LMAX)
	return(0);
 if (cbuf == 0 && (cbuf = malloc(dp->clustsiz)) == 0)
	return(-4);

 /* das Verzeichnis */
 strcpy(s, fn);
 if ((file = strrchr(s, '/')) == 0) {
	file = s;
	dir = 0;
 }
 else {
	*file++ = '\0';
	if ((res = dosopn(s, dp, &dirrec)) < 1)
		return(res);
	if (!(dirrec.attr & SUBDIR))
		return(0);
	dir = dirrec.first;
 }
 if (*file == '\0')
	return(-3);

 /* eine alte Version */
 if ((old = dosopn(fn, dp, &fnrec)) < 0)
	return(old);
 if (old && ((fnrec.attr & SUBDIR) || fnrec.flag == RO))
	return(-3);

 /* Oeffnen des WEGA-Files */
 if ((infd = open(in, 0)) < 0)
	return(-4);
 if (fstat(infd, &instat) < 0 || (instat.st_mode & S_IFMT) == S_IFDIR) {
	close(infd);
	return(-4);
 }
 if ((instat.st_mode & S_IFMT) == S_IFREG) {	/* reicht der Platz ? */
	need = instat.st_size;
	if (conv) {
		while ((len = read(infd, buf, sizeof(buf))) > 0)
			for (i = 0; i < len; i++)
				if (buf[i] == '\n')
					need++;
		lseek(infd, 0L, 0);
	}
	need = (need + dp->clustsiz - 1) / dp->clustsiz;
	have = fatcnt(dp);
	if (old && fnrec.first >= 2) {
		unsigned c = fnrec.first;

		do
			have++;
		while ((c = dosnxt(dp, c)) != 0 && have <= dp->nclust);
	}
	if (faterr || have < need) {
		close(infd);
		return(faterr ? -1 : -5);
	}
 }
 if (old && (res = dosdel(fn, dp)) < 1) {
	close(infd);
	return(res);
 }

 /* fnrec wird mit Werten von infd belegt */
 dosname(file, fnrec.name);
 fnrec.attr = ARCHIVE;
 settime(&fnrec, &instat.st_mtime);
 fnrec.first = 0;
 fnrec.dim = 0;

 /* Uebertragen der Daten */
 cpos = 0;
 clast = 0;
 res = 1;
 while (res > 0 && (len = read(infd, buf, sizeof(buf))) != 0) {
	if (len < 0) {
		res = -4;
		break;
	}
	for (i = 0; i < len && res > 0; i++) {
		if (conv && buf[i] == '\n')	/* CR einfuegen */
			res = putch('\r', &fnrec, dp);
		if (res > 0)
			res = putch(buf[i], &fnrec, dp);
	}
 }
 close(infd);
 if (res > 0 && cpos)
	res = flclust(&fnrec, dp);

 /* Schreiben des Verzeichniseintrages */
 if (res > 0)
	res = dosslot(dir, dp, &adr);
 if (res > 0)
	res = putde(&fnrec, adr, dp);
 if (res < 0)
	fatdel(&fnrec, dp);
 return(res);
}

/* putch
 * Haengt ein Zeichen an die Datei stp an.
 */
putch(c, stp, dp)
char c;
struct dostat *stp;
struct dosdisc *dp;
{
 cbuf[cpos++] = c;
 stp->dim++;
 if (cpos == dp->clustsiz)
	return(flclust(stp, dp));
 return(1);
}

/* flclust
 * Schreibt den Cluster in cbuf und haengt ihn an die
 * Belegungskette. Liefert -1 bei Lesefehler, -2 bei
 * Schreibfehler und -5 falls die Disk voll ist.
 */
flclust(stp, dp)
struct dostat *stp;
register struct dosdisc *dp;
{
 register unsigned c;
 int res;

 while (cpos < dp->clustsiz)
	cbuf[cpos++] = 0;
 cpos = 0;
 if ((c = fatfree(dp)) == 0)
	return(faterr ? -1 : -5);
 lseek(dp->fd, DOSADR(c, dp->clustsiz) + dp->data, 0);
 if (write(dp->fd, cbuf, dp->clustsiz) != dp->clustsiz)
	return(-2);
 if ((res = fatput(c, 0xffff, dp)) < 0)
	return(res);
 if (clast == 0)
	stp->first = c;
 else if ((res = fatput(clast, c, dp)) < 0) {
	fatput(c, 0, dp);
	return(res);
 }
 clast = c;
 return(1);
}
