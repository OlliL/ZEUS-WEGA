/* pwb(3): the interfaces of the system calls, fatal, users, memory; regcmp(3), regex(3)
   case: env: LOGNAME=anna
   case: host: mkdir -p $Z8K_OVERLAY/etc; printf 'root::0:0:The Root:/:/bin/csh\nanna::7:3:Anna:/z/anna:/bin/csh\n' > $Z8K_OVERLAY/etc/passwd */
#include <stdio.h>
#include <sys/types.h>
#include <macros.h>
#include <fatal.h>
char *userdir(), *username(), *logname(), *strcpy(), *strncpy(), *regcmp(), *regex(), *malloc();
FILE *fdfopen();
#undef abs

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
	fflush(stdout);
}

int calls;
note(m) char *m; { calls++; printf("Ffunc <%s>\n", m); fflush(stdout); }

msgs() {
	num("fatal", (long)fatal("quiet"), -1L);
	Fflags = FTLMSG | FTLFUNC; Ffunc = note; Fvalue = -7;
	num("fatal message", (long)fatal("said"), -7L); num("Ffunc", (long)calls, 1L); Ffile = "name"; num("Ffile", (long)fatal("said"), -7L);
}

jump() {
	Fflags = FTLJMP;
	if (setret(Fjmp)) { printf("longret from fatal\n"); return; }
	fatal("back"); num("behind fatal", 1L, 0L);
}

opens() {
	int f, p[2];
	FILE *o;
	char b[20];

	Fflags = FTLMSG;
	f = xcreat("f", 0644); num("xcreat", (long)(f > 2), 1L); num("xwrite", (long)xwrite(f, "text\n", 5), 5L); close(f);
	f = xopen("f", 0); num("xopen", (long)(f > 2), 1L); o = fdfopen(f, 0); str("fdfopen", o ? fgets(b, 20, o) : 0, "text\n"); fclose(o);
	num("xopen missing", (long)xopen("nosuch", 0), -1L); num("xcreat no directory", (long)xcreat("no/such", 0644), -1L);
	
	num("xpipe", (long)xpipe(p), 0L); num("xwrite closed", (long)xwrite(17, "x", 1), -1L);
	unlink("f");
}

links() {
	int f;

	Fflags = FTLMSG;
	close(creat("a", 0644)); num("xlink", (long)xlink("a", "b"), 0L); num("the link", (long)access("b", 0), 0L); num("xlink there", (long)xlink("a", "b"), -1L);
	num("xunlink", (long)xunlink("b"), 0L); num("xunlink missing", (long)xunlink("b"), -1L);
	num("rename", (long)rename("a", "c"), 0L); num("renamed", (long)access("c", 0), 0L); num("old name", (long)access("a", 0), -1L); unlink("c"); unlink("a"); unlink("b");
}

users() {
	str("userdir", userdir(7), "/z/anna"); str("userdir again", userdir(7), "/z/anna"); num("userdir none", (long)(userdir(55) == 0), 1L);
	str("username", username(7), "anna"); str("username none", username(55), "55");
}
login() { str("logname", logname(), "anna"); }

dir() {
	char b[200], c[200];
	FILE *p, *popen();

	chdir("/usr/lib"); b[0] = 0; num("curdir", (long)curdir(b), 0L);
	p = popen("pwd", "r"); fgets(c, 200, p); pclose(p); c[strlen(c) - 1] = 0;
	num("curdir is pwd", (long)strcmp(b, c), 0L); str("curdir", b, "/usr/lib"); num("still there", (long)access("libPW.a", 0), 0L);
}

memory() {
	char *a, *b, *c, *xalloc();

	int i;

	a = xalloc(100); b = xalloc(100); c = xalloc(100); xfree(a); xfree(b); num("two free blocks are joined, the second behind the first", (long)(xalloc(200) == a), 1L); xfree(c); xfree(a);
	for (i = 0; i < 12; i++) { a = xalloc(3000); zero(a, 3000); b = xalloc(700); zero(b, 700); xfree(a); }
	xfreeall();
	a = xalloc(100); b = xalloc(50); strcpy(a, "first"); strcpy(b, "second"); xfree(a); c = xalloc(40); num("xalloc takes the free block", (long)(c == a), 1L); str("xalloc", b, "second"); xfree(b); xfree(c); xfreeall();
}

locks() {
	int f, n;

	num("lockit", (long)lockit("l", 2, getpid()), 0L); f = open("l", 0); n = 0; read(f, &n, 2); close(f); num("its pid", (long)(n == getpid()), 1L);
	num("unlockit wrong", (long)unlockit("l", 1), -1L); num("unlockit", (long)unlockit("l", getpid()), 0L); num("lock gone", (long)access("l", 0), -1L);
}

extern char *__loc1;
match() {
	char *e, *r, a[20], b[20];
	static char s[] = "to user=anna, room 412";

	e = regcmp("[a-z]+=", "([a-z]+)$0", (char *)0); num("regcmp", (long)(e != 0), 1L); a[0] = 0;
	r = regex(e, s, a); str("regex", r, ", room 412"); str("$0", a, "anna"); str("__loc1", __loc1, "user=anna, room 412");
	e = regcmp("^to", (char *)0); str("regex ^", regex(e, s), " user=anna, room 412"); num("regex none", (long)(regex(e, "go to") == 0), 1L);
	e = regcmp("([0-9]{3})$0$", (char *)0); a[0] = 0; r = regex(e, s, a); num("regex $", (long)(r != 0 && *r == 0), 1L); str("{3}", a, "412");
	num("regcmp wrong", (long)(regcmp("[a-", (char *)0) == 0), 1L);
}

two() {
	char *e, *r, a[20], b[20], v[6][4];
	int i;

	e = regcmp("(a.*n)$0(a)$1", (char *)0); a[0] = b[0] = 0; r = regex(e, "to user=anna, room 412", a, b); str("two values", a, "ann"); str("two values", b, "a");
	e = regcmp("a", "b+", "c", "d", "e", "f", "[g]", "h", (char *)0); r = regex(e, "xabbcdefghij"); str("an expression in eight parts", r, "ij");
	e = regcmp("(a)$0(b)$1(c)$2(d)$3(e)$4(f)$5", (char *)0); r = regex(e, "abcdefg", v[0], v[1], v[2], v[3], v[4], v[5]); str("six values", r, "g");
	for (i = 0; i < 6; i++) { b[0] = 'a' + i; b[1] = 0; str("a value", v[i], b); }
}

main() {
	run("msgs", msgs); run("jump", jump); run("opens", opens); run("links", links); run("users", users); run("login", login); run("dir", dir); run("memory", memory); run("lock", locks); run("match", match); run("two", two);
	printf("result: %d wrong\n", bad);
	return 0;
}
