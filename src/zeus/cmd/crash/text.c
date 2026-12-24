static	char	Zid[] = "@[$]text.c	1.1  05/27/84 11:34:38 - Zilog Inc";
#include	"crash.h"
#include	<sys/text.h>
#include	<sys/inode.h>

prtext(c, all)
	int	c;
	int	all;
{
	struct	text	tbuf;
	char	x_flag;

	if(c == -1)
		return;
	if(c >= Ntext) {
		printf("%4d  out of range\n", c);
		return;
	}
	KSEEK(kmem, Text + c * sizeof tbuf);
	if(read(kmem, &tbuf, sizeof tbuf) != sizeof tbuf) {
		printf("%4d  read error on text table\n", c);
		return;
	}
	if(!all && tbuf.x_iptr == NULL)
		return;
	printf("%4u  %5u  %3u  %3u %04x %04x %5u  ",
		c, tbuf.x_iptr ?
		(int)((long)tbuf.x_iptr - Inode) /
		sizeof(struct inode) : 0, tbuf.x_count, tbuf.x_ccount,
		tbuf.x_caddr, tbuf.x_daddr, tbuf.x_size);
	x_flag = tbuf.x_flag;
	printf("%s%s%s%s\n",
		x_flag & XWRIT ? "write" : "",
		x_flag & XLOAD ? "load" : "",
		x_flag & XLOCK ? "lock" : "",
		x_flag & XWANT ? "want" : "");
}
