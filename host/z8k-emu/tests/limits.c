/* limits.c: the limits of the segments (limit.c), utime with a null pointer, the i-node number of / (175 B6) */
#include <stdio.h>
#include <signal.h>
#include <setret.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
extern int errno;
ret_buf jb;
int cnt;
char *malloc();
extern char end;	/* behind the data */

segv(s) { signal(SIGSEGV, segv); longret(jb, 1); }

deep(n)		/* the stack grows with every call, by a frame larger than a click too */
{
	char b[700];
	b[0] = n; b[699] = n + 1;
	if (n == 0) return 0;
	return deep(n - 1) + (b[699] - b[0]);
}

endless(n) { int a[200]; a[0] = n; cnt++; return endless(n + 1) + a[0]; }

try(what, p, wr) char *what; register char *p;
{
	if (setret(jb)) { printf("%s: segmentation violation\n", what); return; }
	if (wr) *p = 1; else cnt = *p;
	printf("%s: ok\n", what);
}

main()
{
	struct stat st;
	long t;
	register char *p;
	int f, n;
	signal(SIGSEGV, segv);
	printf("deep %d\n", deep(40));
	p = (char *)(((long)&end + 255) & ~255L);
	try("below the break", p - 1, 1);
	try("behind the break, write", p, 1);
	try("behind the break, read", p, 0);
	p = malloc(3000);
	try("new memory", p + 2999, 1);
	p += 2999 + 5000;	/* malloc takes a little more */
	try("behind it", p, 1);
	f = creat("limits.t", 0644);
	errno = 0; n = write(f, p, 10); printf("write from behind the break: %d %d\n", n, errno == EFAULT);
	errno = 0; n = write(f, "text", 4); printf("write: %d\n", n);
	close(f); f = open("limits.t", 0);
	errno = 0; n = read(f, p, 4); printf("read behind the break: %d %d\n", n, errno == EFAULT);
	time(&t); t -= 100000L;
	utime("limits.t", (char *)0);
	stat("limits.t", &st); printf("utime(0): %d\n", st.st_mtime > t);
	stat("/", &st); printf("/ has the i-node %d\n", st.st_ino);
	fflush(stdout);
	if (fork() == 0) { signal(SIGSEGV, SIG_DFL); *p = 1; exit(0); }
	wait(&n); printf("status %d\n", n & 0177);
	fflush(stdout);
	/* no room for the handler on the stack: the second signal ends it; segmented the stack may fill its segment, then sp goes round */
	if (fork() == 0) { if (sizeof(char *) == 2) endless(0); else { signal(SIGSEGV, SIG_DFL); *p = 1; } exit(0); }
	wait(&n); printf("endless recursion: status %d\n", n & 0177);
	exit(0);
}
