/* ccrun: floating point: comparison, conditions, constants, registers. Every test is a program of its own (its names begin with tN), called by main() */

double t1a = 1, t1b = 2, t1c = 1;
t1f(t1x, t1y) double t1x, t1y; { int t1r; t1r = 0; if (t1x < t1y) t1r |= 1; if (t1x <= t1y) t1r |= 2; if (t1x > t1y) t1r |= 4; if (t1x >= t1y) t1r |= 8; if (t1x == t1y) t1r |= 16; if (t1x != t1y) t1r |= 32; return t1r; }
t1g(t1x, t1y) double t1x, t1y; { return (t1x < t1y) + 2 * (t1x <= t1y) + 4 * (t1x > t1y) + 8 * (t1x >= t1y) + 16 * (t1x == t1y) + 32 * (t1x != t1y); }
t1main() { printf("%d %d %d %d %d %d\n", t1f(t1a, t1b), t1f(t1b, t1a), t1f(t1a, t1c), t1g(t1a, t1b), t1g(t1b, t1a), t1g(t1a, t1c)); return 0; }
t2f(t2a, t2b, t2c) register char *t2a; register int t2b; register long t2c; { register int t2i; register char t2ch; register long t2s; t2s = 0; for (t2i = 0; t2i < t2b; t2i++) { t2ch = t2a[t2i]; t2s += t2ch * t2c; } return t2s; }
t2main() { printf("%d\n", t2f("hello", 5, 3L)); return 0; }
t3f(t3n) register t3n; { if (t3n < 2) return t3n; return t3f(t3n - 1) + t3f(t3n - 2); }
t3main() { printf("%d\n", t3f(12)); return 0; }
t4f(t4a, t4b, t4c, t4d, t4e, t4g, t4h) register t4a, t4b, t4c, t4d, t4e, t4g, t4h; { register t4i, t4j, t4k, t4l, t4m; t4i = t4a + t4b; t4j = t4c + t4d; t4k = t4e + t4g; t4l = t4h + t4i; t4m = t4j * t4k; while (t4l-- > 0) t4m += t4i ^ t4j; return t4a + t4b * t4c - t4d + t4e * t4g + t4h + t4i + t4j + t4k + t4l + t4m; }
t4main() { printf("%d\n", t4f(1, 2, 3, 4, 5, 6, 7)); return 0; }
struct t5s { int t5a; struct t5s *t5n; } t5t[4];
t5f(t5p) register struct t5s *t5p; { register t5x; for (t5x = 0; t5p; t5p = t5p->t5n) t5x = t5x * 3 + t5p->t5a; return t5x; }
t5main() { register t5i; for (t5i = 0; t5i < 3; t5i++) { t5t[t5i].t5a = t5i + 1; t5t[t5i].t5n = &t5t[t5i + 1]; } t5t[3].t5a = 9; printf("%d\n", t5f(t5t)); return 0; }
t6f(t6s, t6t) register char *t6s, *t6t; { while (*t6t++ = *t6s++); }
t6main() { char t6b[20]; register char *t6p;
t6f("copy me", t6b); for (t6p = t6b; *t6p; t6p++) if (*t6p == ' ') *t6p = '_'; printf("%s\n", t6b); return 0; }
t7f(t7u) register unsigned t7u; { register unsigned char t7c; t7c = t7u; t7c += 10; return t7c + (t7u >> 4); }
t7main() { printf("%d\n", t7f(0xfff8)); return 0; }
double t8d;
t8f() { int t8r; t8r = 0; if (0. || t8d) t8r |= 1; if (2.) t8r |= 2; if (0. && t8d) t8r |= 4; if (!0.) t8r |= 8; if (2. && t8d) t8r |= 16; t8r |= (0. || t8d) << 5; return t8r; }
t8main() { printf("%d ", t8f()); t8d = 1; printf("%d\n", t8f()); return 0; }
float t9a = 1; double t9b;
t9f(t9x) double t9x; { int t9r; t9r = t9a && t9x; t9r = t9r * 2 + (t9x || t9b); t9r = t9r * 2 + (!t9b && !t9x); t9r = t9r * 2 + (t9a ? 1 : 0); return t9r * 2 + (t9x != 0 && t9x != 1); }
t9main() { printf("%d ", t9f(0.)); printf("%d ", t9f(1.)); printf("%d\n", t9f(2.5)); return 0; }
double t10a; float t10g(t10x) float t10x; { while (t10x) { if (t10x < 2 && t10a == 0) return t10x; t10x -= 1; } return -t10x; }
t10main() { printf("%d ", (int)(10 * t10g(3.))); t10a = 1; printf("%d\n", (int)t10g(3.)); return 0; }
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
	return 0;
}
