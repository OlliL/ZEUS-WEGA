/* a parameter changed through a pointer: the register it came in was still read */
int g, ga[4];
long gl;

a1(p) int *p; { int x; x = g * 3; *p += 9; return g * 5 + x; }
a2() { int i, x, *p; p = &i; i = 3; x = i * 3; *p = 9; return i * 5 + x; }
a3(i) int i; { int *p; p = &i; *p = 9; return i * 5; }
a4(i) int i; { int *p; p = &i; (*p)++; return i + i + i; }
long a5(l) long l; { long *p; p = &l; *p = 70000L; return l + l; }
a6(i) int i; { int *p, x; p = &i; x = i * 2; *p = 9; return i * 5 + x; }
a7(i, p) int i, **p; { *p = &i; **p = 9; return i * 5; }
a8(j, i) int j, i; { int *p; j = i * 2; p = &i; *p += j; return i * 5 - j; }
a9(c) char c; { char *p; p = &c; *p += 2; return c * 5; }
a10(q) int *q; { int **p; p = &q; *p = ga; return *q * 3 + q[1]; }
a11(i) int i; { int x, y, *p; p = &i; x = i * 3, *p = 9, y = i * 5; return x * 100 + y; }
a13(u) unsigned u; { unsigned *p; if (p = &u) *p = 60000; return u / 7 + u % 7; }
long a14(l, i) long l; int i; { long *p; int *q; p = &l; q = &i; *q = 4; *p = i * 5; return l * i; }
long a15(l) long l; { int *p; p = (int *)&l; p[1] = 9; return l * 3; }
b1(i, n) int i, n; { int *p, s; s = 0; p = &i; while (n--) { s = s * 2 + i * 5; *p += 1; } return s; }
b2(i, c) int i, c; { int *p; if (c) { p = &i; *p = 9; } return i * 5; }
b3(i, c) int i, c; { int *p; p = &c; if (c) p = &i; *p = 9; return i * 5 + c; }

main()
{
	int *q;

	g = 3;
	ga[0] = 6;
	ga[1] = 7;
	printf("%d %d %d %d\n", a1(&g), a2(), a3(3), a4(3));
	printf("%ld %d %d %d\n", a5(3L), a6(3), a7(3, &q), a8(1, 3));
	printf("%d %d %d\n", a9(3), a10(&g), a11(3));
	printf("%d %ld %ld\n", a13(3), a14(3L, 2), a15(0x10003L));
	printf("%d %d %d %d %d\n", b1(3, 3), b2(3, 1), b2(3, 0), b3(3, 1), b3(3, 0));
	return 0;
}
