/**************************************************************************
***************************************************************************
 
	W E G A - Quelle	(C) TU KMSt / ZFT/KEAW  Abt. WAE - 1988
	Programm: dosopn.c
 
	Bearbeiter	: P. Hoge
	Datum		: 24.11.89
	Version		: 1.3
 
***************************************************************************
**************************************************************************/

#include "dos.h"

/* dosopn
 * Durchmustert ein DCP-Verzeichnis,
 * uebergibt die Adresse  einer Struktur dostat
 * fuer die durch path beschriebene Datei.
 * Liefert -1 bei Fehler und 0 wenn nicht gefunden
 */
dosopn(path,dp,stp)
register char *path;
register struct dosdisc *dp;
register struct dostat *stp;
{
 char s[LMAX],*p;
 unsigned char name[12];
 unsigned dir = 0;		/* Cluster des Verzeichnisses, 0: Stamm */
 int res = 1;
 struct dospos pos;
 char *strchr();

 strcpy(s,path);
 path = s;
 stp->attr = SUBDIR;		/* fuer den leeren Pfad: Stammverzeichnis */
 stp->mode = _SDIR;
 stp->flag = RW;
 stp->first = 0;
 stp->adr = 0;
 while (*path == '/')
	path++;
 while (*path != '\0') {
	if (!(stp->attr & SUBDIR))
		return(0);	/* eine Datei ist kein Verzeichnis */
	dir = stp->first;
 	if ((p=strchr(path,'/')) != 0)
		*p++ = '\0';
	else
		p = &path[strlen(path)];
	while (*p == '/')
		p++;
	dosname(path,name);
	dirbeg(dp,dir,&pos);
	while ((res=dirget(dp,&pos,stp)) > 0)
		if (!(stp->attr & VOLUME_LABEL) && strcmp(stp->name,name) == 0)
			break;
	if (res < 1)
		return(res);
	path = p;
 }
 return(1);
}

/* dosname
 * Bildet aus dem Namen fn die 11 Zeichen eines
 * Verzeichniseintrages.
 */
dosname(fn,name)
register char *fn;
register unsigned char *name;
{
 register int i;

 for (i = 0; i < 11; i++)
	name[i] = ' ';
 name[11] = '\0';
 if (strcmp(fn,".") == 0 || strcmp(fn,"..") == 0) {
	while (*fn)
		*name++ = *fn++;
	return;
 }
 for (i = 0; *fn && *fn != '.'; fn++)
	if (i < 8)
		name[i++] = *fn;
 if (*fn == '.')
	for (i = 8, fn++; *fn && i < 11; )
		name[i++] = *fn++;
}

/* dirbeg
 * Beginnt das Lesen des Verzeichnisses mit dem
 * Cluster first (0: Stammverzeichnis).
 */
dirbeg(dp,first,ps)
register struct dosdisc *dp;
unsigned first;
register struct dospos *ps;
{
 if (first < 2 || first-2 >= dp->nclust) {
	ps->clust = 0;
	ps->cnt = dp->dirnum;
	ps->adr = dp->maindir;
 }
 else {
	ps->clust = first;
	ps->cnt = dp->clustsiz/32;
	ps->adr = DOSADR(first,dp->clustsiz)+dp->data;
 }
 ps->left = dp->nclust;
}

/* dirget
 * Liest den naechsten Eintrag, auch ueber die Grenze eines
 * Clusters. Liefert -1 bei Lesefehler und 0 am Ende:
 * stp->adr ist dann die Adresse des ersten nie benutzten
 * Eintrages oder 0, wenn das Verzeichnis voll ist.
 */
dirget(dp,ps,stp)
register struct dosdisc *dp;
register struct dospos *ps;
register struct dostat *stp;
{
 register unsigned nxt;
 int res;

 stp->adr = 0;
 if (ps->cnt == 0) {
	if (ps->clust == 0 || ps->left-- == 0)
		return(0);
	if ((nxt=dosnxt(dp,ps->clust)) == 0)
		return(faterr ? -1 : 0);
	ps->clust = nxt;
	ps->cnt = dp->clustsiz/32;
	ps->adr = DOSADR(nxt,dp->clustsiz)+dp->data;
 }
 lseek(dp->fd,ps->adr,0);
 res = getde(dp->fd,stp);
 stp->adr = ps->adr;
 if (res > 0) {
	ps->adr += 32;
	ps->cnt--;
 }
 return(res);
}

/* getde
 * liest einen 32-Byte Verzeichniseintrag und belegt
 * dostat mit den Dateiparametern.
 * Beachte: Der Bytezaehler muss vorher auf das erste
 * Byte des Eintrages zeigen !
 * Die Funktion liefert 0, wenn keine gueltigen Eintraege
 * mehr im Verzeichnis stehen und -1 bei Lesefehler.
 */
getde(fd,stat_buf)
register int fd;
register struct dostat *stat_buf;
{
 register int i;
 register unsigned date,time;
 unsigned char dirbuf[32];

 if (read(fd,dirbuf,32)!=32)
	return(-1);

 for (i=0;i<11;i++)
	stat_buf->name[i]=dirbuf[i];
 stat_buf->name[i]='\0';

 if (stat_buf->name[0]=='\0')
	return(0);

 if (dirbuf[11]&0x01)
	stat_buf->flag = RO;
 else
	stat_buf->flag = RW;
 stat_buf->attr = dirbuf[11];
 if (dirbuf[11]&0x02)
	stat_buf->mode = _BLOCKED;
 else if (dirbuf[11]&0x04)
	stat_buf->mode = _SYSDAT;
 else if (dirbuf[11]&0x10)
	stat_buf->mode = _SDIR;
 else
	stat_buf->mode = _FILE;

 stat_buf->first=dirbuf[27]*256+dirbuf[26];
 stat_buf->dim=dirbuf[31]*16777216+dirbuf[30]*65536+dirbuf[29]*256+dirbuf[28];
 date=dirbuf[25]*256 + dirbuf[24];
 time=dirbuf[23]*256 + dirbuf[22];

 stat_buf->date.year=date/512 + 1980;
 stat_buf->date.month=(date&0x01ff)/32;
 stat_buf->date.day=date&0x001f;

 stat_buf->time.hour=time/2048;
 stat_buf->time.min=(time&0x07ff)/32;
 stat_buf->time.sec=(time&0x001f)*2;
 return(1);
}
