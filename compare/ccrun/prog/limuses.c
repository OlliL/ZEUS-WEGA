/* a value used more than 127 times in a function: its uses were counted in a char */
#define T1(k)	s ^= x * y + k; s += x * y;
#define T5(k)	T1(k) T1(k + 3) T1(k + 6) T1(k + 9) T1(k + 12)
#define T25(k)	T5(k) T5(k + 20) T5(k + 40) T5(k + 60) T5(k + 80)

int
t1(x, y)
	int x, y;
{
	int s;

	s = 0;
	T25(1)
	T25(200)
	T25(400)
	return s;
}

main()
{
	printf("%d %d\n", t1(3, 5), t1(-7, 11));
	return 0;
}
