/**************************************************************************
***************************************************************************
 
	W E G A - Quelle	(C) TU KMSt / ZFT/KEAW  Abt. WAE - 1988
	Programm: dosrmdir.c
 
	Bearbeiter	: P. Hoge
	Datum		: 24.11.89
	Version		: 1.3
 
***************************************************************************

	Loeschen von DOS-Verzeichnissen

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
 char upath[LMAX],dpath[LMAX];
 struct dosdisc dos;

 argc--;
 if (argc == 0) {
	fprintf(stderr,"usage: dosrmdir dosdev:dirname\n");
	exit(1);
 }
 while (argc-- > 0) {
	if ((res=dosplit(*++argv,upath,dpath)) < 0) {
		status = 2;
		continue;
	}
	if (res == 2) {
		if ((res=dosrun("/bin/rmdir",*argv,(char *)0)) != 0)
			status = res;
		continue;
	}
	if (*dpath == '\0') {
		fprintf(stderr,"%s: falsches Verzeichnis angegeben\n",arg0);
		status = 2;
		continue;
	}
	if (dosdev(upath,2,&dos) < 0) {
		fprintf(stderr,"%s: Fehler in %s\n",arg0,upath);
		status = 2;
		continue;
	}
	res = deldir(dpath,&dos);
	switch (res) {
	case 0:
		fprintf(stderr,"%s: %s nicht gefunden\n",arg0,dpath);
		status = 2;
		break;
	case -1:
		fprintf(stderr,"%s: %s - Lesefehler\n",arg0,upath);
		status = 2;
		break;
	case -2:
		fprintf(stderr,"%s: %s - Schreibfehler\n",arg0,upath);
		status = 2;
		break;
	case -3:
		fprintf(stderr,"%s: %s ist kein Verzeichnis oder schreibgeschuetzt\n",arg0,dpath);
		status = 2;
		break;
	case -4:
		fprintf(stderr,"%s: %s ist nicht leer\n",arg0,dpath);
		status = 2;
		break;
	}
 }
 exit(status);
}

/* deldir
 * Loescht das DCP-Verzeichnis dir auf dem Datentraeger dp.
 * Liefert 0 ,wenn nicht gefuden ,
 *	  -1 ,bei Lesefehler ,
 *	  -2 ,bei Schreibfehler
 *	  -3 ,falls dir kein Verzeichnis bzw
 *	      schreibgeschuetzt und
 *	  -4 ,falls dir nicht leer ist.
 */
deldir(dir,dp)
char *dir;
register struct dosdisc *dp;
{
 struct dostat fnrec,ent;
 struct dospos pos;
 register int res;
 unsigned char delsign=0xe5;

 if ((res=dosopn(dir,dp,&fnrec)) < 1)
	return(res);
 if (!(fnrec.attr & SUBDIR) || fnrec.flag == RO || fnrec.first < 2 || fnrec.name[0] == '.')
	return(-3);
 dirbeg(dp,fnrec.first,&pos);
 while ((res=dirget(dp,&pos,&ent)) > 0)
	if (ent.name[0] != 0xe5 && ent.name[0] != '.')
		return(-4);
 if (res < 0)
	return(res);
 /* Verzeichnis ist leer -> als geloescht markieren */
 lseek(dp->fd,fnrec.adr,0);
 if (write(dp->fd,&delsign,1) != 1)
	return(-2);
 return(fatdel(&fnrec,dp));
}
