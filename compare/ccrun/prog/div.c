/* quotients of int and unsigned: their sign in every use (issue #74) */
int gi = -80, gm = 8, t[4];
unsigned gu = 65000;
long gl;

long f1(n) int n; { return n / 8; }
long f2(n, m) register int n, m; { register long s; s = n / m; return s; }
long f3(n, m) unsigned n, m; { return n / m; }
long f4(n) int n; { return n /= 3; }
long f5(n) int n; { long s; s = 100000; s += n / 7; return s; }
int f6(n, m) int n, m; { return n / m < 0; }
int f7(n, m) int n, m; { if (n / m > -3) return 1; return 2; }
int f8(n, m) unsigned n, m; { return n / m > 40000; }
int f9(n, m) int n, m; { return n / m >> 1; }
int f10(n, m) int n, m; { return n / m / 2; }
int f11(n, m) int n, m; { return n / m % 3; }
double f12(n, m) int n, m; { return n / m; }
long f13(c) char c; { return c / 4; }
long f14(n, m) int n, m; { return (long) (n / m) * (n / m); }
long f15(n, m) int n, m; { return -(n / m); }
long f16(n, m) unsigned n, m; { n /= m; return n; }
int f17(n, m) int n, m; { return n / m == -5 ? n / m : m / n; }

main()
{
	printf("%ld %ld %ld %ld %ld\n", f1(-80), f2(-80, 7), f3(gu, 3), f4(-100), f5(-700));
	printf("%d %d %d %d\n", f6(-9, 2), f7(-9, 2), f7(-9, 4), f8(gu, 1));
	printf("%d %d %d\n", f9(-90, 5), f10(-90, 5), f11(-100, 9));
	printf("%d %ld %ld %ld %ld\n", (int) f12(-90, 4), f13(-100), f14(-90, 4), f15(-90, 4), f16(gu, 2));
	printf("%d %d\n", f17(-10, 2), f17(-10, 30));
	gl = gi / gm; printf("%ld ", gl);
	gl = gu / gm; printf("%ld ", gl);
	gl += gi / gm; printf("%ld ", gl);
	t[1] = gi / gm; printf("%d ", t[-gi / gm - 9]);
	gi /= gm; gl = gi; printf("%ld\n", gl);
	exit(0);
}
