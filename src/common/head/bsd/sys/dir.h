/*
 * dir.h: directories as in BSD (opendir, readdir, closedir), on those of ZEUS and WEGA: 14 characters.
 */

#ifndef DIRSIZ
#define	DIRSIZ	14
#define	MAXNAMLEN 14

struct	direct {
	ino_t	d_ino;
	int	d_reclen;
	int	d_namlen;
	char	d_name[DIRSIZ+2];
};

#define	DIRBLKSIZ 512
typedef	struct _dirdesc {
	int	dd_fd;
	int	dd_loc;
	int	dd_size;
	char	dd_buf[DIRBLKSIZ];
} DIR;

DIR	*opendir();
struct	direct *readdir();
#define	rewinddir(d)	(lseek((d)->dd_fd, 0L, 0), (d)->dd_loc = (d)->dd_size = 0)
#endif
