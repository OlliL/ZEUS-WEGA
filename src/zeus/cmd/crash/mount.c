static	char	Zid[] = "@[$]mount.c	1.1  05/27/84 11:31:51 - Zilog Inc";
#include	"crash.h"
#include	<sys/mount.h>
#include	<sys/inode.h>
#include	<sys/buf.h>
#include	<sys/filsys.h>
#include	<sys/ino.h>

prmount(c, all)
	int	c;
	int	all;
{
	struct	mount	mbuf;
	struct	filsys	fbuf;
	struct	buf	bbuf;

	if(c == -1)
		return;
	if(c >= Nmount) {
		printf("%4d  out of range\n", c);
		return;
	}
	KSEEK(kmem, Mount + c * sizeof mbuf);
	if(read(kmem, &mbuf, sizeof mbuf) != sizeof mbuf) {
		printf("read error on mount table\n", c);
		return;
	}
	if(!all && mbuf.m_flags == MFREE)
		return;
	printf("%4u  %3u  %02x  %5lu  %3lu  ",
		c, major(mbuf.m_dev), minor(mbuf.m_dev), mbuf.m_inodp ?
		((long)mbuf.m_inodp - Inode) /
		sizeof(struct inode) : 0,
		mbuf.m_bufp ? ((long)mbuf.m_bufp - Buf) /
		sizeof(struct buf) : 0);
	if(mbuf.m_flags == MFREE) {
		printf("\n");
		return;
	}
	if(KSEEK(kmem, mbuf.m_bufp) == -1)
		printf("bad seek of buf\n");
	if(read(kmem, &bbuf, sizeof bbuf) != sizeof bbuf) {
		printf("read error on mount buffer\n");
		return;
	}
	if(KSEEK(kmem, bbuf.b_un.b_addr) == -1)
		printf("bad seek of filsys buf\n");
	if(read(kmem, &fbuf, sizeof fbuf) != sizeof fbuf) {
		printf("read error on super block\n");
		return;
	}
	printf("%-6.6s  %-6.6s",fbuf.s_fname, fbuf.s_fpack);
	printf(" %6lu  %5u", fbuf.s_fsize, fbuf.s_isize * INOPB);
	printf(" %6lu  %5u\n", fbuf.s_tfree, fbuf.s_tinode);
}
