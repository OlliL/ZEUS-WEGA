/*
 * ghostname.c: gethostname: the name of the node (uname)
 */

#include <sys/utsname.h>
#include <netnames.h>

gethostname(name, len)
char *name;
int len;
{
	struct utsname un;

	if (uname(&un) < 0)
		return(-1);
	strncpy(name, un.nodename, len);
	if (len > 0)
		name[len-1] = '\0';
	return(0);
}
