/* the standard input and output library: files, strings, words, positions, pipes, temporary files */
#include <stdio.h>
FILE *fopen(), *freopen(), *fdopen(), *popen(), *tmpfile();
char *gets(), *fgets(), *tmpnam(), *mktemp(), *strcpy();
long ftell(), tell(), lseek();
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

files() {
	FILE *f;
	char b[80];
	int i, n;
	static char big[BUFSIZ];

	num("fopen missing", (long)(fopen("nosuch", "r") == NULL), 1L);
	f = fopen("f", "w");
	for (i = 0; i < 3; i++) putw(i * 1000 - 500, f);
	num("ftell", ftell(f), 6L);
	fputs("line one\nline two\n", f); fputc('x', f); putc('\n', f);
	num("fwrite", (long)fwrite("abcdef", 2, 3, f), 3L); num("fclose", (long)fclose(f), 0L);
	f = fopen("f", "r");
	for (i = n = 0; i < 3; i++) n += getw(f) == i * 1000 - 500;
	num("getw", (long)n, 3L);
	str("fgets", fgets(b, 80, f), "line one\n"); str("fgets short", fgets(b, 5, f), "line"); num("getc", (long)getc(f), (long)' ');
	ungetc('#', f); num("ungetc", (long)fgetc(f), (long)'#');
	fseek(f, 6L, 0); str("fseek", fgets(b, 80, f), "line one\n"); num("ftell", ftell(f), 15L);
	fseek(f, -6L, 2); num("fread", (long)fread(b, 2, 9, f), 3L); num("feof", (long)(feof(f) != 0), 1L);
	clearerr(f); num("clearerr", (long)(feof(f) != 0), 0L);
	rewind(f); num("rewind", ftell(f), 0L); num("getc end", (long)(fseek(f, 0L, 2), fgetc(f)), (long)EOF);
	fclose(f);
	f = fopen("f", "a"); fprintf(f, "%d %s\n", 42, "end"); fclose(f);
	f = fopen("f", "r"); setbuf(f, big); fseek(f, 32L, 0);
	n = fscanf(f, "%d %s", &i, b); num("fscanf", (long)n, 2L); num("fscanf %d", (long)i, 42L); str("fscanf %s", b, "end"); fclose(f);
	f = fopen("f", "r+"); fseek(f, 6L, 0); fputs("LINE", f); fseek(f, 6L, 0); str("r+", fgets(b, 80, f), "LINE one\n"); fclose(f);
	f = fopen("f", "r"); /* issue #836 */ putc('x', f); fflush(f); num("ferror", (long)(putc('x', f) == EOF || ferror(f)), 1L); fclose(f);
	i = open("f", 2); lseek(i, 7L, 0); num("tell", tell(i), 7L);
	f = fdopen(i, "r"); num("fdopen", (long)getc(f), (long)'I'); num("fileno", (long)(fileno(f) == i), 1L); fclose(f);
	unlink("f");
}

pipes() {
	FILE *f;
	char b[80];

	f = popen("echo from the pipe; exit 3", "r"); str("popen r", fgets(b, 80, f), "from the pipe\n"); num("pclose", (long)pclose(f), 3L << 8);
	fflush(stdout);
	f = popen("cat; echo done", "w"); fputs("popen w\n", f); num("pclose", (long)pclose(f), 0L);
	num("system", (long)system("exit 2"), 2L << 8);
}

temp() {
	FILE *f;
	char a[L_tmpnam], b[L_tmpnam];

	tmpnam(a); tmpnam(b);
	num("tmpnam differs", (long)(strcmp(a, b) != 0), 1L); num("tmpnam length", (long)strlen(a), 18L); num("tmpnam place", (long)strncmp(a, "/usr/tmp/", 9), 0L);
	num("tmpnam free", (long)access(a, 0), -1L);
	num("tmpnam static", (long)(tmpnam((char *)0) == tmpnam((char *)0)), 1L);
	f = tmpfile(); num("tmpfile", (long)(f != NULL), 1L);
	if (f) { fputs("scratch", f); rewind(f); str("tmpfile", fgets(a, sizeof a, f), "scratch"); fclose(f); }
	strcpy(a, "tXXXXXX"); num("mktemp", (long)(mktemp(a) == a && strcmp(a, "tXXXXXX")), 1L);
}

format() {
	char b[80];
	int i, j;
	long l;
	double d;
	char c;

	sprintf(b, "%5d|%-5d|%05d|%x|%o|%u|%c|%%", 42, 42, 42, 255, 8, -1, 'z'); str("sprintf", b, "   42|42   |00042|ff|10|65535|z|%");
	sprintf(b, "%10.3s|%-10s|%s", "abcdef", "ab", "end"); str("sprintf %s", b, "       abc|ab        |end");
	sprintf(b, "%ld|%lx|%8.3f|%g", 123456789L, 0x12345678L, 3.14159, .0001); str("sprintf long, double", b, "123456789|12345678|   3.142|0.0001");
	num("sscanf", (long)sscanf("12 abc 77777 3.5 q", "%d %*s %ld %lf %c", &i, &l, &d, &c), 4L);
	num("sscanf %d", (long)i, 12L); num("sscanf %ld", l, 77777L); num("sscanf %lf", (long)(d * 10), 35L); num("sscanf %c", (long)c, (long)'q');
	num("sscanf [", (long)sscanf("aabbcc 1f", "%[ab]cc %x", b, &j), 2L); str("sscanf [", b, "aabb"); num("sscanf %x", (long)j, 31L);
}

input() {
	char b[80];

	str("gets", gets(b), "first line"); num("getchar", (long)getchar(), (long)'s'); str("scanf", (scanf("%s", b), b), "econd");
	freopen("in", "r", stdin); str("freopen", gets(b), "first line");
	puts("puts"); putchar('p'); putchar('\n');
	fputs("_strout ", stdout); _strout("-12", 3, -2, stdout, '0'); _strout("ab", 2, 3, stdout, '.'); putchar('\n');
}

/* the numbers with a sign, an exponent, significant digits: printf(3) (issues #772, #773, #835) */
numbers() {
	char b[120];

	sprintf(b, "%05d|%06.1f|%05ld|%+05d|%-5d|%05d|%5d", -42, -2.5, -42L, 42, -42, -12345, -42); str("sprintf %05d", b, "-0042|-002.5|-0042|+0042|-42  |-12345|  -42");
	sprintf(b, "%#06x|%#x|%08ld", 31, 31, 0x80000000L); str("sprintf %#06x", b, "0x001f|0x1f|-2147483648");
	sprintf(b, "%.2e|%e|%.0e|%.1E", 12345.678, 0.0, 5e-7, -1.5e100); str("sprintf %e", b, "1.23e+04|0.000000e+00|5e-07|-1.5E+100");
	sprintf(b, "%g|%g|%g|%g|%g", 11.390625, 100.0 / 3, 0.0001, 0.00001, 123456.7); str("sprintf %g", b, "11.3906|33.3333|0.0001|1e-05|123457");
	sprintf(b, "%g|%g|%g|%.3g|%G", 0.0, 100.0, 1500000.0, 2.0 / 3, 1e-10); str("sprintf %.3g", b, "0|100|1.5e+06|0.667|1E-10");
	sprintf(b, "%s%lz|%d%l", "old text", 5); str("sprintf %lz", b, "old textlz|5");
	gcvt(-1234.5678, 6, b); str("gcvt", b, "-1234.57");
}

/* the stream behind a closed one with a buffer of its own (issue #771) */
buffers() {
	static char big[BUFSIZ];
	FILE *f;
	char b[80];

	f = fopen("in", "r"); setbuf(f, big); fclose(f);
	f = fopen("in", "r"); getc(f); num("buffer of a closed stream", (long)(f->_base == big), 0L); fclose(f);
	f = fopen("g", "w"); fputs("scratch", f); fclose(f);
	f = fopen("g", "r"); str("written behind it", fgets(b, 80, f), "scratch"); fclose(f);
	unlink("g");
}

main() {
	FILE *f;

	f = fopen("in", "w"); fputs("first line\nsecond line\n", f); fclose(f);
	freopen("in", "r", stdin);
	input(); format(); temp(); pipes(); files(); numbers(); buffers();
	unlink("in");
	printf("result: %d wrong\n", bad);
	return 0;
}
