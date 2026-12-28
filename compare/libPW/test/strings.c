/* pwb(3): the strings and numbers */
#include <stdio.h>
char *cat(), *repeat(), *satoi(), *sname(), *strend(), *trnslat(), *zero(), *zeropad(), *dname(), *substr(), *move(), *strcpy();
long patol();

int bad;
num(s, x, v) char *s; long x, v; {
	printf("%s %ld", s, x);
	if (x != v) { printf(" WRONG, not %ld", v); bad++; }
	printf("\n");
	fflush(stdout);
}

str(s, x, v) char *s, *x, *v; {
	if (x == 0) x = "(null)";
	printf("%s <%s>", s, x);
	if (strcmp(x, v)) { printf(" WRONG, not <%s>", v); bad++; }
	printf("\n");
	fflush(stdout);
}

/* f in a child: a fault ends only it */
run(s, f) char *s; int (*f)(); {
	int st;

	if (fork() == 0) { bad = 0; (*f)(); fflush(stdout); _exit(bad); }
	wait(&st);
	num(s, (long)st, 0L);
}

look() {
	num("any", (long)any('b', "abc"), 1L); num("any none", (long)any('x', "abc"), 0L);
	num("anystr", (long)anystr("hello", "xl"), 2L); num("anystr none", (long)anystr("hello", "xyz"), -1L);
	num("balbrk", (long)balbrk("a[bc=2]=3", "({[", ")}]", "="), 7L); num("balbrk unmatched", (long)balbrk("a[bc=2=3", "({[", ")}]", "="), -1L); num("balbrk nested", (long)balbrk("(a[=]=)=", "({[", ")}]", "="), 7L);
	num("balbrk end", (long)balbrk("abc", "(", ")", "="), 3L);
	num("imatch", (long)imatch("ab", "abc"), 1L); num("imatch no", (long)imatch("ac", "abc"), 0L);
	num("index", (long)index("hello world", "lo w"), 3L); num("index none", (long)index("hello", "lx"), -1L); num("index again", (long)index("aab", "ab"), 1L);
	num("verify", (long)verify("aabcx", "abc"), 4L); num("verify none", (long)verify("abc", "cba"), -1L);
}

change() {
	char b[60];

	str("cat", cat(b, "one", (char *)0), "one"); str("cat 3", cat(b, "one", "two", "three", (char *)0), "onetwothree"); str("cat 7", cat(b, "1", "2", "3", "4", "5", "6", "7", (char *)0), "1234567");
	str("repeat", repeat(b, "ab", 3), "ababab"); str("repeat 0", repeat(b, "ab", 0), "");
	str("sname", sname(strcpy(b, "/usr/bin/who")), "who"); str("sname simple", sname(strcpy(b, "who")), "who");
	num("strend", (long)(strend(b) - b), 3L);
	str("trnslat", trnslat("banana", "an", "oN", b), "boNoNo"); strcpy(b, "a-b-c"); repl(b, '-', '+'); str("repl", b, "a+b+c");
	strcpy(b, "xxxxxx"); num("zero", (long)(zero(b, 4) == b && b[0] == 0 && b[3] == 0 && b[4] == 'x'), 1L);
	str("zeropad", zeropad(strcpy(b, "   12 3")), "00012 3");
	str("dname", dname(strcpy(b, "/bin/who")), "/bin"); str("dname root", dname(strcpy(b, "/zeus")), "/"); str("dname simple", dname(strcpy(b, "file")), ".");
	strcpy(b, "................"); move("abcdefg", b + 1, 7); str("move", b, ".abcdefg........"); move("xyz", b + 10, 2); str("move 2", b, ".abcdefg..xy....");
	b[30] = 0; substr("abcdef", b, 2, 3); b[3] = 0; str("substr", b, "cde"); substr("abcdef", b, 3, -1); str("substr all", b, "def");
}

numbers() {
	int i;

	num("patoi", (long)patoi("1234"), 1234L); num("patoi bad", (long)patoi("12x"), -1L);
	num("patol", patol("1234567"), 1234567L); num("patol bad", patol("x"), -1L);
	str("satoi", satoi("42abc", &i), "abc"); num("satoi int", (long)i, 42L);
}

main() {
	run("look", look); run("change", change); run("numbers", numbers);
	printf("result: %d wrong\n", bad);
	return 0;
}
