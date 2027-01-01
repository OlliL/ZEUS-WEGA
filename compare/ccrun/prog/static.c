/* statics behind chars of odd size (issue #755), fixed addresses are not run */
static char c1; static int i1; static char c3[3]; static long l1; static char c5[5]; static char *p1;
struct st { char a[3]; int i; long l; };
struct st mk(n) { struct st r; r.a[2] = n; r.i = n * 2; r.l = n * 70000L; return r; }
odd(p) char *p; { return (int) (long) p & 1; }
t1() { static char d; static int j; static char e[7]; static long x; static struct st s; d = 1; j = 2; e[6] = 3; x = 4; s = mk(5);
	printf("t1 %d %d %d %d %d %d\n", odd(&i1), odd(&l1), odd(&p1), odd(&j), odd(&x), odd(&s));
	i1 = 300; l1 = 80000L; p1 = "ok"; c1 = 7; c3[2] = 8; c5[4] = 9;
	printf("t1 %d %ld %s %d %d %d %d %d %d %ld\n", i1, l1, p1, c1, c3[2], c5[4], d, j, e[6], x);
	printf("t1 %d %d %ld\n", s.a[2], s.i, s.l); }
int fortran;
t2() { fortran = 5; { extern int late; late = fortran + 1; } printf("t2 %d\n", fortran); }
int late;
main() { t1(); t2(); printf("late %d\n", late); return 0; }
