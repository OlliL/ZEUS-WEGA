/* ccrun: constants computed by the compiler: types, sign, shift, division, long. Every test is a program of its own (its names begin with tN), called by main() */

t1main() { int t1x, t1y; t1x = 100; t1y = t1x >> 2; printf("%d %d\n", t1y, -100 >> 1); return 0; }
t2main() { int t2x, t2y; long t2l; t2x = 300; t2y = t2x * 200; t2l = t2y; printf("%d %ld\n", (int)(short)t2y, (long)(short)t2l); return 0; }
t3main() { unsigned t3u, t3v; long t3l; t3u = 40000; t3v = t3u / 3; t3l = t3u; printf("%u %u %ld %d\n", t3v, t3u >> 2, t3l, t3u > 5); return 0; }
t4main() { int t4x, t4y; t4x = 5; t4y = 0; if (t4y) printf("%d\n", t4x / t4y); printf("%d\n", t4x); return 0; }
t5main() { double t5d; int t5i, t5k; t5d = 2.5; t5i = t5d; t5k = t5d > 2.0; printf("%d %d\n", t5i, t5k); if (t5d < 1.0) printf("no\n"); if (t5d == 2.5) printf("yes\n"); return 0; }
t6main() { double t6d, t6e; t6d = 2.5; t6e = t6d * 2.0 - 1.0; printf("%g %d\n", t6e, !t6d); return 0; }
t7main() { char t7c; int t7i; t7i = 300; t7c = t7i; t7i = t7c; printf("%d\n", t7i); return 0; }
t8main() { long t8l; int t8i; t8l = 100000L; t8i = t8l >> 4; printf("%d %ld %d\n", t8i, t8l << 2, t8l == 100000L); return 0; }
t9main() { unsigned long t9l; t9l = 0x80000000L; printf("%ld %d\n", (t9l >> 4) & 0x7fffffffL, t9l > 5); return 0; }
t10main() { int t10i; t10i = 5; printf("%d %d %d %d\n", -t10i, ~t10i & 255, !t10i, t10i ^ 3); return 0; }
t11main() { unsigned t11u; int t11i; t11u = 1; t11i = -1; printf("%d %d\n", t11u < t11i, t11u < (unsigned)t11i); return 0; }
t12main() { long t12l; int t12i; t12i = -7; t12l = t12i; printf("%ld %d %d\n", t12l, t12i / 2, t12i % 4); t12l = (unsigned short)t12i; printf("%ld\n", t12l); return 0; }
t13main() { int t13i; t13i = 2; if (t13i * 3 == 6 && t13i - 2 == 0 && (t13i | 4) == 6) printf("ok\n"); switch (t13i + 1) { case 3: printf("3\n"); } return 0; }
t14main() { double t14d; float t14f; t14d = 0.; if (t14d) printf("a\n"); if (2.) printf("b\n"); t14f = 1.5; t14d = t14f + 1; printf("%g\n", t14d); return 0; }
t15main() { unsigned char t15c; int t15i; t15c = 200; t15i = t15c + 100; t15c = t15i; printf("%d %d\n", t15i, t15c); return 0; }
int t16x, t16y, t16z, t16w;
t16main() { t16x = 100; t16y = t16x >> 2; t16z = t16x << 2; t16w = -t16x >> 1; printf("%d %d %d\n", t16y, t16z, t16w); return 0; }
int t17x, t17y; long t17l;
t17main() { t17x = 300; t17y = t17x * 200; t17l = t17y; printf("%d %ld\n", (int)(short)t17y, (long)(short)t17l); return 0; }
unsigned t18u, t18v; int t18i; long t18l;
t18main() { t18u = 40000; t18v = t18u / 3; t18l = t18u; t18i = t18u > 5; printf("%u %ld %d\n", t18v, t18l, t18i); t18v = t18u >> 2; t18i = t18u % 7; printf("%u %d\n", t18v, t18i); return 0; }
int t19x, t19y, t19z;
t19main() { t19x = 5; t19y = 0; if (t19z) printf("%d\n", t19x / t19y); printf("%d\n", t19x); return 0; }
double t20d; int t20i, t20k;
t20main() { t20d = 2.5; t20i = t20d; t20k = t20d > 2.0; printf("%d %d\n", t20i, t20k); if (t20d < 1.0) printf("no\n"); if (t20d == 2.5) printf("yes\n"); return 0; }
double t21d, t21e; int t21i;
t21main() { t21d = 2.5; t21e = t21d * 2.0 - 1.0; t21i = !t21d; printf("%g %d\n", t21e, t21i); return 0; }
char t22c; int t22i;
t22main() { t22i = 300; t22c = t22i; t22i = t22c; printf("%d\n", t22i); return 0; }
long t23l, t23m; int t23i, t23j;
t23main() { t23l = 100000L; t23i = t23l >> 4; t23m = t23l << 2; t23j = t23l == 100000L; printf("%d %ld %d\n", t23i, t23m, t23j); return 0; }
unsigned long t24l, t24m; int t24j;
t24main() { t24l = 0x80000000L; t24m = t24l >> 4; t24j = t24l > 5; printf("%lx %d\n", t24m & 0x7fffffffL, t24j); return 0; }
int t25i, t25a, t25b, t25c, t25d;
t25main() { t25i = 5; t25a = -t25i; t25b = ~t25i & 255; t25c = !t25i; t25d = t25i ^ 3; printf("%d %d %d %d\n", t25a, t25b, t25c, t25d); return 0; }
unsigned t26u; int t26i, t26j;
t26main() { t26u = 1; t26i = -1; t26j = t26u < (unsigned)t26i; printf("%d\n", t26j); t26j = (unsigned)t26i > 3; printf("%d\n", t26j); return 0; }
long t27l; int t27i, t27j, t27k;
t27main() { t27i = -7; t27l = t27i; t27j = t27i / 2; t27k = t27i % 4; printf("%ld %d %d\n", t27l, t27j, t27k); t27l = (unsigned short)t27i; printf("%ld\n", t27l); return 0; }
int t28i;
t28main() { t28i = 2; if (t28i * 3 == 6 && t28i - 2 == 0 && (t28i | 4) == 6) printf("ok\n"); switch (t28i + 1) { case 3: printf("3\n"); } return 0; }
double t29d; float t29f;
t29main() { t29d = 0.; if (t29d) printf("a\n"); if (2.) printf("b\n"); t29f = 1.5; t29d = t29f + 1; printf("%g\n", t29d); return 0; }
unsigned char t30c; int t30i;
t30main() { t30c = 200; t30i = t30c + 100; t30c = t30i; printf("%d %d\n", t30i, t30c); return 0; }
int t31x, t31y, t31s; long t31l;
t31main() { t31s = 3; t31x = 32000; t31y = t31x + 1000; t31l = (short)t31y; t31l += t31s; printf("%ld\n", t31l); t31x = 7; t31l = 1; t31l <<= 20; t31l = t31l * t31x; printf("%ld\n", t31l); return 0; }
char t32c;
t32f(t32p) char *t32p; { return *t32p; } int t32i, t32a[3];
t32main() { t32c = 'x'; t32i = t32c == 'x'; t32a[1] = t32i + 1; t32i = t32a[1] & 3; printf("%d %d %d\n", t32c, t32i, t32a[1]); return 0; }
t33main() { int t33i; unsigned t33u; char t33c; short t33k; t33i = -7; t33u = 60000; t33k = -9;
printf("%d %d %d %d %d ", (int) ((unsigned) (t33i / 2) & 0x7fff), (int) ((unsigned) (t33i % 4) & 0x7fff), (int) ((unsigned) (t33i >> 1) & 0x7fff), (int) (t33u / 7), (int) (t33u >> 2)); printf("%d ", (int) (t33u % 1000) + (int) ((unsigned) t33i / (unsigned) 3 & 0xff));
printf("%d ", (int) ((unsigned) (t33i /= 2) & 0x7fff)); printf("%d ", (int) (t33u >>= 1)); printf("%d ", (int) ((unsigned) (t33i >>= 1) & 0x7fff)); printf("%d\n", (int) (t33u %= 7)); return 0; }
long t34l; unsigned long t34ul;
t34f(t34x, t34y) long t34x, t34y; { return (unsigned int) ((long) ((unsigned long) t34x % (unsigned long) t34y) == 15L); }
t34main() { t34l = -90000; t34ul = 4000000000; printf("%d ", t34f(-1L, 16L)); printf("%d %d %d ", (long) (t34ul / 3) == 1333333333L, (long) (t34ul % 7) == 4L, (long) (t34ul >> 4) == 250000000L); printf("%ld ", (long) ((unsigned long) (t34l / 7) + 1)); if ((unsigned long) (t34l / 2) > 5) printf("big "); if ((long) (t34ul >>= 1) == 2000000000L) printf("shift "); if ((long) (t34ul /= 3) == 666666666L) printf("div"); printf("\n"); return 0; }
unsigned long t35ul;
t35main() { t35ul = 4000000000; if ((long) (t35ul >>= 1) == 2000000000L) printf("shift "); if ((long) (t35ul /= 3) == 666666666L) printf("div"); printf(" %ld\n", t35ul); return 0; }
unsigned long t36ul; long t36l;
t36g(){}
t36main() { t36ul = 4000000000; t36l = 5; printf("%d ", (int) (t36l / 7)); if ((long) (t36ul >>= 1) == 2000000000L) printf("shift "); if ((long) (t36ul /= 3) == 666666666L) printf("div"); printf(" %ld\n", t36ul); return 0; }
unsigned long t37ul; long t37l;
t37main() { t37ul = 4000000000; t37l = 90;  if ((unsigned long) (t37l / 2) > 5) printf("big "); if ((long) (t37ul >>= 1) == 2000000000L) printf("shift "); printf(" %ld\n", t37ul); return 0; }
unsigned long t38ul; long t38l;
t38main() { t38l = 90; t38ul = 4000000000;  if (t38l > 5) printf("big "); t38ul >>= 1; if (t38ul == 2000000000L) printf("shift "); printf(" %ld\n", t38ul); return 0; }
unsigned long t39ul; char t39gc; unsigned char t39uc; long t39gl;
t39main() { int t39i; t39ul = 5; t39gl = 7; t39gc = 3; t39uc = 250; for (t39i = 0; t39i < 9; t39i++) { t39ul += 100000L; t39gl += 70000L; t39gc += 2; t39uc += 3; t39ul ^= t39gl; } printf("%ld %ld %d %d\n", t39ul, t39gl, t39gc, t39uc); return 0; }
main()
{
	t1main();
	t2main();
	t3main();
	t4main();
	t5main();
	t6main();
	t7main();
	t8main();
	t9main();
	t10main();
	t11main();
	t12main();
	t13main();
	t14main();
	t15main();
	t16main();
	t17main();
	t18main();
	t19main();
	t20main();
	t21main();
	t22main();
	t23main();
	t24main();
	t25main();
	t26main();
	t27main();
	t28main();
	t29main();
	t30main();
	t31main();
	t32main();
	t33main();
	t34main();
	t35main();
	t36main();
	t37main();
	t38main();
	t39main();
	return 0;
}
