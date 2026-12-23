static char Sccsid[] = "@[$]uucpdefs.c\t2.1 05/26/84 13:58:41 -Zilog Inc";
	/*  @(#) uucpdefs.c 3.5@(#)  1/5/80  16:33:57  */
#include "uucp.h"

char Progname[10];
int Ifn, Ofn;
char Rmtname[10];
char User[10];
char Loginuser[10];
char Myname[8];
int Bspeed;
char Wrkdir[WKDSIZE];

char *Thisdir = THISDIR;
char *Spool = SPOOL;
int Startjob = 1;
int Debug = 0;
int Pkdebug = 0;
int Packflg = 0;
int Pkdrvon = 0;
long Retrytime;
short Usrf = 0;			/* Uustat global flag */
