/* the difference of two global arrays, and of their elements at one index, is no constant 0 (issue #556) */
char a[100], b[50], buf[20];
int x[8], y[8];
long l[4], m[4];
struct { int h; char c; } s[4], t[4];

char *t1(sp) char *sp; { return sp + (a - b); }
int t2(i) int i; { return x[i] - y[i]; }
long t3(i) int i; { return l[i] - m[i]; }
int t4(i) int i; { return s[i].h - t[i].h + s[i].c - t[i].c; }
int t5(i) int i; { return x[i] == y[i]; }
int t6(i) int i; { return a[i] ^ b[i]; }
int t7() { return a == b; }

main()
{
	int i;

	for (i = 0; i < 4; i++) {
		x[i] = i * 5; y[i] = i + 3; l[i] = 70000L * i; m[i] = i; s[i].h = 9; t[i].h = i; s[i].c = i; t[i].c = 4; a[i] = i + 1; b[i] = 6;
	}
	printf("%d\n", t1(b + 3) == a + 3 && t1(buf) != buf);
	for (i = 0; i < 4; i++)
		printf("%d %ld %d %d %d\n", t2(i), t3(i), t4(i), t5(i), t6(i));
	printf("%d\n", t7());
	return 0;
}
