/* a special file made by mknod stays one when nobody may read it (chmod 0; reserv of ZEUS does that) */
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>

show()
{
	struct stat st;

	if (stat("node.tmp", &st) < 0)
		printf("no node\n");
	else
		printf("%o %d\n", st.st_mode, (int)st.st_rdev);
}

main()
{
	mknod("node.tmp", 020666, (1 << 8) | 4);
	chmod("node.tmp", 0666);
	show();
	chmod("node.tmp", 0);
	show();
	chmod("node.tmp", 0600);
	show();
	unlink("node.tmp");
	exit(0);
}
