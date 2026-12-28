/* random program with ?:, && and || (mkcond.py 3), wrong without -O before issue #557 was mended */
int a[8], b[8], c[8], *pa, *pb, *pc, g1, g2; long lg; struct s { int m; char c; int n; } s1, s2, *ps;
pr(n) { int i; long t; t = 0; for (i = 0; i < 8; i++) t = (t * 3 + a[i] + b[i] * 2 + c[i] * 5) & 0xffffL; printf("%d %ld %d %d %ld %d %d %d\n", n, t, g1, g2, lg, s1.m + s1.n, s2.m + s2.n, (int) (pa == b) + (pb == b) * 2 + (pc == b) * 4); }
f0(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	ps->m = (l2 > pa[7] && pb[g2 & 7] != pc[g1 & 7] && (*pc == g1 || r1 <= 3) ? ((((*pb - g2) & 255) & 3) & 255) : ((((*pc ^ pa[0]) & 255) ^ ((l1 | pc[p1 & 7]) & 255)) & 255));
	lg = p1 < g1 && l1 < *pa ? (long) r1 : lg + 3L;
	r1 = ((pa[g1 & 7] ? pa[4] >= p1 : 2 > 3) ? (!(7 >= r1) ? pc[l1 & 7] : (l1 == *pc ? pc[g1 & 7] : l1)) : (ps->c < g1));
	ps = pc[r1 & 7] >= l1 ? &s1 : &s2;
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f1(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	pb[4] = (*pa >= ps->m ? (*pa > l2 ? (pb[g2 & 7] < *pa) : ps->m) : (((r1 != r1 ? p1 : pc[l1 & 7]) | ((l2 ^ pb[g1 & 7]) & 255)) & 255));
	r1 = (((0 ? pc[4] : (6 > g2 ? 8 : l2)) | pa[l1 & 7]) & 255);
	pa[l2 & 7] = -2;
	pb[7] = ((g1 | ((l1 - ((pb[l1 & 7] - pb[l1 & 7]) & 255)) & 255)) & 255);
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f2(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	pa = l2 == -2 ? c : pc;
	g2 = (pc[l1 & 7] != 3 ? pc[1] : (pc[6] <= *pc ? ((pc[p1 & 7] & r1) & 255) : pb[g2 & 7]));
	pb = 9 > p1 ? a : pc;
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f3(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	if ((pa[g2 & 7] < g1 && pa[g1 & 7] == *pc && ps->n >= g1 || *pc >= ps->m)) r1 = ((((r1 - g2) & 255) - (1 > pb[g1 & 7] ? l2 : 3)) & 255); else pc[r1 & 7] = (pa[l2 & 7] <= pc[l2 & 7] && -1 > *pa);
	ps->n = (((((ps->n >= 6 ? 1 : pb[r1 & 7]) ^ pa[p1 & 7]) & 255) & ((pc[l2 & 7] + ((ps->m & 7) & 255)) & 255)) & 255);
	if ((0 || ((pc[4] != 2 || g1 == l1) ? pc[g1 & 7] == l2 : p1 >= ps->n))) l2 = l1; else pa[g1 & 7] = (pc[l1 & 7] < p1 && 1 == *pb ? (l2 >= pc[p1 & 7]) : (pc[l1 & 7] <= pa[2] ? pc[r1 & 7] : l2));
	pa[1] = (((((pb[g1 & 7] != r1 ? ps->c : l2) & (pa[r1 & 7] == ps->c ? ps->m : pc[2])) & 255) | (!(pa[g2 & 7] > pb[l2 & 7]))) & 255);
	pb = 1 <= pc[l1 & 7] ? c : pb;
	pa[0] = *pa;
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f4(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	pc[g2 & 7] = ((*pc & p1) & 255);
	pa = g1 == pa[l2 & 7] ? c : pa;
	pb = p1 != r1 ? a : pc;
	pb[3] = (((((pa[6] == *pc ? pc[l2 & 7] : pa[p1 & 7]) & (l1 > *pb ? pa[3] : pb[g2 & 7])) & 255) - pc[g1 & 7]) & 255);
	pc[l2 & 7] = *pb;
	l2 = ps->m;
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f5(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	pb[g2 & 7] = pa[r1 & 7];
	pa[p1 & 7] = 4;
	lg = pc[l1 & 7] ? (long) pb[g1 & 7] : lg + (long) g1;
	g1 = (g1 == g1 ? (pb[l2 & 7] > *pb ? ((r1 & l2) & 255) : pb[l2 & 7]) : ps->c);
	r1 = (*pb != pc[l1 & 7] ? (((8 < -3 ? ps->m : p1) + (*pa >= 4 ? 7 : pa[g1 & 7])) & 255) : (pc[p1 & 7] == 7 ? -2 : 0));
	pc = *pc > *pc ? a : pb;
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f6(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	ps->m = ((g1 - ((l2 - ((l2 ^ ps->m) & 255)) & 255)) & 255);
	pc[l2 & 7] = pb[p1 & 7];
	pb[g1 & 7] = (((((r1 != g1 ? pa[l1 & 7] : 8) - ((pc[l2 & 7] ^ 3) & 255)) & 255) & ((((pa[g1 & 7] - g2) & 255) ^ (pa[4] < pb[g2 & 7] ? g1 : 4)) & 255)) & 255);
	pa[p1 & 7] = pc[g2 & 7];
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f7(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	pb[r1 & 7] = 1;
	pb[l1 & 7] = ((r1 + pa[g2 & 7]) & 255);
	ps = 9 < pb[0] ? &s1 : &s2;
	g2 = pb[1];
	l1 = *pb;
	if (g1 <= -1) r1 = l2; else pc[5] = (g1 < pb[p1 & 7] ? ((5 & pb[p1 & 7]) & 255) : *pa);
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f8(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	lg = l1 < r1 ? (long) l1 : lg + 3L;
	l2 = (pc[g1 & 7] > pc[g2 & 7] ? ps->n : ps->n);
	pb[7] = -1;
	if ((g2 == 2 ? pb[1] < g2 && ps->m <= pa[g1 & 7] && (ps->n > 4 ? pa[l2 & 7] != p1 : 7 < pa[g2 & 7]) : (g2 != g2 || l2 != 1 && l1 != pc[g2 & 7]))) g1 = ((((l1 | pc[7]) & 255) + ((4 | pb[r1 & 7]) & 255)) & 255); else pb[3] = ((ps->c - (2 > *pa ? 3 : r1)) & 255);
	pa[5] = ((pb[r1 & 7] >= l2 || l1 <= pc[5] && 1 != r1) ? 8 : (4 != pc[2]));
	ps = pa[r1 & 7] >= *pa && pa[5] >= r1 ? &s1 : &s2;
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f9(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	pb = (pa[r1 & 7] > pb[1] || l1 == pa[3] && g1 == pb[p1 & 7]) ? b : pc;
	lg = (ps->m >= 3 ? l1 > pa[1] : *pb == pa[g2 & 7]) ? (long) pc[r1 & 7] : lg + (long) g1;
	ps = p1 <= ps->m ? &s1 : &s2;
	pc[1] = ((((p1 > pc[l1 & 7] ? pa[r1 & 7] == 5 : pa[l2 & 7] >= pb[3]) ? r1 : pc[l1 & 7]) | ((((l2 ^ pa[g1 & 7]) & 255) & 3) & 255)) & 255);
	lg = *pb < p1 ? (long) *pa : lg + 3L;
	l2 = l1;
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f10(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	pb[3] = pc[l2 & 7];
	if (ps->c != r1) l2 = (l1 < pa[7] ? (l2 <= pb[7] ? 4 : l2) : (pa[g2 & 7] > pc[l2 & 7] ? l1 : g1)); else pc[4] = ((l2 <= ps->m || pb[l1 & 7] >= l1) ? ((pa[g2 & 7] ^ pc[g2 & 7]) & 255) : ((pc[l2 & 7] - ps->m) & 255));
	pc[l2 & 7] = (((l1 <= l1 ? 4 : (pc[r1 & 7] >= 7 ? 9 : g1)) + ((l2 ^ ((*pa + r1) & 255)) & 255)) & 255);
	pb[6] = (((l2 != g2 ? (*pa >= ps->m ? ps->n : pc[5]) : p1) + ((pc[2] > r1 || ps->m == ps->c) ? ((pc[l1 & 7] - l1) & 255) : ((l1 | *pb) & 255))) & 255);
	pa[r1 & 7] = ((l2 != *pb || l2 == pc[p1 & 7]) ? (g1 >= g2 ? (pc[p1 & 7] != pb[g1 & 7] ? pc[r1 & 7] : r1) : -1) : pb[l2 & 7]);
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f11(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	g2 = ((((r1 + pb[0]) & 255) ^ (pb[2] > pa[p1 & 7])) & 255);
	pc[g1 & 7] = pc[2];
	ps->m = (((!(pb[g1 & 7] < ps->n) ? (pc[5] > pc[l2 & 7] ? g1 : ps->n) : (g1 <= r1 ? pb[g1 & 7] : 4)) ^ (pb[g1 & 7] > ps->n ? (g2 != g2 ? l2 : l2) : (pb[l2 & 7] < r1 ? 0 : ps->c))) & 255);
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
main() { int i, k; for (i = 0; i < 8; i++) { a[i] = i; b[i] = 7 - i; c[i] = i * 3 - 5; } pa = a; pb = b; pc = c; ps = &s1; s1.c = 1; s2.c = 2; s2.m = 4; for (k = 0; k < 6; k++) {
	f0(k); pr(0);
	f1(k); pr(1);
	f2(k); pr(2);
	f3(k); pr(3);
	f4(k); pr(4);
	f5(k); pr(5);
	f6(k); pr(6);
	f7(k); pr(7);
	f8(k); pr(8);
	f9(k); pr(9);
	f10(k); pr(10);
	f11(k); pr(11);
} return 0; }
