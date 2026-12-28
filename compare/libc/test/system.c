/* ptrace(2), sptrace(2), stime(2), syscon (the system call 67), getpass(3)
   case: machine: user 100 100
   case: machine: time 600000000
   case: machine: console
   case: operator: at 'Word:' type 'secret123\n' */
#include <stdio.h>
#include <signal.h>
#include <errno.h>
extern int errno;
char *getpass();
int bad, child;
int cell = 0x1234;

num(s, x, v) char *s; long x, v; {
	printf("%s %ld", s, x);
	if (x != v) { printf(" WRONG, not %ld", v); bad++; }
	printf("\n");
	fflush(stdout);
}
long tr(r, a, d) char *a; { errno = 0; return sizeof(char *) == 4 ? sptrace(r, child, a, d) : ptrace(r, child, a, d); }

main() {
	int st; long t; char *p;
	struct { int sw; long kernel, memory; int term; long spare; int fill[8]; } c;

	if ((child = fork()) == 0) { tr(0, (char *)0, 0); kill(getpid(), SIGTRAP); _exit(cell == 0x4321 ? 7 : 8); }
	wait(&st); num("stopped", (long)st, (long)(SIGTRAP << 8 | 0177));
	num("read", (long)((int)tr(2, (char *)&cell, 0)), 0x1234L); tr(5, (char *)&cell, 0x4321); num("write", (long)errno, 0L); num("read again", (long)((int)tr(2, (char *)&cell, 0)), 0x4321L);
	tr(7, (char *)1, 0); num("go on", (long)errno, 0L); wait(&st); num("its status", (long)st, 7L << 8);
	tr(2, (char *)&cell, 0); num("no child", (long)errno, (long)ESRCH);
	if ((child = fork()) == 0) { tr(0, (char *)0, 0); kill(getpid(), SIGTRAP); _exit(1); }
	wait(&st); tr(8, (char *)0, 0); num("kill", (long)errno, 0L); wait(&st); num("ended", (long)((st & 0177) != 0177), 1L);
	time(&t); t += 100; errno = 0; num("stime of a user", (long)stime(&t), -1L); num("errno", (long)errno, (long)EPERM);
	c.memory = 0L; num("syscon", (long)syscon(&c), 0L); num("memory", (long)(c.memory > 100000L), 1L);
	p = getpass("Word:"); printf("getpass <%s>\n", p); if (strcmp(p, "secret12")) { printf("WRONG\n"); bad++; }
	printf("result: %d wrong\n", bad);
	return 0;
}
