/* parameters in registers that go to the frame, above more than 255 bytes of temporaries of gopt or of arguments: their place did not fit into a short offset (scc) */
struct s2 { char a, b; };
struct s4 { int a, b; };
struct big { int v[150]; } bb;
int a[10], b[10];

#define T1(k)	if (a[i] + b[j] > k && a[j] - b[i] < k + 3) a[i] = b[j] * (k + 2);
#define T5(k)	T1(k) T1(k + 1) T1(k + 2) T1(k + 3) T1(k + 4)
#define T20(k)	T5(k) T5(k + 5) T5(k + 10) T5(k + 15)

/* ldl */
t1(i, j)
	int i, j;
{
	T20(0)
	return a[i] + b[j];
}

/* ldm: a long and two ints */
long
t2(i, j, l)
	int i, j;
	long l;
{
	T20(3)
	return l + a[i] + b[j];
}

/* ld: one int */
t3(i)
	int i;
{
	int j;

	j = 9 - i;
	T20(5)
	return a[i] - b[j];
}

/* structures that come in registers */
t4(s, t, i)
	struct s4 s;
	struct s2 t;
	int i;
{
	int j;

	j = s.b;
	T20(1)
	return a[i] * s.a + b[j] * t.a - t.b;
}

/* a parameter that is changed, and one whose address is taken */
t5(i, j)
	int i, j;
{
	int *p;

	p = &j;
	T20(2)
	i++;
	*p += 1;
	T5(7)
	return a[i] * 3 + b[j] + i * j;
}

/* without gopt: the arguments of a call take more than 255 bytes */
sum(x)
	struct big x;
{
	return x.v[0] + x.v[149];
}

t6(i, j)
	int i, j;
{
	return sum(bb) + i * 10 + j;
}

t7(i, l)
	int i;
	long l;
{
	return sum(bb) + i + (int)(l >> 8);
}

set()
{
	int i;

	for (i = 0; i < 10; i++) {
		a[i] = i * 3;
		b[i] = 7 - i;
	}
}

main()
{
	int i, j, s;
	long l;
	struct s4 x;
	struct s2 y;

	set();
	for (s = i = 0; i < 10; i++)
		for (j = 0; j < 10; j++)
			s = s * 3 + t1(i, j);
	printf("t1 %d\n", s);
	set();
	for (l = i = 0; i < 10; i++)
		for (j = 0; j < 10; j++)
			l = t2(i, j, l * 3 + 70000L);
	printf("t2 %ld\n", l);
	set();
	for (s = i = 0; i < 10; i++)
		s = s * 3 + t3(i);
	printf("t3 %d\n", s);
	set();
	for (s = i = 0; i < 10; i++) {
		x.a = i;
		x.b = 9 - i;
		y.a = i + 1;
		y.b = i * 2;
		s = s * 3 + t4(x, y, i);
	}
	printf("t4 %d\n", s);
	set();
	for (s = i = 0; i < 9; i++)
		for (j = 0; j < 9; j++)
			s = s * 3 + t5(i, j);
	printf("t5 %d\n", s);
	bb.v[0] = 1000;
	bb.v[149] = 2000;
	printf("t6 %d t7 %d\n", t6(4, 5), t7(3, 0x12345L));
	return 0;
}
