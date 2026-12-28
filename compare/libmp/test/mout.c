/* mout, omout, fmout of mp(3): ten digits, a blank. In a child: a signal ends only it
   case: host: printf '123456789012345678901234567890\n-42\n777\n' > in; printf '%s' '-12x34' > f
   case: stdin: in */
#include <stdio.h>
#include <mp.h>
MINT *itom();

main() {
	MINT *a, *q;
	int s, c, bad;
	short r;
	FILE *f;

	a = itom(0); min(a);
	if (fork() == 0) {
		mout(a); fflush(stdout); min(a); mout(a); min(a); omout(a); fmout(a, stdout); mout(itom(0));
		fflush(stdout); _exit(0);
	}
	wait(&s);
	printf("%s: status %d\n", "mout", s & 0177);
	bad = s != 0;
	f = fopen("f", "r"); fmin(a, f); c = getc(f); fclose(f);	/* issue #837 */
	printf("behind the number in f: %c, in stdin: %d\n", c, getchar()); fmout(a, stdout); bad += c != 'x';
	q = itom(5); sdiv(itom(0), 7, q, &r); printf("0 / 7: %d, %d, length %d\n", r, mcmp(q, itom(0)), q->len); bad += r != 0 || q->len != 0;	/* issue #46 */
	printf("result: %d wrong\n", bad);
	return 0;
}
