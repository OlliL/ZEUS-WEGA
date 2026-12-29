/**************************************************************************
***************************************************************************
 
	W E G A - Quelle	(C) TU KMSt / ZFT/KEAW  Abt. WAE - 1988
	Programm: dosmkdir.c
 
	Bearbeiter	: P. Hoge
	Datum		: 24.1.89
	Version		: 1.3
 
***************************************************************************

	Erzeugen von DCP-Verzeichnissen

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
	fprintf(stderr,"usage: dosmkdir dosdev:dirname\n");
	exit(1);
 }
 while (argc-- > 0) {
	if ((res=dosplit(*++argv,upath,dpath)) < 0) {
		status = 2;
		continue;
	}
	if (res == 2) {
		if ((res=dosrun("/bin/mkdir",*argv,(char *)0)) != 0)
			status = res;
		continue;
	}
	if (*dpath == '\0') {
		fprintf(stderr,"%s: kein DCP-Pfad angegeben\n",arg0);
		status = 2;
		continue;
	}
	if (dosdev(upath,2,&dos) < 0) {
		fprintf(stderr,"%s: Fehler in %s\n",arg0,upath);
		status = 2;
		continue;
	}
	res = msubdir(dpath,&dos);
	switch (res) {
	case 0:
		fprintf(stderr,"%s: uebergeordnetes Verzeichnis fehlt\n",arg0);
		status = 2;
		break;
	case -1:
		fprintf(stderr,"%s: %s - existiert bereits\n",arg0,dpath);
		status = 2;
		break;
	case -2:
		fprintf(stderr,"%s: %s - Schreibfehler\n",arg0,upath);
		status = 2;
		break;
	case -3:
		fprintf(stderr,"%s: %s - Lesefehler\n",arg0,upath);
		status = 2;
		break;
	case -5:
		fprintf(stderr,"%s: %s - kein Platz\n",arg0,upath);
		status = 2;
		break;
	}
 }
 exit(status);
}

/* msubdir
 * Traegt das Unterverzeichnis subdir
 * auf dem Datentraeger dp ein.
 * Liefert 0 falls das uebergeordnete
 * Verzeichnis nicht existiert ,
 *	  -1 falls subdir bereits existiert,
 *	  -2 bei Schreibfehler,
 *	  -3 bei Lesefehler und
 *	  -5 falls kein Platz ist
 */
msubdir(subdir,dp)
char *subdir;
register struct dosdisc *dp;
{
 struct dostat new,ent;
 register int res;
 register char *file;
 char s[LMAX], *strrchr();
 long adr,up,time(),zeit;
 unsigned dir;

 strcpy(s,subdir);
 while (*s && s[strlen(s)-1] == '/')
	s[strlen(s)-1] = '\0';
 if ((res=dosopn(s,dp,&new)) < 0)
	return(-3);
 if (res > 0)
	return(-1);

 /* das uebergeordnete Verzeichnis */
 dir = 0;
 if ((file=strrchr(s,'/')) == 0)
	file = s;
 else {
	*file++ = '\0';
	if ((res=dosopn(s,dp,&ent)) < 0)
		return(-3);
	if (res == 0 || !(ent.attr & SUBDIR))
		return(0);
	dir = ent.first;
 }

 dosname(file,new.name);
 new.attr = SUBDIR;
 new.dim = 0;
 zeit = time((long *)0);
 settime(&new,&zeit);

 /* erst der eigene Cluster mit . und .., dann der Eintrag im
  * uebergeordneten Verzeichnis: fehlt der Platz, bleibt alles wie es war
  */
 if ((new.first=fatfree(dp)) == 0)
	return(faterr ? -3 : -5);
 if ((res=fatput(new.first,0xffff,dp)) > 0 && (res=dosclr(new.first,dp)) > 0) {
	up = DOSADR(new.first,dp->clustsiz) + dp->data;
	ent = new;
	dosname(".",ent.name);
	res = putde(&ent,up,dp);
	dosname("..",ent.name);
	ent.first = dir;
	if (res > 0)
		res = putde(&ent,up+32,dp);
	if (res > 0)
		res = dosslot(dir,dp,&adr);
	if (res > 0)
		res = putde(&new,adr,dp);
 }
 if (res < 0) {
	fatdel(&new,dp);
	return(res == -1 ? -3 : res);
 }
 return(1);
}
