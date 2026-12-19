/* full file systems and bad blocks (fault.c): space d.tmp 14 4, bad d.tmp/b 2, bad d.tmp/w 0 write */
#include <stdio.h>

extern int errno;
long lseek();
char b[512 * 20];

main()
{
	int fd, i, n;

	system("mkdir d.tmp");
	fd = creat("d.tmp/a", 0644);		/* 14 blocks free: 10 direct, the indirect one, 3 more */
	res("write 12 blocks", write(fd, b, 512 * 12));
	res("write 2 more", write(fd, b, 1024));
	printf("offset %ld\n", lseek(fd, 0L, 1));
	res("again", write(fd, b, 10));
	lseek(fd, 100L, 0);
	res("inside", write(fd, b, 10));
	close(fd);
	unlink("d.tmp/a");
	fd = creat("d.tmp/a", 0644);
	res("after unlink", write(fd, b, 5000));
	res("no more than", write(fd, b, 5000));
	close(fd);
	unlink("d.tmp/a");
	for (i = 0; i < 5; i++) {
		sprintf(b, "d.tmp/n%d", i);
		res(b, fd = creat(b, 0644));
		close(fd);
	}
	for (i = 0; i < 5; i++) {
		sprintf(b, "d.tmp/n%d", i);
		unlink(b);
	}
	fd = creat("d.tmp/b", 0644);
	write(fd, b, 2000);
	close(fd);
	fd = open("d.tmp/b", 2);
	res("read", read(fd, b, 512));
	res("read into the bad block", read(fd, b, 2000));
	printf("offset %ld\n", lseek(fd, 0L, 1));
	res("read it", read(fd, b, 10));
	lseek(fd, 1536L, 0);
	res("read behind it", read(fd, b, 2000));
	lseek(fd, 1030L, 0);
	res("write a part", write(fd, b, 10));
	lseek(fd, 1024L, 0);
	res("write it whole", write(fd, b, 512));
	close(fd);
	fd = creat("d.tmp/w", 0644);
	res("new block", write(fd, b, 512));
	lseek(fd, 0L, 0);
	res("write", write(fd, b, 512));
	close(fd);
	unlink("d.tmp/b");
	unlink("d.tmp/w");
	system("rmdir d.tmp");
	exit(0);
}

res(s, n)
char *s;
int n;
{
	printf("%s: ", s);
	if (n == -1)
		printf("errno %d\n", errno);
	else
		printf("%s\n", s[0] == 'd' ? "made" : n == 512 * 12 ? "all" : "done");
	fflush(stdout);
}
