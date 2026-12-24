static char sccsid[] = "@[$]makpipe.c\t1.1  09/13/83 13:40:15 - Zilog Inc";
#include "stdio.h"
#include "messages.h"

makpipe()
{
	int f[2];

	pipe(f);
	if (fork()==0) {
		close(f[1]);
		close(0);
		dup(f[0]);
		close(f[0]);
		execl ("/bin/sh", "sh", "-i", 0);
		execl ("/usr/bin/sh", "sh", "-i", 0);
		write(2,M_NOEXEC,L_NOEXEC);
	}
	close(f[0]);
	sleep(2);	/* so shell won't eat up too much input */
	return(f[1]);
}
