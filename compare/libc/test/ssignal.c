/* ssignal, gsignal (ssignal(3)): the signals 1 to 15 */
#include <stdio.h>
#include <signal.h>
int (*ssignal())();
int bad, got;

num(s, n, x, v) char *s; {
	printf("%s(%d) %d", s, n, x);
	if (x != v) { printf(" WRONG, not %d", v); bad++; }
	printf("\n");
}

/* issue #769: the words in front of the table (its entry 0 is signal -4, found from the end of the memory), before the first call for 1, 2, 3 and after it */
extern int end, edata;
front() {
	register char *p;
	register int i, n;
	int act();

	ssignal(-4, act);
	for (p = (char *)&end - sizeof(int (*)()); p > (char *)&edata; p -= 2) if (*(int (**)())p == act) break;
	ssignal(-4, SIG_DFL);
	for (i = n = 0; i < 3; i++) n += ((int (**)())p)[i - 3] != 0;
	for (i = 1; i <= 3; i++) ssignal(i, act);
	for (i = 0; i < 3; i++) n += ((int (**)())p)[i - 3] == act;
	for (i = 1; i <= 3; i++) ssignal(i, SIG_DFL);
	num("entries written in front of the table", 0, n, 0);
}

act(n) { got = n; return n + 100; }

main() {
	int i;

	front();
	for (i = 1; i <= 15; i++) {
		num("gsignal default", i, gsignal(i), 0);
		num("ssignal first", i, ssignal(i, act) == SIG_DFL, 1);
	}
	for (i = 1; i <= 15; i++) {
		got = 0;
		num("gsignal", i, gsignal(i), i + 100); num("action", i, got, i);
		num("gsignal reset", i, gsignal(i), 0);
	}
	ssignal(5, SIG_IGN); num("gsignal ignored", 5, gsignal(5), 1); num("ssignal old", 5, ssignal(5, SIG_DFL) == SIG_IGN, 1);
	num("ssignal illegal", 17, ssignal(17, act) == SIG_DFL, 1); num("gsignal illegal", 17, gsignal(17), 0);
	printf("result: %d wrong\n", bad);
	return 0;
}
