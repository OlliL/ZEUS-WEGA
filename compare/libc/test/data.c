/* searching, strings, numbers, random numbers: what the man pages (3) say; crypt: the values of another crypt
   case: libs: -lm */
#include <stdio.h>
#include <ctype.h>
char *bsearch(), *lsearch(), *strcpy(), *strcat(), *strncat(), *strncpy(), *strchr(), *strrchr(), *strpbrk(), *strtok(), *index(), *rindex();
char *l64a(), *crypt(), *ecvt(), *fcvt(), *gcvt(), *malloc(), *calloc(), *realloc();
long a64l(), atol();
double atof(), frexp(), ldexp(), modf(), floor(), ceil(), fabs();
int bad;

num(s, x, v) char *s; long x, v; {
	printf("%s %ld", s, x);
	if (x != v) { printf(" WRONG, not %ld", v); bad++; }
	printf("\n");
}

str(s, x, v) char *s, *x, *v; {
	if (x == 0) x = "(null)";
	printf("%s <%s>", s, x);
	if (strcmp(x, v)) { printf(" WRONG, not <%s>", v); bad++; }
	printf("\n");
}

dbl(s, x, v) char *s; double x, v; {
	printf("%s %g", s, x);
	if (x != v) { printf(" WRONG, not %g", v); bad++; }
	printf("\n");
}

struct ent { char name[6]; int val; };
struct ent tab[10] = { "ape", 1, "bee", 2, "cat", 3, "dog", 4, "emu", 5 };
cmpent(a, b) struct ent *a, *b; { return strcmp(a->name, b->name); }
int nums[8] = { 40, -3, 7, 7, 1000, 0, -200, 12 };
cmpint(a, b) int *a, *b; { return *a - *b; }

search() {
	struct ent k, *p;
	int n, i;
	static char *all[] = { "ape", "bee", "cat", "dog", "emu" };

	for (i = 0; i < 5; i++) {
		strcpy(k.name, all[i]);
		p = (struct ent *)bsearch((char *)&k, (char *)tab, 5, sizeof k, cmpent);
		num("bsearch", (long)(p ? p->val : -1), (long)(i + 1));
	}
	strcpy(k.name, "aaa"); num("bsearch before", (long)(bsearch((char *)&k, (char *)tab, 5, sizeof k, cmpent) == 0), 1L);
	strcpy(k.name, "cow"); num("bsearch between", (long)(bsearch((char *)&k, (char *)tab, 5, sizeof k, cmpent) == 0), 1L);
	strcpy(k.name, "zoo"); num("bsearch behind", (long)(bsearch((char *)&k, (char *)tab, 5, sizeof k, cmpent) == 0), 1L);
	num("bsearch in none", (long)(bsearch((char *)&k, (char *)tab, 0, sizeof k, cmpent) == 0), 1L);
	n = 5;
	strcpy(k.name, "cat");
	p = (struct ent *)lsearch((char *)&k, (char *)tab, &n, sizeof k, cmpent);
	num("lsearch found", (long)(p - tab), 2L); num("lsearch n", (long)n, 5L);
	strcpy(k.name, "fox");
	p = (struct ent *)lsearch((char *)&k, (char *)tab, &n, sizeof k, cmpent);
	num("lsearch added", (long)(p - tab), 5L); num("lsearch n", (long)n, 6L); str("lsearch entry", tab[5].name, "fox");
	qsort((char *)nums, 8, sizeof nums[0], cmpint);
	for (i = 1; i < 8; i++) if (nums[i - 1] > nums[i]) break;
	num("qsort in order", (long)i, 8L); num("qsort first", (long)nums[0], -200L); num("qsort last", (long)nums[7], 1000L);
}

strings() {
	char b[40], *p;
	static char w[] = "one,two;;three";

	num("strcspn", (long)strcspn("hello, world", ", "), 5L); num("strcspn none", (long)strcspn("hello", "xyz"), 5L); num("strcspn first", (long)strcspn("hello", "h"), 0L);
	num("strspn", (long)strspn("aabbc", "ab"), 4L);
	str("strpbrk", strpbrk("hello, world", " ,"), ", world"); num("strpbrk none", (long)(strpbrk("abc", "x") == 0), 1L);
	str("strchr", strchr("abcabc", 'b'), "bcabc"); str("strrchr", strrchr("abcabc", 'b'), "bc"); str("strchr end", strchr("abc", 0), "");
	str("index", index("abcabc", 'c'), "cabc"); str("rindex", rindex("abcabc", 'a'), "abc"); num("index none", (long)(index("abc", 'x') == 0), 1L);
	strcpy(b, "ab"); strcat(b, "cd"); strncat(b, "efgh", 2); str("strcat, strncat", b, "abcdef");
	strncpy(b, "xy", 5); str("strncpy", b, "xy"); num("strncpy fills", (long)(b[2] | b[3] | b[4]), 0L); num("strncpy stops", (long)b[5], (long)'f');
	num("strcmp", (long)(strcmp("abc", "abd") < 0), 1L); num("strncmp", (long)strncmp("abcx", "abcy", 3), 0L); num("strlen", (long)strlen("12345"), 5L);
	str("strtok 1", strtok(w, ",;"), "one"); str("strtok 2", strtok((char *)0, ",;"), "two"); str("strtok 3", strtok((char *)0, ",;"), "three");
	num("strtok end", (long)(strtok((char *)0, ",;") == 0), 1L);
	swab("badc", b, 4); b[4] = 0; str("swab", b, "abcd");
}

numbers() {
	int e, s;
	double d, ip;
	char b[30];
	long l;

	num("abs", (long)abs(-5), 5L); num("abs", (long)abs(5), 5L);
	num("atoi", (long)atoi("  -123x"), -123L); num("atol", atol("1234567"), 1234567L); num("atol", atol("-70000"), -70000L);
	dbl("atof", atof("12.5e1"), 125.); dbl("atof", atof("-.25"), -.25);
	dbl("frexp", frexp(10., &e), .625); num("frexp exp", (long)e, 4L); dbl("ldexp", ldexp(.625, 4), 10.);
	dbl("modf", modf(3.25, &ip), .25); dbl("modf int", ip, 3.);
	dbl("floor", floor(-1.5), -2.); dbl("ceil", ceil(-1.5), -1.); dbl("fabs", fabs(-1.5), 1.5);
	str("ecvt", ecvt(3.14159, 4, &e, &s), "3142"); num("ecvt point", (long)e, 1L); num("ecvt sign", (long)s, 0L);
	str("fcvt", fcvt(-12.345, 2, &e, &s), "1235"); num("fcvt point", (long)e, 2L); num("fcvt sign", (long)(s != 0), 1L);
	str("gcvt", gcvt(.5, 6, b), "0.5"); str("gcvt", gcvt(1234., 6, b), "1234");
	str("l64a", l64a(0L), ""); str("l64a", l64a(1L), "/"); str("l64a", l64a(123456L), l64a(a64l(l64a(123456L))));
	for (l = 1; l > 0 && l < 1000000000L; l = l * 7 + 3) if (a64l(l64a(l)) != l) { printf("a64l(l64a(%ld)) WRONG\n", l); bad++; }
	num("a64l", a64l("zz"), 4095L); num("a64l", a64l("/."), 1L);
	num("toupper", (long)toupper('a'), (long)'A'); num("toupper", (long)toupper('1'), (long)'1'); num("tolower", (long)tolower('Q'), (long)'q');
}

random() {
	int a[5], i, n;

	srand(1); for (i = 0; i < 5; i++) a[i] = rand();
	srand(1); for (i = n = 0; i < 5; i++) n += a[i] == rand();
	num("rand again", (long)n, 5L);
	for (i = n = 0; i < 1000; i++) if (rand() < 0) n++;
	num("rand below 0", (long)n, 0L);
}

memory() {
	char *p, *q;
	int i, n;

	p = malloc(100); for (i = 0; i < 100; i++) p[i] = i;
	q = malloc(50); p = realloc(p, 300);
	for (i = n = 0; i < 100; i++) n += p[i] == i;
	num("realloc keeps", (long)n, 100L);
	free(q); free(p);
	p = calloc(20, 5); for (i = n = 0; i < 100; i++) n += p[i] == 0;
	num("calloc clears", (long)n, 100L);
}

main() {
	search(); strings(); numbers(); random(); memory();
	str("crypt", crypt("secret", "ab"), "abNANd1rDfiNc"); str("crypt", crypt("password", "zz"), "zzXUHfURnGg8I");
	printf("result: %d wrong\n", bad);
	return 0;
}
