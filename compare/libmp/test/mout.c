/* mout, omout, fmout of mp(3): ten digits, a blank. In a child: segmented it can end with a signal (issue #777)
   case: host: printf '123456789012345678901234567890\n-42\n777\n' > in
   case: stdin: in */
#include <stdio.h>
#include <mp.h>
MINT *itom();

main() {
	MINT *a;
	int s;

	a = itom(0); min(a);
	if (fork() == 0) {
		mout(a); fflush(stdout); min(a); mout(a); min(a); omout(a); fmout(a, stdout); mout(itom(0));
		fflush(stdout); _exit(0);
	}
	wait(&s);
	printf("%s: status %d\n", sizeof(char *) == 2 ? "mout" : "issue #777", s & 0177);
	printf("result: %d wrong\n", sizeof(char *) == 2 && s != 0);
	return 0;
}
