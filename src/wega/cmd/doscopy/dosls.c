/**************************************************************************
***************************************************************************
 
	W E G A - Quelle	(C) TU KMSt / ZFT/KEAW  Abt. WAE - 1988
	Programm: dosls.c
 
	Bearbeiter	: P. Hoge
	Datum		: 24.11.89
	Version		: 1.3
 
***************************************************************************

	Listet DCP-Dateien und -Verzeichnisse im WEGA-Format auf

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
 unsigned char upath[LMAX],dpath[LMAX];
 struct dosdisc dos;
 struct dostat dstat;
 struct dospos pos;

 argc--;
 if(argc == 0) {
   fprintf(stderr,"usage: dosls dosdev:[dirname] [dosdev:[dirname]] [...]\n");
   exit(1);
 }
 while (argc-- > 0) {
	if ((res=dosplit(*++argv,upath,dpath)) < 0) {
		status = 2;
		continue;
	}
	if (res == 2) {
		if ((res=dosrun("/bin/ls","-l",*argv)) != 0)
			status = res;
		continue;
	}
	if (dosdev(upath,0,&dos) < 0) {
		fprintf(stderr,"%s: Fehler in %s\n",arg0,upath);
		status = 2;
		continue;
	}
	if (*dpath != '\0') {
		/* Es handelt sich nicht um das Stammverzeichnis */
		res = dosopn(dpath,&dos,&dstat);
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
		if (!(dstat.attr & SUBDIR)) {
			pls(&dstat);
			continue;
		}
		printf("\n%s:/%s\n",upath,dpath);
		dirbeg(&dos,dstat.first,&pos);
 	}
	else { /* Ausgabe des Stammverzeichnisses */
		printf("\n%s:/\n",upath);
		dirbeg(&dos,0,&pos);
	}
	/* Ausgabe aller gueltigen Eintraege */
	while ((res=dirget(&dos,&pos,&dstat)) > 0)
		if (dstat.name[0] != 0xe5)
			pls(&dstat);
	if (res < 0) {
		fprintf(stderr,"%s: %s - Lesefehler\n",arg0,upath);
		status = 2;
	}
 } /* while */
 exit(status);
}

pls(pstat)
register struct dostat *pstat;
{
 if (pstat->attr & SUBDIR)
	printf("d");
 else
	printf("-");
 if (pstat->attr & READ_ONLY)
 	printf("r--r--r-");
 else
 	printf("rw-rw-rw");
 printf("- 1 dcp        ");
 printf("%6ld ",pstat->dim);
 printf("%2d %2d %2d:%2d ",pstat->date.month,pstat->date.day,pstat->time.hour,pstat->time.min);
 printf("%8.8s %3.3s\n",pstat->name, &pstat->name[8]);
}
