/*
 * directory.c: opendir, readdir, closedir, on the directories of ZEUS and WEGA: 2 bytes inode, 14 bytes name.
 */

#include <sys/types.h>
#include <sys/dir.h>
#include <sys/stat.h>

#define	ENTRY	16
char	*malloc();

DIR *
opendir(name)
char *name;
{
	register DIR *dirp;
	register fd;
	struct stat st;

	if ((fd = open(name, 0)) < 0)
		return((DIR *)0);
	if (fstat(fd, &st) < 0 || (st.st_mode & S_IFMT) != S_IFDIR || (dirp = (DIR *)malloc(sizeof(DIR))) == (DIR *)0) {
		close(fd);
		return((DIR *)0);
	}
	dirp->dd_fd = fd;
	dirp->dd_loc = dirp->dd_size = 0;
	return(dirp);
}

struct direct *
readdir(dirp)
register DIR *dirp;
{
	register char *cp;
	register i;
	static struct direct dir;

	for (;;) {
		if (dirp->dd_loc >= dirp->dd_size) {
			dirp->dd_loc = 0;
			if ((dirp->dd_size = read(dirp->dd_fd, dirp->dd_buf, DIRBLKSIZ)) <= 0) {
				dirp->dd_size = 0;
				return((struct direct *)0);
			}
		}
		cp = &dirp->dd_buf[dirp->dd_loc];
		dirp->dd_loc += ENTRY;
		if ((dir.d_ino = *(ino_t *)cp) == 0)
			continue;
		cp += 2;
		for (i = 0; i < DIRSIZ && (dir.d_name[i] = *cp++); i++)
			;
		dir.d_name[i] = '\0';
		dir.d_namlen = i;
		dir.d_reclen = ENTRY;
		return(&dir);
	}
}

closedir(dirp)
register DIR *dirp;
{

	close(dirp->dd_fd);
	free((char *)dirp);
}
