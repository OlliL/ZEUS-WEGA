/* more than 163 variables whose address is taken, or that are read through one, in a function: gopt wrote behind the matrix of the aliases */
#define D(a)	int a/**/0, a/**/1, a/**/2, a/**/3, a/**/4, a/**/5, a/**/6, a/**/7, a/**/8, a/**/9;
#define S(a, k)	set(&a/**/0, k); set(&a/**/1, k + 1); set(&a/**/2, k + 2); set(&a/**/3, k + 3); set(&a/**/4, k + 4); \
	set(&a/**/5, k + 5); set(&a/**/6, k + 6); set(&a/**/7, k + 7); set(&a/**/8, k + 8); set(&a/**/9, k + 9);
#define A(a)	s = s * 3 + a/**/0 - a/**/1 + a/**/2 - a/**/3 + a/**/4 - a/**/5 + a/**/6 - a/**/7 + a/**/8 - a/**/9;

set(p, v)
	int *p, v;
{
	*p = v * v;
}

int
t1()
{
	int s, *p;
	D(a) D(b) D(c) D(d) D(e) D(f) D(g) D(h) D(i) D(j)

	S(a, 1) S(b, 13) S(c, 25) S(d, 37) S(e, 49)
	S(f, 2) S(g, 14) S(h, 26) S(i, 38) S(j, 50)
	p = &a3;
	*p += 5;
	s = a3;
	p = &j7;
	*p += s;
	A(a) A(b) A(c) A(d) A(e) A(f) A(g) A(h) A(i) A(j)
	return s;
}

main()
{
	printf("%d\n", t1());
	return 0;
}
