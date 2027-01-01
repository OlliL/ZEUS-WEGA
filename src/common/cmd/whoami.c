static char sccsid[] = "@[$]whoami.c\t1.2  11/18/83 15:04:40 - Zilog Inc";
#include <pwd.h>
/*
 * whoami
 */
struct	passwd *getpwuid();

main()
{
	register struct passwd *pp;

	pp = getpwuid(getuid());
	if (pp == 0) {
		printf("no name for the user id %u in /etc/passwd\n", getuid());
		exit(1);
	}
	printf("%s\n", pp->pw_name);
	exit(0);
}
