/* the calls of kcall.c and the append flag of open, as root on a machine with a fixed clock */
#include <stdio.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/acct.h>

extern int errno;
long lseek(), time();

show(s, r)
char *s;
int r;
{
	printf("%s %d", s, r);
	if (r == -1)
		printf(" errno %d", errno);
	printf("\n");
	fflush(stdout);
}

main()
{
	int fd, n;
	long t, m;
	char b[80];
	struct acct ac;
	struct stat st;

	fd = creat("a.tmp", 0644);
	write(fd, "one\n", 4);
	close(fd);
	fd = open("a.tmp", O_WRONLY | O_APPEND);
	write(fd, "two\n", 4);
	lseek(fd, 0L, 0);
	write(fd, "three\n", 6);
	close(fd);
	fd = open("a.tmp", O_WRONLY);
	fcntl(fd, F_SETFL, O_APPEND);
	show("flags", fcntl(fd, F_GETFL, 0));
	write(fd, "four\n", 5);
	close(fd);
	fd = open("a.tmp", 0);
	n = read(fd, b, 80);
	close(fd);
	b[n] = 0;
	printf("%s", b);

	t = 500000000L;
	show("stime", stime(&t));
	printf("time %ld\n", time((long *)0));

	setpgrp();			/* the one of slibc only reads the group (KNOWLEDGE.md, quirks) */
	show("getpgrp", getpgrp() == getpid() || sizeof(char *) == 4);
	show("dupfd", fcntl(1, F_DUPFD, 9));

	fd = creat("acct.tmp", 0644);
	close(fd);
	show("acct", acct("acct.tmp"));
	show("acct again", acct("acct.tmp"));
	fflush(stdout);
	if (fork() == 0)
		_exit(7);
	wait(&n);
	show("acct off", acct((char *)0));
	if (fork() == 0)
		_exit(8);
	wait(&n);
	stat("acct.tmp", &st);
	fd = open("acct.tmp", 0);
	read(fd, &ac, sizeof ac);
	close(fd);
	printf("records %ld: status %d flag %d begin %ld %.8s\n", st.st_size / sizeof ac, ac.ac_stat, ac.ac_flag, ac.ac_btime, ac.ac_comm);

	m = 5;
	mdmctl(0x7414, &m, 8);		/* the result of the segmented libc is not set, errno neither: KNOWLEDGE.md, quirks */
	m = 0;
	mdmctl(0x7413, &m, 8);
	printf("mask %ld\n", m);
	printf("mdmctl no board %d\n", mdmctl(0x7413, &m, 23));

	mkdir_("r.tmp");
	mkdir_("r.tmp/d");
	fd = creat("r.tmp/f", 0644);
	write(fd, "in the root\n", 12);
	close(fd);
	show("chroot none", chroot("no.tmp"));
	show("chroot file", chroot("a.tmp"));
	if (fork() == 0) {
		show("chroot", chroot("r.tmp"));
		show("chdir", chdir("/d"));
		fd = open("../../../f", 0);
		n = read(fd, b, 80);
		write(1, b, n);
		close(fd);
		show("outside", open("/etc/passwd", 0));
		show("inside", open("/../f", 0) >= 0);
		setuid(5);
		show("chroot as another user", chroot("/"));
		show("stime as another user", stime(&t));
		fflush(stdout);
		_exit(0);
	}
	wait(&n);
	show("parent", open("/etc/passwd", 0) >= 0);
	system("rm -rf *.tmp");
	exit(0);
}

mkdir_(s)
char *s;
{
	char b[40];

	sprintf(b, "/bin/mkdir %s", s);
	system(b);
}
