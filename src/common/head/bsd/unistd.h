/*
 * unistd.h
 */

#include <sys/types.h>
#include <netnames.h>

#define	STDIN_FILENO	0
#define	STDOUT_FILENO	1
#define	STDERR_FILENO	2

#define	SEEK_SET	0
#define	SEEK_CUR	1
#define	SEEK_END	2

long	lseek();
char	*getlogin(), *ttyname(), *getwd(), *getusershell(), *getpass(), *crypt();
