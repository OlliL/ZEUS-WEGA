/**************************************************************************
***************************************************************************
 
	W E G A - Quelle	(C) TU KMSt / ZFT/KEAW  Abt. WAE - 1988
	Programm: dosdir.c
 
	Bearbeiter	: P. Hoge
	Datum		: 24.11.89
	Version		: 1.3
 
***************************************************************************

	Listet DCP-Dateien und -Verzeichnisse im DCP-Format auf

***************************************************************************
**************************************************************************/

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "dos.h"

main(argc,argv)
register char **argv;
{
 register char *arg0 = argv[0];
 register int status = 0,res;
 int dcnt;
 unsigned char upath[LMAX],dpath[LMAX];
 char label[12];
 struct dosdisc dos;
 struct dostat dstat,estat;
 struct dospos pos;

 argc--;
 if(argc == 0) {
   fprintf(stderr,"usage: dosdir dosdev:[dirname] [dosdev:[dirname]] [...]\n");
   exit(1);
 }
 while (argc-- > 0) {
	dcnt = 0;
	label[0] = '\0';
	if ((res=dosplit(*++argv,upath,dpath)) < 0) {
		status = 2;
		continue;
	}
	if (res == 2) {
		if ((res=dosrun("/bin/ls",*argv,(char *)0)) != 0)
			status = res;
		continue;
	}
	if (dosdev(upath,0,&dos) < 0) {
		fprintf(stderr,"%s: Fehler in %s\n",arg0,upath);
		status = 2;
		continue;
	}
	dirbeg(&dos,0,&pos);
	while (dirget(&dos,&pos,&estat) > 0)
		if (estat.name[0] != 0xe5 && (estat.attr&VOLUME_LABEL) != 0)
			strcpy(label,estat.name);
	if (*dpath != '\0') {
		/* Es handelt sich nicht um das Stammverzeichnis */
		res=dosopn(dpath,&dos,&dstat);
		if (res == 0) {
			fprintf(stderr,"%s: %s nicht gefunden\n",arg0,dpath);
			status = 2;
			continue;
		}
		if (res < 0) {
			fprintf(stderr,"%s: %s - Lesefehler\n",arg0,upath);
			status = 2;
			continue;
		}
		pkopf(upath,dpath,label);
		if (!(dstat.attr & SUBDIR)) {
			pdir(&dstat);
			bytefree(1,&dos);
			continue;
		}
		dirbeg(&dos,dstat.first,&pos);
	}
	else { /* Ausgabe des Stammverzeichnisses */
		pkopf(upath,(char *)0,label);
		dirbeg(&dos,0,&pos);
	}

	/* Ausgabe aller gueltigen Eintraege */
	while ((res=dirget(&dos,&pos,&estat)) > 0)
		if (estat.name[0] != 0xe5 && (estat.attr&VOLUME_LABEL) == 0) {
			pdir(&estat);
			dcnt++;
		}
	if (res < 0) {
		fprintf(stderr,"%s: %s - Lesefehler\n",arg0,upath);
		status = 2;
	}
	bytefree(dcnt,&dos);

 } /* while */
 exit(status);
}

pkopf(lw,dpath, label)
char *lw,*dpath, *label;
{
 printf("\nVolume in %s hat Label: %s\n",lw, label);
 if (dpath != 0)
	printf("Verzeichnis von %s:/%s\n\n",lw,dpath);
 else
	printf("Verzeichnis von %s:/\n\n",lw);
}


pdir(pstat)
register struct dostat *pstat;
{
 if (pstat->attr & SUBDIR) {
	printf("%8.8s%3.3s ",pstat->name, &pstat->name[8]);
	printf("  <DIR>   ");
 } else {
	printf("%8.8s %3.3s",pstat->name, &pstat->name[8]);
	printf("%9ld ",pstat->dim);
 }
 printf("%2d-%02d-%02d ",pstat->date.month,pstat->date.day,pstat->date.year%100);
 printf("%2d:%2d\n",pstat->time.hour,pstat->time.min);
}

/* bytefree
 * Gibt die Anzahl der Dateien und der freien
 * Byte auf dem Bildschirm aus
 */
bytefree(dcnt,dp)
int dcnt;		/* Anz. Dateien im Verzeichnis */
register struct dosdisc *dp;
{
 long free;

 free = (long)fatcnt(dp) * dp->clustsiz;
 if (faterr)
	printf("       %d Datei(en)    ??? Bytes frei\n",dcnt);
 else
	printf("       %d Datei(en)    %ld Bytes frei\n",dcnt,free);
}
