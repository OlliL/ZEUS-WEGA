static	char	Zid[] = "@[$]inode.c	1.1  05/27/84 11:28:06 - Zilog Inc";
#include	"crash.h"
#include	<sys/inode.h>

prinode(c, md, all)
	register  int  c;
	int  md;
	int	all;
{
	struct  inode  ibuf;
	struct	locklist  lbuf;
	char  ch;
	register  int  i;

	if(c == -1)
		return;
	if(BEHIND(c, Ninode)) {
		printf("%4d out of range\n", c);
		return;
	}
	KSEEK(kmem, Inode + c * sizeof ibuf);
	if(read(kmem, &ibuf, sizeof ibuf) != sizeof ibuf) {
		printf("read error on inode table\n");
		return;
	}
	if(!all && ibuf.i_count == 0)
		return;
	printf("%4d %3d   %02x %5u %3d %4d ",
		c, major(ibuf.i_dev), minor(ibuf.i_dev), ibuf.i_number,
		ibuf.i_count, ibuf.i_nlink);
	if(ibuf.i_link)
		printf("%4d ", (int)((long)ibuf.i_link - Inode) / sizeof ibuf);
	else
		printf("   - ");
	if(ibuf.i_locklist)
		printf("%4d", (int)((long)ibuf.i_locklist - Locklist) / sizeof lbuf);
	else
		printf("   -");
	printf("%4d %4d %6ld", ibuf.i_uid, ibuf.i_gid, ibuf.i_size);
	switch(ibuf.i_mode & IFMT) {
	case IFDIR: ch = 'd'; break;
	case IFCHR: ch = 'c'; break;
	case IFBLK: ch = 'b'; break;
	case IFREG: ch = 'f'; break;
	case IFIFO: ch = 'p'; break;
	default:    ch = '-'; break;
	}
	printf(" %c", ch);
	printf("%s%s%s%03o",
		ibuf.i_mode & ISUID ? "u" : "-",
		ibuf.i_mode & ISGID ? "g" : "-",
		ibuf.i_mode & ISVTX ? "v" : "-",
		ibuf.i_mode & 0777);
	printf(((ibuf.i_mode & IFMT) == IFCHR) ||
		((ibuf.i_mode & IFMT) == IFBLK) ||
		((ibuf.i_mode & IFMT) == IFBLK) ?
		" %4d   %02x" : "    -    -",
		major(ibuf.i_rdev), minor(ibuf.i_rdev));
	printf("%s%s%s%s%s%s%s\n",
		ibuf.i_flag & ILOCK ? " lck" : "",
		ibuf.i_flag & IUPD ? " upd" : "",
		ibuf.i_flag & IACC ? " acc" : "",
		ibuf.i_flag & IMOUNT ? " mnt" : "",
		ibuf.i_flag & IWANT ? " wnt" : "",
		ibuf.i_flag & ITEXT ? " txt" : "",
		ibuf.i_flag & ICHG ? " chg" : "");
	if(md == 1 && (((ibuf.i_mode & IFMT) == IFREG) ||
		((ibuf.i_mode & IFMT) == IFDIR))) {
		printf("     addr:");
		for(i = 0; i < NADDR; i++)
			printf(" %3ld", ibuf.i_addr[i]);
		printf("\n");
	}
	if(md == 1 && ibuf.i_locklist) {
		printf("locklist:");
		for(lbuf.ll_link = ibuf.i_locklist; lbuf.ll_link; ) {
			KSEEK(kmem, lbuf.ll_link);
			if(read(kmem, &lbuf, sizeof lbuf) != sizeof lbuf) {
				error("could not read locklist");
				return(0);
			}
			printf("start:%ld, end:%ld ", lbuf.ll_start, lbuf.ll_end);
			if(lbuf.ll_proc)
				printf("proc:%d ", (int)((long)lbuf.ll_proc - Proc) / sizeof (struct proc));
			else
				printf("proc:- ");
			if(lbuf.ll_link)
				printf("link:%d ", (int)((long)lbuf.ll_link - Locklist) / sizeof lbuf);
			else
				printf("link:- ");
			printf("flag:%04x\n", lbuf.ll_flag);
		}
	}
}

prlock(c, all)
	int	c;
	int	all;
{
	struct	locklist  lbuf;

	if(c == -1)
		return;
	if(c >= Nflock) {
		printf("%d out of range\n", c);
		return;
	}
	KSEEK(kmem, Locklist + c * sizeof lbuf);
	if(read(kmem, &lbuf, sizeof lbuf) != sizeof lbuf) {
		printf("read error on locklist table\n");
		return;
	}
	if(!all && lbuf.ll_proc == 0)
		return;
	printf("%4d %8ld %8ld", c, lbuf.ll_start, lbuf.ll_end);
	if(lbuf.ll_proc)
		printf(" %4d", (int)((long)lbuf.ll_proc - Proc) / sizeof (struct proc));
	else
		printf("    -");
	if(lbuf.ll_link)
		printf(" %4d", (int)((long)lbuf.ll_link - Locklist) / sizeof lbuf);
	else
		printf("    -");
	printf(" %04x\n", lbuf.ll_flag);
}
