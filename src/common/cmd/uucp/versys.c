static char Sccsid[] = "@[$]versys.c\t2.1 05/26/84 14:15:30 -Zilog Inc";
	/*  versys 3.1  10/26/79  11:48:11  */

#include "uucp.h"


#define SNAMESIZE 7

/*******
 *	versys(name)	verify system names n1 and n2
 *	char *name;
 *
 *	return codes:  0  |  FAIL
 */

versys(name)
char *name;
{
	FILE *fp;
	char line[300];
	char s1[SNAMESIZE + 1];
	char myname[SNAMESIZE + 1];
	char *index();

	DEBUG(4, "VERSYS - %s\n", name);
	sprintf(myname, "%.7s", Myname);
	sprintf(s1, "%.7s", name);
	if (strcmp(s1, myname) == 0)
		return(0);
	fp = fopen(SYSFILE, "r");
	if (fp == NULL)
		return(FAIL);
	
	while (fgets(line, 300, fp) != NULL) {
		sscanf(line, "%s", line);
		if (strcmp(s1, line) == SAME) {
			sscanf(line, "%s", line);
			if (strcmp("passive", line) == SAME)
				Startjob = 0;
			fclose(fp);
			return(0);
		}
	}
	fclose(fp);
	return(FAIL);
}
