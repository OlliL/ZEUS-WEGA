/* ccrun: long products and quotients, unsigned char, char. Every test is a program of its own (its names begin with tN), called by main() */

int t1i, t1j, t1k; long t1l; char t1c; unsigned t1u; struct { int t1f : 5; unsigned t1h : 7; } t1s;
t1main() { t1i = 3; t1j = 4; t1k = 5; t1l = 6; t1c = 7; t1u = 8; t1i = (t1j *= t1k); printf("%d %d %d %ld %d %u\n", t1i, t1j, t1k, t1l, t1c, t1u); return 0; }
int t2i, t2j, t2k; long t2l; char t2c; unsigned t2u; struct { int t2f : 5; unsigned t2h : 7; } t2s;
t2main() { t2i = 3; t2j = 4; t2k = 5; t2l = 6; t2c = 7; t2u = 8; t2i = (t2j *= t2l); printf("%d %d %d %ld %d %u\n", t2i, t2j, t2k, t2l, t2c, t2u); return 0; }
int t3i, t3j, t3k; long t3l; char t3c; unsigned t3u; struct { int t3f : 5; unsigned t3h : 7; } t3s;
t3main() { t3i = 3; t3j = 4; t3k = 5; t3l = 6; t3c = 7; t3u = 8; t3l = (t3j *= t3k); printf("%d %d %d %ld %d %u\n", t3i, t3j, t3k, t3l, t3c, t3u); return 0; }
int t4i, t4j, t4k; long t4l; char t4c; unsigned t4u; struct { int t4f : 5; unsigned t4h : 7; } t4s;
t4main() { t4i = 3; t4j = 4; t4k = 5; t4l = 6; t4c = 7; t4u = 8; t4c = (t4j *= t4k); printf("%d %d %d %ld %d %u\n", t4i, t4j, t4k, t4l, t4c, t4u); return 0; }
int t5i, t5j, t5k; long t5l; char t5c; unsigned t5u; struct { int t5f : 5; unsigned t5h : 7; } t5s;
t5main() { t5i = 3; t5j = 4; t5k = 5; t5l = 6; t5c = 7; t5u = 8; t5j = (t5c *= t5k); printf("%d %d %d %ld %d %u\n", t5i, t5j, t5k, t5l, t5c, t5u); return 0; }
int t6i, t6j, t6k; long t6l; char t6c; unsigned t6u; struct { int t6f : 5; unsigned t6h : 7; } t6s;
t6main() { t6i = 3; t6j = 4; t6k = 5; t6l = 6; t6c = 7; t6u = 8; t6i = t6j = t6k *= 3; printf("%d %d %d %ld %d %u\n", t6i, t6j, t6k, t6l, t6c, t6u); return 0; }
int t7i, t7j, t7k; long t7l; char t7c; unsigned t7u; struct { int t7f : 5; unsigned t7h : 7; } t7s;
t7main() { t7i = 3; t7j = 4; t7k = 5; t7l = 6; t7c = 7; t7u = 8; t7l = t7j * t7k; printf("%d %d %d %ld %d %u\n", t7i, t7j, t7k, t7l, t7c, t7u); return 0; }
int t8i, t8j, t8k; long t8l; char t8c; unsigned t8u; struct { int t8f : 5; unsigned t8h : 7; } t8s;
t8main() { t8i = 3; t8j = 4; t8k = 5; t8l = 6; t8c = 7; t8u = 8; t8l *= t8j; printf("%d %d %d %ld %d %u\n", t8i, t8j, t8k, t8l, t8c, t8u); return 0; }
int t9i, t9j, t9k; long t9l; char t9c; unsigned t9u; struct { int t9f : 5; unsigned t9h : 7; } t9s;
t9main() { t9i = 3; t9j = 4; t9k = 5; t9l = 6; t9c = 7; t9u = 8; t9i *= t9l; printf("%d %d %d %ld %d %u\n", t9i, t9j, t9k, t9l, t9c, t9u); return 0; }
unsigned char t10t[8]; char t10d[8];
t10f(t10n) { register unsigned char t10u; unsigned char t10v; char t10w; int t10i; t10v = t10n; t10w = t10n; for (t10i = 0; t10i < 8; t10i++) { t10t[t10i] = t10v; t10v += 3; t10w ^= t10v; t10d[t10i] = t10w | t10v; } return t10v + t10w; }
t10main() { int t10k; printf("%d", t10f(250)); for (t10k = 0; t10k < 8; t10k++) printf(" %d %d", t10t[t10k], t10d[t10k]); printf("\n"); return 0; }
char t11s[] = "hello world";
t11g(t11p) register char *t11p; { char t11c, t11l; int t11n; t11l = 0; t11n = 0; while (t11c = *t11p++) { if (t11c == t11l) t11n += t11c; t11l = t11c; t11n += t11l & 3; } return t11n; }
unsigned char t11x[4]; t11h(t11p, t11q) unsigned char *t11p, *t11q; { int t11i; unsigned char t11a, t11b; t11a = *t11p; t11b = *t11q; for (t11i = 0; t11i < 4; t11i++) { t11x[t11i] = t11a ^ t11b; t11a = t11b; t11b += t11i; } return t11a - t11b; }
t11main() { unsigned char t11m, t11n; t11m = 200; t11n = 100; printf("%d ", t11g(t11s)); printf("%d ", t11h(&t11m, &t11n)); printf("%d %d %d %d\n", t11x[0], t11x[1], t11x[2], t11x[3]); return 0; }
char t12s[] = "abcb";
t12g(t12p) char *t12p; { char t12c; int t12n; t12n = 0; while (t12c = *t12p++) t12n += t12c; return t12n; }
t12main() { printf("%d\n", t12g(t12s)); return 0; }
char t13s[] = "abcb";
t13g(t13p) char *t13p; { char t13c, t13l; int t13n; t13l = 0; t13n = 0; while (t13c = *t13p++) { if (t13c == t13l) t13n += t13c; t13l = t13c; } return t13n; }
t13main() { printf("%d\n", t13g(t13s)); return 0; }
char t14s[] = "abcb";
t14g(t14p) char *t14p; { char t14c, t14l; int t14n; t14l = 0; t14n = 0; while (t14c = *t14p++) { t14l = t14c; t14n += t14l & 3; } return t14n; }
t14main() { printf("%d\n", t14g(t14s)); return 0; }
char t15s[] = "abcb";
t15g(t15p) char *t15p; { char t15c; int t15n; t15n = 0; while (t15c = *t15p++) { t15n += t15c & 3; } return t15n; }
t15main() { printf("%d\n", t15g(t15s)); return 0; }
int t16s[] = {5, 6, 7, 0};
t16g(t16p) int *t16p; { int t16c; int t16n; t16n = 0; while (t16c = *t16p++) { t16n += t16c & 3; } return t16n; }
t16main() { printf("%d\n", t16g(t16s)); return 0; }
char t17s[] = "abcb";
t17g(t17p) char *t17p; { char t17c; int t17n; t17n = 0; for (; *t17p; t17p++) { t17c = *t17p; t17n += t17c; } return t17n; }
t17main() { printf("%d\n", t17g(t17s)); return 0; }
char t18s[] = "abcb";
t18g(t18p) char *t18p; { char t18c; int t18n, t18i; t18n = 0; for (t18i = 0; t18i < 4; t18i++) { t18c = t18p[t18i]; t18n += t18c; } return t18n; }
t18main() { printf("%d\n", t18g(t18s)); return 0; }
char t19s[] = "abbc";
t19g(t19p) register char *t19p; { char t19c, t19l; int t19n; t19l = 0; t19n = 0; while (t19c = *t19p++) { if (t19c == t19l) t19n += t19c; t19l = t19c; t19n += t19l & 3; } return t19n; }
t19main() { printf("%d\n", t19g(t19s)); return 0; }
char t20s[] = "abbc";
t20g(t20p) char *t20p; { char t20c, t20l; int t20n; t20l = 0; t20n = 0; while (t20c = *t20p++) { if (t20c == t20l) t20n += t20c; t20l = t20c; t20n += t20l & 3; } return t20n; }
t20main() { printf("%d\n", t20g(t20s)); return 0; }
char t21s[] = "abbc";
t21g(t21p) char *t21p; { char t21c, t21l; int t21n; t21l = 0; t21n = 0; while (t21c = *t21p++) { if (t21c == t21l) t21n += 5; t21l = t21c; t21n += 1; } return t21n; }
t21main() { printf("%d\n", t21g(t21s)); return 0; }
int t22s[] = {5, 6, 6, 0};
t22g(t22p) int *t22p; { int t22c, t22l; int t22n; t22l = 0; t22n = 0; while (t22c = *t22p++) { if (t22c == t22l) t22n += 5; t22l = t22c; t22n += 1; } return t22n; }
t22main() { printf("%d\n", t22g(t22s)); return 0; }
char t23s[] = "abbc";
t23g(t23p) char *t23p; { char t23c; int t23n; t23n = 0; while (t23c = *t23p++) { if (t23c == 'b') t23n += 5; t23n += 1; } return t23n; }
t23main() { printf("%d\n", t23g(t23s)); return 0; }
int t24s[] = {5, 6, 6, 0};
t24g(t24p) int *t24p; { int t24c; int t24n; t24n = 0; while (t24c = *t24p++) { if (t24c == 6) t24n += 5; t24n += 1; } return t24n; }
t24main() { printf("%d\n", t24g(t24s)); return 0; }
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
	return 0;
}
