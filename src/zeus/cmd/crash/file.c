static	char	Zid[] = "@[$]file.c	1.1  05/27/84 11:27:44 - Zilog Inc";
#include	"crash.h"
#include	<sys/file.h>
#include	<sys/inode.h>

prfile(c, all)
	register  int  c;
	int	all;
{
	struct	file	fbuf;

	if(c == -1)
		return;
	if(c >= Nfile) {
		printf("%4d  out of range\n", c);
		return;
	}
	KSEEK(kmem, File + c * sizeof fbuf);
	if(read(kmem, &fbuf, sizeof fbuf) != sizeof fbuf) {
		printf("read error on file table\n", c);
		return;
	}
	if(!all && fbuf.f_count == 0)
		return;
	printf(fbuf.f_inode ? "%4d  %3d   %3d  " : "%4d  %3d   -   ",
		 c, fbuf.f_count, ((long)fbuf.f_inode - Inode)
		/ sizeof (struct inode) );
	printf("%s%s%s%s\n", fbuf.f_flag & FREAD ? " read" : "",
		fbuf.f_flag & FWRITE ? " write" : "",
		fbuf.f_flag & FAPPEND ? " append" : "",
#ifdef SHIPPED
		fbuf.f_flag & FNDELAY ? " ndelay" : "");
#else	/* the flag of a pipe in System III (issue #673) */
		fbuf.f_flag & FNDELAY ? " pipe" : "");
#endif
}
