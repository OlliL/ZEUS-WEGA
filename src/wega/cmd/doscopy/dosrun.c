/**************************************************************************
***************************************************************************
 
	W E G A - Quelle	(C) TU KMSt / ZFT/KEAW  Abt. WAE - 1988
	Programm: dosrun.c
 
	Bearbeiter	: P. Hoge
	Datum		: 24.11.89
	Version		: 1.3
 
***************************************************************************
**************************************************************************/

#include <stdio.h>
#include <signal.h>

/* dosrun
 * Fuehrt das WEGA-Kommando prog mit bis zu drei Argumenten aus
 * (das erste fehlende ist 0) und liefert seinen Exitstatus.
 */
dosrun(prog,a1,a2)
char *prog,*a1,*a2;
{
 int pid, res, st;

 fflush(stdout);
 if ((pid = fork()) < 0) {
	fprintf(stderr,"%s: fork nicht moeglich\n",prog);
	return(1);
 }
 if (pid == 0) {
	signal(SIGHUP, SIG_DFL);
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	signal(SIGTERM, SIG_DFL);
	execlp(prog,prog,a1,a2,0);
	fprintf(stderr,"%s: nicht ausfuehrbar\n",prog);
	_exit(1);
 }
 while ((res = wait(&st)) != pid)
	if (res == -1)
		return(1);
 if (st & 0xff)
	return(1);
 return((st >> 8) & 0xff);
}
