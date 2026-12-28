/* ccrun: loops: induction variables, values kept over a loop, jumps into a loop, code nothing reaches. Every test is a program of its own (its names begin with tN), called by main() */

struct t1s { int t1g; int t1f : 5; unsigned t1h : 7; } t1b[4]; int t1a[4]; char t1c[4]; long t1l[4];
t1main() { int t1k; for (t1k = 0; t1k < 4; t1k++) { t1b[t1k].t1f = 3; t1b[t1k].t1h = 9; } printf("%d %d\n", t1b[1].t1f, t1b[1].t1h); return 0; }
struct t2s { int t2g; int t2f : 5; unsigned t2h : 7; } t2b[4]; int t2a[4]; char t2c[4]; long t2l[4];
t2main() { int t2k; for (t2k = 0; t2k < 4; t2k++) { t2b[t2k].t2f = 3; t2b[t2k].t2h = 9; }
t2f(); printf("%d %d\n", t2b[1].t2f, t2b[1].t2h); return 0; }
t2f() { ; }
struct t3s { int t3g; int t3f : 5; unsigned t3h : 7; } t3b[4]; int t3a[4]; char t3c[4]; long t3l[4];
t3main() { int t3k; for (t3k = 0; t3k < 4; t3k++) { t3b[t3k].t3f = 3; }
t3f(); printf("%d\n", t3b[1].t3f); return 0; }
t3f() { ; }
struct t4s { int t4g; int t4f : 5; unsigned t4h : 7; } t4b[4]; int t4a[4]; char t4c[4]; long t4l[4];
t4f(t4i) { t4a[t4i - 2] += t4i; }
t4main() { int t4k; for (t4k = 0; t4k < 4; t4k++) { t4b[t4k].t4f = 3; } printf("%d\n", t4b[1].t4f); return 0; }
struct t5s { int t5g; int t5f : 5; unsigned t5h : 7; } t5b[4]; int t5a[4]; char t5c[4]; long t5l[4];
t5main() { int t5k; for (t5k = 0; t5k < 4; t5k++) { t5b[t5k].t5g = 3; }
t5f(); printf("%d\n", t5b[1].t5g); return 0; }
t5f() { ; }
struct t6s { int t6g; int t6f : 5; unsigned t6h : 7; } t6b[4]; int t6a[4]; char t6c[4]; long t6l[4];
t6main() { int t6k; for (t6k = 0; t6k < 4; t6k++) { t6a[t6k] = 3; }
t6f(); printf("%d\n", t6a[1]); return 0; }
t6f() { ; }
int t7a[5];
t7main() { int t7i; for (t7i = 0; t7i < 4; t7i++) { t7a[t7i] = t7i + 1; } printf("%d %d %d\n", t7a[0], t7a[1], t7a[3]); return 0; }
int t8a[5], *t8b[5];
t8main() { int t8i; for (t8i = 0; t8i < 4; t8i++) { t8b[t8i] = &t8a[t8i + 1]; } printf("%d %d %d\n", t8b[0] - t8a, t8b[1] - t8a, t8b[3] - t8a); return 0; }
int t9a[5], t9b[5];
t9main() { int t9i; for (t9i = 0; t9i < 4; t9i++) { t9a[t9i] = t9i + 1; t9b[t9i + 1] = t9i * 3; } printf("%d %d %d %d %d\n", t9a[0], t9a[1], t9a[3], t9b[1], t9b[4]); return 0; }
struct t10s { int t10a; int t10n; } t10t[4];
t10main() { int t10i; for (t10i = 0; t10i < 3; t10i++) { t10t[t10i].t10a = t10i + 1; t10t[t10i].t10n = 7; } printf("%d %d %d\n", t10t[0].t10a, t10t[1].t10a, t10t[2].t10a); return 0; }
struct t11s { int t11a; int t11n; } t11t[4];
t11main() { int t11i; for (t11i = 0; t11i < 3; t11i++) { t11t[t11i].t11a = 5; t11t[t11i].t11n = t11t[t11i + 1].t11a + 1; } printf("%d %d %d\n", t11t[0].t11a, t11t[1].t11n, t11t[2].t11a); return 0; }
int t12a[9];
t12main() { int t12i, t12j; for (t12i = 0; t12i < 3; t12i++) for (t12j = 0; t12j < 3; t12j++) t12a[t12i * 3 + t12j] = t12i - t12j; printf("%d %d %d %d\n", t12a[0], t12a[1], t12a[3], t12a[8]); return 0; }
long t13a[5];
t13main() { int t13i; long t13l; t13l = 0; for (t13i = 4; t13i >= 0; t13i--) { t13a[t13i] = t13l; t13l += t13i * 2 + 1; } printf("%ld %ld %ld\n", t13a[0], t13a[1], t13a[4]); return 0; }
int t14a[20];
t14main() { int t14i; for (t14i = 0; t14i < 18; t14i += 2) { t14a[t14i] = t14i; t14a[t14i + 1] = t14a[t14i] + 1; } printf("%d %d %d\n", t14a[2], t14a[17], t14a[18]); return 0; }
int t15a[20];
t15main() { int t15i, t15s; t15s = 0; for (t15i = 0; t15i < 20; t15i++) t15a[t15i] = t15i ^ 5; for (t15i = 19; t15i > 0; t15i--) t15s += t15a[t15i] * t15i; printf("%d\n", t15s); return 0; }
char t16b[30], t16c[30];
t16main() { int t16i, t16n; t16n = 29; for (t16i = 0; t16i < t16n; t16i++) t16b[t16i] = 'a' + t16i % 26; for (t16i = 0; t16i < t16n; t16i++) t16c[t16n - 1 - t16i] = t16b[t16i]; printf("%s\n", t16c); return 0; }
int t17a[12];
t17main() { int t17i, t17j, t17t; for (t17i = 0; t17i < 12; t17i++) t17a[t17i] = (t17i * 7) % 12; for (t17i = 0; t17i < 11; t17i++) for (t17j = t17i + 1; t17j < 12; t17j++) if (t17a[t17i] > t17a[t17j]) { t17t = t17a[t17i]; t17a[t17i] = t17a[t17j]; t17a[t17j] = t17t; } for (t17i = 0; t17i < 12; t17i++) printf("%d ", t17a[t17i]); printf("\n"); return 0; }
long t18f(t18n) { long t18s; int t18i; t18s = 1; for (t18i = 1; t18i <= t18n; t18i++) t18s *= t18i; return t18s; }
t18main() { printf("%ld %ld\n", t18f(5), t18f(12)); return 0; }
struct t19t { char t19n[6]; long t19v; } t19t[5];
t19main() { int t19i, t19k; long t19s; for (t19i = 0; t19i < 5; t19i++) { t19t[t19i].t19v = t19i * 100L; for (t19k = 0; t19k < 5; t19k++) t19t[t19i].t19n[t19k] = 'a' + t19i + t19k; } t19s = 0; for (t19i = 4; t19i >= 0; t19i -= 2) t19s += t19t[t19i].t19v; printf("%ld %s %s\n", t19s, t19t[0].t19n, t19t[4].t19n); return 0; }
int t20a[8];
t20g(t20x) { return t20x + 1; }
t20main() { int t20i; for (t20i = 0; t20i < 8; t20i++) { t20a[t20i] = t20g(t20i); if (t20a[t20i] == 5) continue; if (t20i == 6) break; t20a[t20i] += t20i; } for (t20i = 0; t20i < 8; t20i++) printf("%d ", t20a[t20i]); printf("\n"); return 0; }
int t21a[8];
t21main() { int t21i, t21j; t21i = 0; do { t21j = t21i; t21i = t21i + 3; t21a[t21j & 7] = t21i; } while (t21i < 24); for (t21i = 0; t21i < 8; t21i++) printf("%d ", t21a[t21i]); printf("\n"); return 0; }
int t22a[6], *t22p;
t22main() { int t22i; t22p = t22a; for (t22i = 0; t22i < 6; t22i++) *t22p++ = t22i * t22i; t22i = 0; while (--t22p >= t22a) t22i = t22i * 2 + *t22p; printf("%d\n", t22i); return 0; }
unsigned t23u[6];
t23main() { unsigned t23i; for (t23i = 0; t23i < 6; t23i++) t23u[t23i] = t23i * 12000; printf("%u %u %u\n", t23u[0], t23u[4], t23u[5]); return 0; }
t24main() { int t24i, t24n; float t24f; double t24d; t24d = 0; for (t24i = 0, t24f = 0.5; t24i < 10; t24i++) { t24d += t24f * t24i; t24f += 1; } t24n = t24d; printf("%d\n", t24n); return 0; }
int t25m[3][3] = {1, 2, 3, 4, 5, 6, 7, 8, 9}, t25r[3][3];
t25main() { int t25i, t25j, t25k; for (t25i = 0; t25i < 3; t25i++) for (t25j = 0; t25j < 3; t25j++) { t25r[t25i][t25j] = 0; for (t25k = 0; t25k < 3; t25k++) t25r[t25i][t25j] += t25m[t25i][t25k] * t25m[t25k][t25j]; } printf("%d %d %d\n", t25r[0][0], t25r[1][2], t25r[2][1]); return 0; }
t26f(t26x) { return t26x + 1; t26x = 3; while (t26x) t26x--; return 7; }
t26g(t26x) { for (;;) { if (t26x > 5) return t26x; t26x++; } t26x = 9;
t26f(t26x); return t26x; }
t26main() { printf("%d %d\n", t26f(4), t26g(1)); return 0; }
t27g(t27x) { goto t27a; t27b: t27x = t27x * 2; return t27x; t27c: t27x = 100; goto t27b; t27a: t27x += 3; if (t27x > 5) goto t27b; return t27x; }
t27main() { printf("%d %d\n", t27g(1), t27g(9)); return 0; }
double t28a[4]; double t28s(t28n) { int t28i; double t28t; t28t = 0; for (t28i = 0; t28i < t28n; t28i++) { t28a[t28i] = t28i; if (t28a[t28i] >= 2.) t28t += t28a[t28i] * 2.5; else t28t -= 1.; } return t28t; }
t28main() { printf("%d\n", (int)(t28s(4) * 10)); return 0; }
struct t29v { char *t29s; }; char t29b[9]; struct t29v t29x; struct t29v *t29vp() { t29x.t29s = t29b; return &t29x; } t29s(t29c) char t29c; { struct t29v *t29q; char *t29p; t29q = t29vp(1); for (t29p = t29q->t29s; *t29p; t29p++) if (*t29p == t29c) return; *t29p = t29c; }
t29main() { t29s('a'); t29s('b'); t29s('a'); t29s('c'); t29s('b'); printf("%s\n", t29b); return 0; }
struct t30s { int t30a; long t30b; char t30c; int t30arr[4]; }; struct t30s t30g[3]; long t30h[3];
t30f(t30c, t30m, t30e) char t30c; long t30m; int t30e; { long t30n; t30n = 7; if (t30e) { t30n %= t30g[t30c].t30b; t30n *= t30g[t30e].t30b; t30m /= t30h[t30c]; return t30m + t30n * t30g[t30c].t30b % t30h[t30e]; } return t30n; }
t30main() { t30g[1].t30b = 5; t30g[2].t30b = 100003L; t30h[1] = 3; t30h[2] = 1000; printf("%d %d\n", t30f(1, 100L, 2), t30f(2, 9000L, 1)); return 0; }
struct t31s { int t31a; unsigned t31u; long t31l; char t31c; double t31d; int t31arr[4]; }; struct t31s t31g[3]; int t31fa(t31p, t31d) int *t31p; { if (*t31p /= t31d) return *t31p; return 99; } int t31fb(t31p, t31d) int *t31p; { return (*t31p *= t31d) + t31d; } int t31fc(t31p, t31d) int *t31p; { return (*t31p %= t31d) * 10; } int t31fd(t31p, t31d) int *t31p; { int t31r; t31r = (*t31p <<= t31d) + 1; return t31r - (*t31p >>= 1); } long t31fe(t31p, t31d) long *t31p; { return (*t31p /= t31d) + (*t31p *= 3); } unsigned t31ff(t31p, t31d) unsigned *t31p; { return (*t31p /= t31d) + (*t31p %= 7); } int t31fg(t31i) { return (t31g[t31i].t31arr[t31i] *= t31i + 1) + (t31g[t31i].t31a /= t31i) + (int) (t31g[t31i].t31l %= 1000); } double t31fh(t31p) double *t31p; { return (*t31p /= 4) + (*t31p *= 3); } int t31fi(t31p, t31i) char *t31p; { return (*t31p /= t31i) + (*t31p *= t31i) + (*t31p ^= 5); } int t31fj(t31p, t31i) int *t31p; { *t31p /= t31i; *t31p %= 100; *t31p <<= 2; return *t31p |= t31i; }
int t31pi(t31x, t31v) { printf("%d,%d ", t31x, t31v); }
t31main() { int t31i; long t31l; unsigned t31u; double t31d; char t31c; int t31r; t31i = 100; t31r = t31fa(&t31i, 7); t31pi(t31r, t31i); t31r = t31fb(&t31i, 3); t31pi(t31r, t31i); t31r = t31fc(&t31i, 10); t31pi(t31r, t31i); t31i = 9; t31r = t31fd(&t31i, 2); t31pi(t31r, t31i); t31i = 3; t31r = t31fa(&t31i, 7); t31pi(t31r, t31i); t31l = 1000000L; t31r = t31fe(&t31l, 7) % 10000; t31pi(t31r, 0); printf("%ld ", t31l); t31u = 60000; t31r = t31ff(&t31u, 7); t31pi(t31r, 0); printf("%u\n", t31u);
t31g[2].t31arr[2] = 11; t31g[2].t31a = 9; t31g[2].t31l = 123456L; t31r = t31fg(2); t31pi(t31r, t31g[2].t31arr[2]); t31pi(t31g[2].t31a, (int) t31g[2].t31l); t31d = 10; t31r = t31fh(&t31d) * 10; t31pi(t31r, 0); t31c = 77; t31r = t31fi(&t31c, 4); t31pi(t31r, t31c); t31i = 12345; t31r = t31fj(&t31i, 3); t31pi(t31r, t31i); printf("\n"); return 0; }
t32main() { long t32l; int t32i; t32l = 3; t32i = 4; printf("%d %d %d %d ", 2L > 1L, 7, !5L, 8); printf("%d %d ", sizeof(2L > 1L) == sizeof(int), sizeof(!5L) == sizeof(int)); printf("%d %d ", 1L == 1L, 9); t32i += -(2L != 0); printf("%d ", t32i); t32l = (2L > 1L) + 40000; printf("%ld ", t32l); printf("%d %d\n", -2L < 1, (3L && 0) + 5); return 0; }
t33main() { int t33i; t33i = 0; if ((unsigned) -1 > 5) t33i |= 1; if ((unsigned long) -1L > 1L) t33i |= 2; if (0xffffffffL > (unsigned long) 1) t33i |= 4; if ((unsigned long) 0x80000000L >= (unsigned long) 1) t33i |= 8; if (60000 > (unsigned) 5) t33i |= 16; if ((unsigned) 5 < -1) t33i |= 32; if ((unsigned long) 5 <= (unsigned long) -5L) t33i |= 64; if ((unsigned) 3 == 65539L) t33i |= 128; if ((unsigned long) -1L % 16 == 15) t33i |= 4096; if ((unsigned) -7 % 10 == 9) t33i |= 8192; printf("%x %u\n", t33i, (unsigned) 40000 / 7 * 3); return 0; }
t34g(t34l, t34i) long t34l; int t34i; { printf("%ld,%d ", t34l, t34i); }
t34main() { t34g(4312L + 3, 1);
t34g(3 + 4312L, 2);
t34g(5 * 70000L, 3);
t34g(5 | 7L, 4);
t34g(7L - 5, 5);
t34g(5 - 7L, 6);
t34g(100000L / 7, 7);
t34g(1000000L % 7, 8);
t34g(3L << 20, 9);
t34g(-(5L), 10);
t34g(~5L, 11);
t34g(70000L ^ 1, 12); printf("%d\n", sizeof(5 + 7L) == sizeof(long)); return 0; }
int t35gc, t35gi, t35g, *t35ip; char t35ch;
t35f(t35n, t35k) { int t35j; for (; t35k; t35k--) { t35gc--; *t35ip += 0; t35g += t35gi * t35n; } }
t35h(t35n, t35k) { for (; t35k; t35k--) { t35ch--; *t35ip += 0; t35g += t35gi * t35n; } }
t35main() { int t35z; t35ip = &t35z; t35z = 0; t35gc = 10; t35gi = 3; t35g = 0;
t35f(5, 4); printf("%d %d ", t35g, t35gc); t35ch = 9; t35g = 0; t35h(7, 3); printf("%d %d\n", t35g, t35ch); return 0; }
int t36gc, t36gi, t36g, *t36ip; char t36ch; long t36gl; struct t36s { int t36a; } t36sa[40], *t36y;
t36f(t36n, t36k) { int t36j; for (; t36k; t36k--) { t36gc = t36gi + 1; t36g += t36gc * 6; *t36ip = t36k; } }
t36h(t36n, t36k) { int t36i; for (; t36k; t36k--) { t36gc = t36gi - 1; t36gi = t36gc + 3; t36g += t36gi * t36n; } }
t36t(t36n, t36k) { int t36j; for (t36j = 0; t36k; t36k -= t36n) { t36gc--; for (; t36j < t36gi; t36j++) t36y[3 * t36j].t36a += t36gi * t36n; } }
t36main() { int t36z; t36ip = &t36z; t36gi = 3; t36g = 0;
t36f(5, 4); printf("%d %d ", t36g, t36gc); t36g = 0; t36h(7, 3); printf("%d %d %d\n", t36g, t36gi, t36gc); t36y = t36sa; t36gi = 10; t36gc = 9; t36t(2, 6); printf("%d %d %d\n", t36sa[3].t36a, t36sa[27].t36a, t36gc); return 0; }
int t37a[5], t37b[5], t37si; long t37gl; struct t37b { unsigned t37f1:3, t37f2:5; } t37gb, t37gss; int t37gm[4][5];
t37f(t37j, t37k) { return (t37a[t37j] & t37k) + (t37si &= ((t37j & 1) != 0)); }
t37g(t37j, t37k) { return (t37a[t37j] & t37k) + (t37b[t37j] |= (t37k << 1)) + (t37si ^= (t37j + t37k)); }
t37h(t37j) { t37gl = 100003L; t37a[(((t37j + 1L) % 7) ? t37b[1] : t37f(1, 2))] = 5; t37b[t37f(t37j, 1)] = (t37gl %= (long) (t37j + 9)); return t37a[t37b[1]] * 100 + (int) t37gl; }
t37main() { int t37z[3], t37j; t37j = 1; t37a[1] = 7; t37a[2] = 12; t37si = 3; printf("%d ", t37f(1, 6)); printf("%d ", t37g(2, 5)); printf("%d ", t37h(2)); t37z[1] = 90; t37gss.t37f2 = 2; t37gb.t37f1 = 1; t37si = 5;
t37gm[(t37gss.t37f2 * (t37gb.t37f1 |= 0))][t37j] = (-85 & t37z[1]) + (t37si &= ((t37j & 1) != 0)); printf("%d %d\n", t37gm[2][1], t37si); return 0; }
int t38gm[4][10], t38g, *t38ip;
t38f(t38i, t38j, t38k) { for (; t38k; t38k--) { t38g += t38gm[t38i * 2][t38j]; *t38ip += 1; } }
t38h(t38i, t38j, t38k) { for (; t38k; t38k--) { t38gm[t38i * 2][2] += t38j; t38gm[t38i * 2][3] = t38k; } }
t38main() { int t38z, t38i; t38ip = &t38z; t38z = 0; for (t38i = 0; t38i < 40; t38i++) t38gm[0][t38i] = t38i;
t38f(1, 3, 2); printf("%d ", t38g); t38h(1, 5, 3); printf("%d %d %d\n", t38gm[2][2], t38gm[2][3], t38z); return 0; }
int t40gm[9][10], t40ga[10], t40g, t40sa[10], t40x[60]; char t40ca[60];
t40h(t40j, t40k) { register int t40i; for (t40i = 0; t40i < 3; t40i++) { if (t40gm[t40i][t40j] == 0) t40g++; t40x[t40i * 5 + t40k] = t40i; t40gm[t40i * 2][2] *= 3; } }
t40f(t40n) { int t40i, t40s; t40s = 0; for (t40i = 1; t40i < t40n; t40i++) t40s += t40gm[t40i * 2][t40i * 3] + t40x[(t40i * 4) * 3]; return t40s; }
t40main() { int t40i; for (t40i = 0; t40i < 90; t40i++) t40gm[0][t40i] = t40i; for (t40i = 0; t40i < 60; t40i++) t40x[t40i] = t40i; t40h(1, 5); for (t40i = 0; t40i < 90; t40i++) if (t40gm[0][t40i] != t40i) printf("%d=%d ", t40i, t40gm[0][t40i]); printf("%d %d\n", t40g, t40f(4)); return 0; }
int t41gm[9][10], t41g, t41gi, t41gc, t41x[60], *t41ip;
t41h(t41j, t41k) { int t41i; for (t41i = 0; t41i < 4; t41i++) { if (t41gm[t41i][t41j] == 0) t41g++; t41g += t41x[t41i * 5 + t41k]; t41g += t41gm[t41i * 2][2]; } }
t41f(t41n, t41k) { int t41j; for (t41j = 0; t41j < t41k; t41j++) { t41gc--; t41g += t41gi * t41n; *t41ip = t41j; } }
t41e(t41k) { int t41j; for (t41j = 0; t41j < t41k; t41j++) { t41gc = t41gi + 2; t41g += t41gc * 6; t41gi = t41gc + 1; *t41ip = t41j; } }
t41main() { int t41i, t41z; t41ip = &t41z; for (t41i = 0; t41i < 90; t41i++) t41gm[0][t41i] = t41i; for (t41i = 0; t41i < 60; t41i++) t41x[t41i] = t41i; t41h(1, 5); printf("%d ", t41g); t41g = 0; t41gi = 3; t41gc = 50;
t41f(7, 4); printf("%d %d ", t41g, t41gc); t41g = 0; t41e(5); printf("%d %d %d\n", t41g, t41gc, t41gi); return 0; }
struct t42s { int t42a; } t42sa[60], *t42y; int t42gi; char t42gc; int t42sta[60];
t42t(t42u, t42n, t42p) { int t42j, t42k; t42k = 0; for (t42j = 0; t42j <= 12; t42j += 4) { if (t42p < t42gi) { if (t42sta[t42j] > 512) t42k++; t42gc--; for (; t42j < t42gi; t42j++) { t42y[3 * t42j].t42a += t42gi * t42n; } } } return t42k; }
t42main() { int t42i, t42r; t42y = t42sa; t42gi = 6; t42gc = 20; t42sta[0] = 600; t42r = t42t(1, 7, 2); printf("%d %d %d %d %d\n", t42r, t42gc, t42sa[3].t42a, t42sa[15].t42a, t42sa[18].t42a); return 0; }
int t43gi, t43gc, t43g, t43a[30], *t43ip;
t43f(t43n, t43k) { int t43j; for (; t43k > 0; t43k--) { if (t43n < 100) t43gc--; for (t43j = 0; t43j < 3; t43j++) t43a[2 * t43j] += t43gi * t43n; } }
t43h(t43n, t43k) { for (; t43k > 0; t43k--) { t43gc -= 2; t43a[t43k] = t43gi * t43n; } }
t43main() { t43gi = 4; t43gc = 9;
t43f(5, 3); printf("%d %d ", t43a[0], t43a[4]); t43h(3, 5); printf("%d %d %d\n", t43a[5], t43a[1], t43gc); return 0; }
t44f(t44x) { return t44x; while (t44x) t44x--; }
t44main() { printf("%d\n", t44f(4)); return 0; }
t45f(t45x) { int t45i, t45s; t45s = 0; for (t45i = 0; t45i < t45x; t45i++) { t45s += t45i; continue; while (t45s) { t45s--; if (t45s == 3) break; } } return t45s; for (;;) t45s++; }
t45main() { printf("%d\n", t45f(4)); return 0; }
t46f(t46x) { int t46i; t46i = 0; goto t46in; while (t46i < 10) { t46i += t46x; t46in: t46x++; } return t46i; }
t46g(t46x) { switch (t46x) { t46x = 5; while (t46x) t46x--; case 1: return 3; do { t46x++; } while (t46x < 7); case 2: return 4; } return 5; }
t46main() { printf("%d %d %d %d\n", t46f(1), t46g(1), t46g(2), t46g(3)); return 0; }
t47f(t47x) { for (;;) { while (t47x > 3) { t47x -= 2; if (t47x == 5) goto t47out; } t47x += 7; } t47x = 1; while (t47x < 9) { t47out: t47x++; } return t47x; }
t47main() { printf("%d\n", t47f(8)); return 0; }
t48f(t48x) { int t48i, t48s; t48s = 0; for (t48i = 0; t48i < t48x; t48i++) { t48s += t48i; continue; while (t48s) { t48s--; if (t48s == 3) break; } } return t48s; }
t48main() { printf("%d\n", t48f(4)); return 0; }
t49f(t49x) { int t49s; t49s = 0; for (; t49s < t49x; t49s++) ; return t49s; for (;;) t49s++; }
t49main() { printf("%d\n", t49f(4)); return 0; }
t50f(t50x) { int t50i; t50i = 0; goto t50in; while (t50i < 10) { t50i += t50x; t50in: t50x++; } return t50i; }
t50main() { printf("%d\n", t50f(1)); return 0; }
t51f(t51x) { int t51i; t51i = 0; goto t51in; while (t51i < 10) { t51i += 3; t51in: t51x++; } return t51i + t51x; }
t51main() { printf("%d\n", t51f(1)); return 0; }
int t52v[9];
t52f(t52x) { int t52i; t52i = 2; goto t52in; do { t52v[t52i] = t52x; t52i += 2; t52in: t52x++; } while (t52i < 9); return t52i + t52x; }
t52main() { printf("%d ", t52f(1)); printf("%d %d\n", t52v[2], t52v[8]); return 0; }
t53f(t53x) { for (;;) { if (t53x > 9) exit(printf("%d\n", t53x) - 3); t53x++; } }
t53main() { t53f(2); return 7; }
t54f(t54x) { int t54i, t54s; t54s = 0; switch (t54x) { case 1: t54s = 9; case 2: case 3: for (t54i = 0; t54i < t54x; t54i++) t54s += t54i; break; default: while (t54x) { t54x--; t54s++; } } return t54s; }
t54main() { printf("%d %d %d %d\n", t54f(1), t54f(2), t54f(3), t54f(8)); return 0; }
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
	t40main();
	t41main();
	t42main();
	t43main();
	t44main();
	t45main();
	t46main();
	t47main();
	t48main();
	t49main();
	t50main();
	t51main();
	t52main();
	t53main();
	t54main();
	return 0;
}
