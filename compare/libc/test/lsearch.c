/* lsearch with a table of integers: a key with a byte of 0 in it (lsearch(3): "a pointer to the datum")
   case: known: issue #770
   case: expect: output contains 'the search runs past the end of the table'
   case: expect: exit 1 */
#include <stdio.h>
char *lsearch();
int tab[10] = { 1, 2, 300 };
int calls;
cmpint(a, b) int *a, *b; { if (++calls > 20) { printf("the search runs past the end of the table\n"); exit(1); } return *a - *b; }

main() {
	int n, k, *p, bad;

	n = 3; bad = 0;
	k = 300; p = (int *)lsearch((char *)&k, (char *)tab, &n, sizeof k, cmpint);
	printf("300: entry %d, n %d\n", p - tab, n); if (p != &tab[2] || n != 3) bad++;
	k = 0x4142; p = (int *)lsearch((char *)&k, (char *)tab, &n, sizeof k, cmpint);
	printf("0x4142: entry %d, n %d, value %x\n", p - tab, n, tab[3]); if (p != &tab[3] || n != 4 || *p != k) bad++;
	k = 7; calls = 0; p = (int *)lsearch((char *)&k, (char *)tab, &n, sizeof k, cmpint);
	printf("7: entry %d, n %d, value %d\n", p - tab, n, tab[4]); if (p != &tab[4] || n != 5 || *p != k) bad++;
	printf("result: %d wrong\n", bad);
	return 0;
}
