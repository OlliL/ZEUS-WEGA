static	char	Zid[] = "@[$]buf.c	1.4  05/27/84 11:25:53 - Zilog Inc";
#include	"crash.h"
#include	<sys/inode.h>
#include	<sys/ino.h>
#include	<sys/buf.h>

prbufhdr(c)
	register  int  c;
{
	struct	buf	bbuf;
	register  int  b_flags;

	if(c == -1)
		return;
	if(c >= Nbuf) {
		printf("%3d out of range\n", c);
		return;
	}
	KSEEK(kmem, Buf + c * sizeof bbuf);
	if(read(kmem, &bbuf, sizeof bbuf) != sizeof bbuf) {
		printf("read error on buf struct %d\n", c);
		return;
	}
	printf("%3d %3d  %02x %7ld", c,
		major(bbuf.b_dev) & 0377, minor(bbuf.b_dev),
		bbuf.b_blkno);
	b_flags = bbuf.b_flags;
	printf("%s%s%s%s%s%s%s%s%s%s%s\n",
#ifdef SHIPPED
		b_flags & B_READ ? " read" : " write", "",
#else	/* B_WRITE is 0: the compiler takes the flags of the bit tested before, B_DELWRI (issues #668, #676) */
		b_flags & B_WRITE ? " write" : "",
		b_flags & B_READ ? " read" : "",
#endif
		b_flags & B_DONE ? " done" : "",
		b_flags & B_ERROR ? " error" : "",
		b_flags & B_BUSY ? " busy" : "",
		b_flags & B_PHYS ? " phys" : "",
		b_flags & B_MAP ? " map" : "",
		b_flags & B_WANTED ? " want" : "",
		b_flags & B_AGE ? " age" : "",
		b_flags & B_ASYNC ? " async" : "",
		b_flags & B_DELWRI ? " delwri" : "");
}

prbuffer(c, sw)
	register  int  c;
	int  sw;
{
	char	buffer[BSIZE];
	struct	buf	bufhdr;
	register  int  *ip, i;
	struct	direct	*dp;
	struct	dinode	*dip;
	char	ch;
	long	_3to4();
	int	bad;
	int	j;
	char	*cp;
	char	*itoa();
	int	file;
	char	name[20];

	if(c ==  -1)
		return;
	printf("\nBUFFER %d:   ", c);
	if(c >= Nbuf) {
		error("out of range");
		return;
	}
	KSEEK(kmem, Buf + c * sizeof bufhdr);
	if(read(kmem, &bufhdr, sizeof bufhdr) != sizeof bufhdr) {
		error("buffer header read error");
		return;
	}
	KSEEK(kmem, bufhdr.b_un.b_addr);
	if(read(kmem, buffer, sizeof buffer) != sizeof buffer) {
		error("buffer read error");
		return;
	}
	switch(sw) {

	default:
	case NULL:
		error("invalid mode");
		break;

	case DECIMAL:
	case OCTAL:
		for(i=0, ip=(int *)buffer; ip != (int *)&buffer[BSIZE]; i++, ip++) {
			if(i % 8 == 0)
				printf("\n%04x:\t", i+i);
			printf(sw == OCTAL ? "%07o " : "%5u ", *ip);
		}
		printf("\n");
		break;

	case HEX:
		for(i=0, ip=(int *)buffer; ip != (int *)&buffer[BSIZE]; i++, ip++) {
			if(i % 8 == 0)
				printf("\n%04x:\t", i+i);
			printf("%04x ", *ip);
		}
		printf("\n");
		break;

	case WRITE:
		strcpy(name, "buf.");
		strcat(name, itoa(c));
		if((file = creat(name, 0666)) < 0) {
			error("creat error");
			break;
		}
		if(write(file, buffer, sizeof buffer) != sizeof buffer)
			error("write error");
		else
			printf("file:  %s\n", name);
		close(file);
		break;

	case CHAR:
	case BYTE:
	case HEXBYTE:
		for(i=0, cp = buffer; cp != &buffer[BSIZE]; i++, cp++) {
			if(i % (sw == CHAR ? 16 : 8) == 0)
				printf("\n%05x:\t", i);
			if(sw == CHAR)
				putch(*cp);
			else
				printf(sw == BYTE ? " %04o" : " %02x", *cp & 0377);
		}
		printf("\n");
		break;

	case INODE:
		for(i=1, dip = (struct dinode *)buffer; dip != (struct dinode *)&buffer[BSIZE]; i++, dip++) {
			printf("\ni#: %ld  md: ", (bufhdr.b_blkno - 2) *
				INOPB + i);
			switch(dip->di_mode & IFMT) {
			case IFCHR: ch = 'c'; break;
			case IFBLK: ch = 'b'; break;
			case IFDIR: ch = 'd'; break;
			case IFREG: ch = 'f'; break;
			case IFIFO: ch = 'p'; break;
			default:    ch = '-'; break;
			}
			putc(ch, stdout);
			printf("%s%s%s%03o",
				dip->di_mode & ISUID ? "u" : "-",
				dip->di_mode & ISGID ? "g" : "-",
				dip->di_mode & ISVTX ? "v" : "-",
				dip->di_mode & 0777);
			printf("  ln: %u  uid: %u  gid: %u  sz: %ld",
				dip->di_nlink, dip->di_uid,
				dip->di_gid, dip->di_size);
			if((dip->di_mode & IFMT) == IFCHR ||
				(dip->di_mode & IFMT) == IFBLK ||
				(dip->di_mode & IFMT) == IFIFO)
				printf("\nmaj: %d  min: %02x\n",
					dip->di_addr[0] & 0377,
					dip->di_addr[1] & 0377);
			else
				for(j = 0; j < NADDR; j++) {
					if(j % 7 == 0)
						putc('\n', stdout);
					printf("a%d: %06lx  ", j,
						_3to4(&dip->di_addr[3 * j]));
				}
			printf("\nat: %s", ctime(&dip->di_atime));
			printf("mt: %s", ctime(&dip->di_mtime));
			printf("ct: %s", ctime(&dip->di_ctime));
		}
		printf("\n");
		break;

	case DIRECT:
		printf("\n");
		for(i=0, dp = (struct direct *)buffer; dp != (struct direct *)&buffer[BSIZE]; i++, dp++) {
			bad = 0;
			for(cp = dp->d_name; cp != &dp->d_name[DIRSIZ]; cp++)
				if((*cp < 040 || *cp > 0176) && *cp != '\0')
					bad++;
			printf("d%2d: %5u  ", i, dp->d_ino);
			if(bad) {
				printf("unprintable: ");
				for(cp = dp->d_name; cp != &dp->d_name[DIRSIZ];
					cp++)
					putch(*cp);
			} else
				printf("%.14s", dp->d_name);
			putc('\n', stdout);
		}
		break;

	}
}


char	*
itoa(n)
	register  int  n;
{
	register  int  i;
	static    char d[10];

	d[9] = '\0';
	for(i = 8; i >= 0; --i) {
		d[i] = n % 10 + '0';
		n /= 10;
		if(n == 0)
			break;
	}
	return(&d[i]);
}

putch(c)
	char  c;
{
	c &= 0377;
	if(c < 040 || c > 0176) {
		putc('\\', stdout);
		switch(c) {
		case '\0': c = '0'; break;
		case '\t': c = 't'; break;
		case '\n': c = 'n'; break;
		case '\r': c = 'r'; break;
		case '\b': c = 'b'; break;
		default:   c = '?'; break;
		}
	} else
		putc(' ', stdout);
	putc(c, stdout);
	putc(' ', stdout);
}

long
_3to4(ptr)
	register  char  *ptr;
{
	long	lret;
	register  char  *vptr;

	vptr = (char *)&lret;
	*vptr++ = *ptr++;
	*vptr++ = 0;
	*vptr++ = *ptr++;
	*vptr++ = *ptr++;
	return(lret);
}

prhbuf(c, all)
	int	c;
	int	all;
{
	struct	hbuf	hbuf;
	struct	buf	bbuf;
	register  long	bp;
	register  long	hp;

	if(c == -1)
		return;
	if(c >= Nhbuf) {
		printf("%d out of range\n", c);
		return;
	}
	hp = Hbuf + c * sizeof hbuf;
	KSEEK(kmem, hp);
	if(read(kmem, &hbuf, sizeof hbuf) != sizeof hbuf) {
		printf("read error on hbuf\n");
		return;
	}
	if(!all && hp == (long)hbuf.b_forw)
		return;
	printf("%4d %04x", c, hbuf.b_flags);
	if(hp != (long)hbuf.b_forw)
		printf(" %4d", (int)((long)hbuf.b_forw - Buf) / sizeof bbuf);
	else
		printf("    -");
	if(hp != (long)hbuf.b_back)
		printf(" %4d", (int)((long)hbuf.b_back - Buf) / sizeof bbuf);
	else
		printf("    -");
	if(hp == (long)hbuf.b_forw) {
		printf("\n");
		return;
	}
	for(bp = (long)hbuf.b_forw; bp != (long)hbuf.b_back; bp = (long)bbuf.b_forw) {
		KSEEK(kmem, bp);
		if(read(kmem, &bbuf, sizeof bbuf) != sizeof bbuf) {
			printf("read error on buf hdr at %lx\n", bp);
			return;
		}
		printf(" %4d", (int)(bp - Buf) / sizeof bbuf);
	}
	KSEEK(kmem, bp);
	if(read(kmem, &bbuf, sizeof bbuf) != sizeof bbuf) {
		printf("read error on buf hdr at %lx\n", bp);
		return;
	}
	printf(" %4d", (int)(bp - Buf) / sizeof bbuf);
	printf("\n");
}
