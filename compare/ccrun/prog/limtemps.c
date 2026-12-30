/* more than 1000 temporaries in a function: gopt gave up; more than 80 of them in use at one time: codgen stopped (issue #867) */
int a[10], b[10];

#define T1(k)	if (a[i] + b[j] > k && a[j] - b[i] < k + 3) a[i] = b[j] * (k + 2);
#define T5(k)	T1(k) T1(k + 1) T1(k + 2) T1(k + 3) T1(k + 4)
#define T20(k)	T5(k) T5(k + 5) T5(k + 10) T5(k + 15)

int
t1(i, j)
	int i, j;
{
	T20(0)
	T20(20)
	T20(40)
	return a[i] + b[j];
}

main()
{
	int i, j, s;

	for (i = 0; i < 10; i++) {
		a[i] = i * 3;
		b[i] = 7 - i;
	}
	s = 0;
	for (i = 0; i < 10; i++)
		for (j = 0; j < 10; j++)
			s = s * 3 + t1(i, j);
	printf("%d\n", s);
	return 0;
}
