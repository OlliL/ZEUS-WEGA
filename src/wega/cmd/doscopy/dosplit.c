/**************************************************************************
***************************************************************************
 
	W E G A - Quelle	(C) TU KMSt / ZFT/KEAW  Abt. WAE - 1988
	Programm: dosplit.c
 
	Bearbeiter	: P. Hoge
	Datum		: 24.11.89
	Version		: 1.3
 
***************************************************************************
**************************************************************************/

#include <stdio.h>
#include <ctype.h>
#include "dos.h"

#define STANDARD "/etc/default/dos"

/* dosplit
 * Teilt einen Pfad in die DCP- und
 * WEGA-Bestandteile.
 * Dabei wird das Verzeichnis /etc/default/dos
 * ausgewertet und im DCP-Pfad werden
 * Klein- in Grossbuchstaben umgewandelt.
 * Bei Fehler liefert dosplit -1
 */

dosplit(path,upath,dpath)
register char *path,*upath,*dpath;
{
	char *p,*h,line[LMAX],lw,*strrchr(), *getenv();
	FILE *fp;
	int mlen, found=0;

	*upath = *dpath = '\0';
	if (strlen(path) >= LMAX) {
		fprintf(stderr,"%s: Pfadname zu lang\n",path);
		return(-1);
	}
	strcpy(upath,path);

	if ((p=strrchr(path,':')) == 0)
		/* kein DCP-Pfad */
		return(2); /* keine DCP-Datei angegeben */

	if ((mlen = strlen(path) - strlen(p)) == 1) {
		/* vor ':' ist Laufwerksbuchstabe angegeben */

		fp = 0;
		if ((h=getenv("HOME")) != 0 && strlen(h) < LMAX-5) {
			strcpy(line,h);
			strcat(line,"/.dos");
			fp = fopen(line,"r");
		}
		if (fp == 0) {
			if ((fp=fopen(STANDARD,"r")) == 0) {
			    fprintf(stderr,"%s nicht eingerichtet\n",STANDARD);
			    return(-1);
			}
		}
		p--;
		lw = toupper(*p);
		p += 2;
		if (*p == '/')
			p++;
		while (fgets(line,LMAX,fp) != 0) {
			if (line[0] == lw && strlen(line) > 3) {
				line[strlen(line)-1] = '\0';
				strcpy(upath,line+2);
				found++;
				break;
			}
		}
		fclose(fp);
		if (!found) {
			fprintf(stderr,"Laufwerk %c: nicht definiert\n",lw);
			return(-1);
		}
	}
	else {
		upath[mlen] = '\0';
		++p;
		if (*p == '/')
			p++;
	}
	do
		*dpath++ = islower(*p) ? toupper(*p) : *p;
	while (*p++ != '\0');
	/* Der DCP-Pfad enthaelt mindestens das Stammverzeichnis */
	return(1);
}
