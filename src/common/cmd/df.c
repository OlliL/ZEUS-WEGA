static char sccsid[] = "@[$]df.c\t1.7  05/29/84 15:04:34 - Zilog Inc";
#include <stdio.h>
#include <sys/param.h>
#include <mnttab.h>
#include <ustat.h>
#include <sys/stat.h>
#include <sys/filsys.h>
#include <sys/fblk.h>
#include <sys/ino.h>
#define EQ(x,y,z) (strncmp(x,y,z)==0)
#define NMOUNT	64
struct	mnttab	M[NMOUNT];
struct stat	S;
struct filsys	sblock;
struct ustat	Fs_info, *Fs;
int	fact;		/* blocks of 512 bytes in a block of the file system */
long	bsize;		/* size of a block of the file system */
int	bshift;		/* log2 of it */
int	Flg, tflag;
int	fd;
daddr_t	blkno	= 1;
char	notfs[] = "          (%-10.10s): is not a file system\n";
daddr_t	alloc();

main(argc, argv)
char **argv;
{
	register fi, i;
	register char	c;
	char	 dev[32];
	int	 a, j, n;

	for(a = 1; a < argc; a++) {
		if(argv[a][0] != '-')
			break;
		for(j = 1; argv[a][j]; j++)
			switch(c = argv[a][j]) {
			case 'f':
				Flg++;
				break;

			case 'q':
				break;

			case 't':
				tflag=1;
				break;

			default:
				fprintf(stderr,"df: illegal arg -%c\n",c);
				exit(1);
			}
	}
	if((fi = open("/etc/mnttab", 0)) < 0) {
		fprintf(stderr,"df: cannot open /etc/mnttab\n");
		exit(1);
	}
	n = read(fi, M, sizeof M);
	close(fi);

	for(i = 0; i < n / sizeof M[0]; i++) {
		if(!M[i].mt_dev[0]) /* it's been umount'ed */
			continue;
		sprintf(dev, "/dev/%.10s", M[i].mt_dev);
		if(argc > a) {
			for(j = a; j < argc; ++j) {
				if(EQ(argv[j], dev, 14)
				|| EQ(argv[j], M[i].mt_dev, 10)
				|| EQ(argv[j], M[i].mt_filsys, 10)) {
					printit(dev, M[i].mt_filsys);
					argv[j][0] = '\0';
				}
			}
		} else
			printit(dev, M[i].mt_filsys);
	}
	for(i = a; i < argc; ++i) {
		if(argv[i][0])
			printit(argv[i], "\0");
	}
	exit(0);
}

printit(dev, fs_name)
char *dev, *fs_name;
{
	long	i;

	if((fd = open(dev, 0)) < 0) {
		fprintf(stderr,"df: cannot open %s\n",dev);
		return;
	}
	if(!Flg) {
		Fs = &Fs_info;
		if(stat(dev, &S) < 0) {
			fprintf(stderr,"df: cannot stat %s\n",dev);
			return;
		}
		if((S.st_mode & S_IFMT) != S_IFBLK || ustat(S.st_rdev, Fs) < 0)
			Fs = (struct ustat *)&sblock.s_tfree;
	}
	else {
		Fs = (struct ustat *)&sblock.s_tfree;
		sync();
	}
	if(lseek(fd, (long)BSIZE, 0) < 0)
		return;
	if(read(fd, &sblock, sizeof sblock) != sizeof sblock)
		return;
	fact = 1;
	bsize = BSIZE;
	bshift = BSHIFT;
	if(Fs == &Fs_info)
		Fs->f_tfree /= fact;
	if(sblock.s_isize >= sblock.s_fsize || sblock.s_fsize < Fs->f_tfree
	|| Fs->f_tinode * sizeof(struct dinode) / bsize > sblock.s_isize)
		goto bad_fs;
	i = sblock.s_isize * bsize;
	if(i / 64 > 65535L) {
bad_fs:
		printf(notfs, dev);
		return;
	}
	if(!Flg) {
		if(!*fs_name)
			printf("  %-6.6s  ", sblock.s_fname);
		else
			printf("%-10s", fs_name);
		printf("(%-10s): %8ld blocks %7u i-nodes\n",
			dev, Fs->f_tfree * fact, Fs->f_tinode);
	}
	else {
		for(i = 0; alloc(); i++)
			;
		printf("%-10s(%-10s): %8ld blocks\n",fs_name, dev, i * fact);
	}
	if(tflag) {
		i = (sblock.s_isize - 2) * bsize;
		printf("                 total: %8ld blocks %7u i-nodes\n",
			sblock.s_fsize * fact,
			(daddr_t)i / 64);
	}
	close(fd);
}

daddr_t
alloc()
{
	int i;
	daddr_t	b;
	struct fblk buf;

	i = --sblock.s_nfree;
	if(i<0 || i>=NICFREE) {
		printf("bad free count, b=%ld\n", blkno);
		return(0);
	}
	b = sblock.s_free[i];
	if(b == 0)
		return(0);
	if(b<sblock.s_isize || b>=sblock.s_fsize) {
		printf("bad free block (%ld)\n", b);
		return(0);
	}
	if(sblock.s_nfree <= 0) {
		bread(b, &buf, sizeof(buf));
		blkno = b;
		sblock.s_nfree = buf.df_nfree;
		for(i=0; i<NICFREE; i++)
			sblock.s_free[i] = buf.df_free[i];
	}
	return(b);
}

bread(bno, buf, cnt)
daddr_t bno;
char *buf;
{
	int n, err;
	extern errno;
	lseek(fd, bno<<bshift, 0);
	if((n=read(fd, buf, cnt)) != cnt) {
		err = errno;	/* printf may change it */
		printf("read error %ld\n", bno);
		printf("count = %d; errno = %d\n", n, err);
		exit(0);
	}
}
