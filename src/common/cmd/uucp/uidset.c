static char Sccsid[] = "@[$]uidset.c\t1.1 05/26/84 14:24:58 -Zilog Inc.";
/*
 * uidset: the user id of the owner of the file (no source known: written from the binary)
 */
#include <sys/types.h>
#include <sys/stat.h>

uidset(file)
char *file;
{
	struct stat st;

	if (stat(file, &st) == 0)
		setuid(st.st_uid);
}
