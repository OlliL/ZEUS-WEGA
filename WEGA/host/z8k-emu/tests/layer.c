/* a layer over the tree (tests/layer.env: Z8K_OVERLAY, new for each run) with "space /usr/adm 99 0" (tests/layer.machine): no i-node for a new file
   in a directory that only the tree has; a /tmp in the layer is the whole /tmp: the names of the tree's do not show through */
#include <stdio.h>
#include <sys/types.h>
#include <sys/dir.h>
extern int errno;

main()
{
	struct direct d;
	int fd, n;

	errno = 0;
	fd = creat("/usr/adm/new", 0644);
	printf("a new file %d errno %d\n", fd, errno);
	errno = 0;
	fd = creat("/usr/lib/new", 0644);
	printf("elsewhere %s errno %d\n", fd > 0 ? "made" : "not made", errno);
	close(fd);
	system("mkdir ov/tmp");
	close(creat("/tmp/only", 0644));
	fd = open("/tmp", 0);
	while ((n = read(fd, &d, sizeof d)) == sizeof d)
		if (d.d_ino)
			printf("%.14s\n", d.d_name);
	exit(0);
}
