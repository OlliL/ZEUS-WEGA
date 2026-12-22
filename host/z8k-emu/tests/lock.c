/* the record locks between processes (reclock.c) */
#include <stdio.h>
#include <signal.h>
#include <sys/lockblk.h>

extern int errno;
int fd;

main()
{
	int p[2], q[2], n;
	char c;
	long lk();

	fd = creat("lk.tmp", 0644);
	write(fd, "0123456789", 10);
	close(fd);
	fd = open("lk.tmp", 2);
	pipe(p);
	pipe(q);
	printf("at %ld\n", lk(LKEXCLUSIVE | LKEXP, 2L, 4L));
	printf("read only %ld\n", lk(LKEXP, 2L, 8L));
	fflush(stdout);
	if (fork() == 0) {
		try("exclusive", LKEXCLUSIVE | LKNOBLOCK | LKEXP, 2L, 4L);
		try("part", LKNOBLOCK | LKEXP, 10L, 5L);
		try("beside", LKEXCLUSIVE | LKNOBLOCK | LKEXP, 2L, 2L);
		try("read of read only", LKNOBLOCK | LKEXP, 2L, 8L);
		try("write of read only", LKEXCLUSIVE | LKNOBLOCK | LKEXP, 2L, 8L);
		lseek(fd, 8L, 0);
		printf("read behind %d\n", read(fd, &c, 1));	/* not barred */
		fflush(stdout);
		write(p[1], "x", 1);
		lk(LKEXCLUSIVE | LKEXP, 2L, 4L);		/* waits for the parent */
		printf("child has it\n");
		fflush(stdout);
		lseek(fd, 4L, 0);
		write(fd, "X", 1);
		write(q[1], "x", 1);
		pause();
	}
	read(p[0], &c, 1);
	sleep(1);
	printf("parent gives up\n");
	fflush(stdout);
	un(2L, 4L);
	read(q[0], &c, 1);
	try("the child's", LKEXCLUSIVE | LKNOBLOCK | LKEXP, 2L, 4L);
	signal(SIGINT, SIG_IGN);
	kill(0, SIGINT);			/* the child ends by a signal: its lock goes */
	lseek(fd, 4L, 0);
	read(fd, &c, 1);			/* waits for it */
	printf("read %c\n", c);
	wait(&n);
	try("after its end", LKEXCLUSIVE | LKNOBLOCK | LKEXP, 2L, 4L);
	n = dup(fd);
	close(n);
	fflush(stdout);
	if (fork() == 0) {
		try("one of two closed", LKEXCLUSIVE | LKNOBLOCK | LKEXP, 2L, 4L);
		exit(0);
	}
	wait(&n);
	close(fd);
	fd = open("lk.tmp", 2);
	if (fork() == 0) {
		try("the last closed", LKEXCLUSIVE | LKNOBLOCK | LKEXP, 2L, 4L);
		exit(0);
	}
	wait(&n);
	unlink("lk.tmp");		/* the name is gone, the file open for reading only */
	close(fd);
	close(creat("lk.tmp", 0644));
	fd = open("lk.tmp", 0);
	try("read only file", LKEXCLUSIVE | LKEXP, 2L, 4L);
	unlink("lk.tmp");
	try("without a name", LKEXCLUSIVE | LKEXP, 2L, 4L);
	try("flag 8", 8, 1L, 0L);
	try("before the start", LKEXP, 1L, -1L);
	try("pipe", LKEXP, 1L, 0L, p[1]);
	unlink("lk.tmp");
	exit(0);
}

long
lk(flag, len, off)
int flag;
long len, off;
{
	struct lockblk b;

	b.lklen = len;
	b.lkoff = off;
	b.lkwhnce = 0;
	return (lkdata(fd, flag, &b));
}

un(len, off)
long len, off;
{
	struct lockblk b;

	b.lklen = len;
	b.lkoff = off;
	b.lkwhnce = 0;
	unlk(fd, LKEXP, &b);
}

try(s, flag, len, off, f)
char *s;
int flag, f;
long len, off;
{
	int o;
	long r;

	o = fd;
	if (s[0] == 'p' && s[1] == 'i')
		fd = f;
	r = lk(flag, len, off);
	fd = o;
	printf("%s: %s", s, r == -1L ? "refused" : "granted");
	if (r == -1L)
		printf(" %d", errno);
	printf("\n");
	fflush(stdout);
}
