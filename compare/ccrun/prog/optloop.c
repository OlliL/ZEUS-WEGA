/* gopt -4 did not end: a ring in the list of the free induction nodes; generated loops (issue #818) */
struct tt { int m; char q; int n; } t, st[4]; int g, a[8]; static int s; long l; char c = 5;
h(v) { g += v & 7; a[1]++; return s ^ v; }
f0(n, c) char c; { int x, y, z, i, j, k; int *p; x = n; y = 1; z = 2; p = a; i = j = k = 0;
	s = (((s / 3) & 63) << 2);
	*p = y;
	a[(6 + 1) & 7] = (((y ^ y) & 63) << 3);
	x -= ((x / 9) - (z - y));
	for (i = 0; i < 5; i++) { for (j = 1; j < 8; j += 2) { for (k = 0; k < 5; k++) { if ((t.m % 4) > 0) continue; } } z = ((g + t.m) & (g ^ y)); for (j = 3; j >= 0; j--) { if (t.n != (j & y)) { p = &a[(i) & 3]; } x = ((t.m / 9) + y); z = (t.m / 3); } g ^= ((g % 3) & ((a[(i) & 7] & 63) << 1)); }
	return x + y * 3 + z * 5 + *p; }
f1(n, c) char c; { int x, y, z, i, j, k; int *p; x = n; y = 1; z = 2; p = a; i = j = k = 0;
	for (i = 1; i < 6; i += 2) { x = ((z % 3) - y); }
	z = s;
	if ((2 * s) != (g + y)) { for (i = 1; i >= 0; i--) { for (j = 1; j < 0; j += 3) { if (s > 27) continue; if ((t.n / 6) > 28) continue; a[(j) & 7] = (((y & 63) << 3) / 3); p = &a[(i) & 3]; } g -= ((a[(i) & 7] % 4) - (t.n * i)); for (j = 0; j < 1; j++) { a[(i * 4) & 7] = ((s % 4) / 7); } l += l & 15; } z ^= ((g - 6) - t.m); }
	z += (t.n ^ s);
	for (i = 0; i < 1; i++) { z = (((s ^ y) & 63) << 3); for (j = 1; j < 6; j += 3) { p = &a[(i) & 3]; for (k = 5; k >= 0; k--) { x = ((i / 5) + (a[(j + 1) & 7] * y)); st[(k) & 3] = t; if (g > 12) break; if ((a[(i * 5) & 7] % 5) > 28) break; } } g = (a[(i * 4) & 7] / 7); }
	return x + y * 3 + z * 5 + *p; }
main() { int i, r; g = 7; s = 9; for (i = 0; i < 8; i++) a[i] = i * 5 + 1; t.m = 3; t.n = 4; for (i = 0; i < 3; i++) { r = f0(i, 3); printf("%d ", r); r = f1(i + 2, 6); printf("%d %d %d %ld %d %d %d\n", r, g, s, l, t.m, t.n, st[2].m); } for (i = 0; i < 8; i++) printf("%d ", a[i]); return 0; }
