/* random program with ?:, && and || (mkcond.py 1), wrong without -O before issue #557 was mended */
int a[8], b[8], c[8], *pa, *pb, *pc, g1, g2; long lg; struct s { int m; char c; int n; } s1, s2, *ps;
pr(n) { int i; long t; t = 0; for (i = 0; i < 8; i++) t = (t * 3 + a[i] + b[i] * 2 + c[i] * 5) & 0xffffL; printf("%d %ld %d %d %ld %d %d %d\n", n, t, g1, g2, lg, s1.m + s1.n, s2.m + s2.n, (int) (pa == b) + (pb == b) * 2 + (pc == b) * 4); }
f0(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	ps->m = pb[l2 & 7];
	lg = l2 < pa[l1 & 7] ? (long) ps->m : lg + (long) g1;
	ps = (r1 == 3 ? (ps->c || pb[l1 & 7] != ps->n) : 3) ? &s1 : &s2;
	lg = 1 == ps->c && pb[p1 & 7] && l2 >= pa[p1 & 7] ? (long) *pb : lg + (long) g1;
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f1(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	p1 = ((((ps->m - (pa[l1 & 7] <= *pc ? pa[g2 & 7] : *pc)) & 255) | pc[l1 & 7]) & 255);
	if ((8 >= *pc || (4 > pa[6] || pb[r1 & 7] >= *pb)) && g2 <= r1) g2 = ((((*pb + ps->m) & 255) + (l1 == *pa ? g2 : 7)) & 255); else pb[l1 & 7] = (pa[l1 & 7] < *pb ? 5 : ((pa[l2 & 7] - 4) & 255));
	if ((9 <= pa[g1 & 7] && pb[l2 & 7] == ps->m || 1)) g1 = (((ps->n >= g1 ? 6 : 6) & 9) & 255); else pc[g1 & 7] = (p1 < pb[p1 & 7] ? (r1 < -3 ? 9 : *pb) : (l2 >= p1 ? *pc : ps->m));
	pa[3] = r1;
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f2(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	l1 = r1;
	lg = (pa[l2 & 7] == pa[5] || pb[r1 & 7] != pb[l1 & 7]) ? (long) pa[l1 & 7] : lg + 3L;
	lg = !(ps->m < g1) ? (long) r1 : lg + 70000L;
	pb[g2 & 7] = *pb;
	pb = !(!(ps->n == l1) && l1 <= pb[l2 & 7]) ? a : pa;
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f3(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	ps = g2 ? &s1 : &s2;
	lg = ((!(pa[l1 & 7] != g1) ? !(*pa <= pb[6]) : g2) || *pb != r1) ? (long) pc[g2 & 7] : lg + 3L;
	lg = g1 <= p1 ? (long) l1 : lg + 70000L;
	g2 = *pb;
	pc[g2 & 7] = (((((pc[g2 & 7] != pc[l1 & 7] ? pc[3] : pa[p1 & 7]) - l2) & 255) & (pb[2] > pc[0] && pa[g2 & 7] > 1 ? (pa[g2 & 7] >= p1 ? 7 : l2) : ((ps->n | ps->c) & 255))) & 255);
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f4(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	ps = 9 >= pb[g2 & 7] ? &s1 : &s2;
	pc[r1 & 7] = (((6 >= pa[l2 & 7] || pa[l2 & 7] <= pb[g2 & 7]) || pa[1] > ps->m && r1 <= ps->m) ? ((pb[l1 & 7] < l2 ? r1 >= pa[l1 & 7] : ps->m != pc[p1 & 7]) ? ((g2 ^ l1) & 255) : (ps->m >= pb[3] ? pb[0] : ps->c)) : ps->c);
	ps = pc[6] >= ps->c ? &s1 : &s2;
	pa[l2 & 7] = (ps->c < l2 && pb[p1 & 7] <= *pc ? 6 : (((1 <= r1 ? r1 : pb[5]) | (8 == pc[p1 & 7] ? p1 : pb[2])) & 255));
	lg = !(p1 < 5 && pb[l2 & 7] >= r1) ? (long) r1 : lg + 70000L;
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f5(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	p1 = (ps->m <= p1 ? (((l1 > p1) | (pa[p1 & 7] <= ps->c)) & 255) : pa[l2 & 7]);
	pb[5] = ((pa[0] | ((l1 != p1 ? 4 >= 8 : 4 >= g2) ? ((l2 - p1) & 255) : (pb[2] == r1 ? *pc : ps->c))) & 255);
	ps = *pa >= ps->m && l2 < *pa ? &s1 : &s2;
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f6(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	lg = pa[l1 & 7] > pa[1] ? (long) g1 : lg + 70000L;
	pb[4] = ((((g1 == pc[r1 & 7] ? l2 <= *pa : g2 == 9) ? g1 : (g2 <= pb[l1 & 7] ? g1 : *pa)) ^ ((2 >= pa[6] || l1 <= pa[g1 & 7]) ? 3 : ((r1 & l1) & 255))) & 255);
	pc[p1 & 7] = pc[7];
	pc[l1 & 7] = ((l2 + (((*pa <= l2 ? pa[l1 & 7] : pc[g2 & 7]) & (*pc <= pa[4] ? l2 : l1)) & 255)) & 255);
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f7(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	ps->m = ((l1 > ps->c && pa[p1 & 7] > *pc || 4 < 8) ? ((((9 + pc[4]) & 255) - ((pc[l1 & 7] & r1) & 255)) & 255) : p1);
	pa[2] = (((((7 > ps->m) ^ pc[g1 & 7]) & 255) - (-3 >= pb[4])) & 255);
	pa[g2 & 7] = ((*pc == *pb && r1 < pb[r1 & 7] || (pa[l2 & 7] == l1 ? pc[l1 & 7] >= 8 : *pc >= 1)) ? (3 >= pb[g2 & 7] && pc[2] > pb[0] ? (9 <= g1 ? *pb : l1) : (*pb < *pb)) : (g2 > pa[l1 & 7] ? ((1 & pb[l2 & 7]) & 255) : ((pa[g2 & 7] - g2) & 255)));
	g1 = ((!(pa[r1 & 7] < p1) || r1) ? (!(7 > p1)) : ((((l2 + r1) & 255) & ((-2 - 0) & 255)) & 255));
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f8(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	l2 = (((((pc[5] < p1 ? 8 : pb[g1 & 7]) - (g2 != l2 ? pa[r1 & 7] : 1)) & 255) ^ (pb[l2 & 7] != r1 ? ((pb[g1 & 7] | ps->c) & 255) : ((r1 & g2) & 255))) & 255);
	if (pc[g2 & 7] <= r1) g2 = ((g1 > *pa || p1 <= 2) ? ps->n : g2); else pa[g2 & 7] = ((p1 + r1) & 255);
	pa[l2 & 7] = (((g1 >= -2 || *pc <= *pc) || (r1 >= ps->n ? pb[g2 & 7] <= g2 : pa[l2 & 7] > pb[r1 & 7])) ? p1 : pc[5]);
	p1 = (g1 >= g2 && *pb > -1 && *pb < r1 ? p1 : (((7 != pc[1]) & pc[l1 & 7]) & 255));
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f9(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	l2 = pa[p1 & 7];
	pa[2] = ((pc[l2 & 7] <= r1 && pb[1] == 2 || ps->n <= pa[l2 & 7]) ? (*pb <= r1 ? (ps->c != pc[l1 & 7] ? r1 : 3) : (pa[l1 & 7] > ps->c)) : (pc[3] < pc[l2 & 7] ? ((l2 & g1) & 255) : ((pc[4] - pa[0]) & 255)));
	p1 = ((((ps->m | ((7 - r1) & 255)) & 255) | ((pc[g2 & 7] + ((ps->c | pa[l2 & 7]) & 255)) & 255)) & 255);
	pc[g1 & 7] = (0 == l1 && ps->m >= r1 ? (((pc[2] <= pb[7] ? pa[l1 & 7] : *pc) + ((l1 ^ l2) & 255)) & 255) : 1);
	pa[3] = ((l2 < ps->m || *pa == ps->n && r1 != ps->c) ? l2 : p1);
	ps = *pa > ps->n ? &s1 : &s2;
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f10(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	g1 = (ps->m > *pc ? (g1 == *pb && p1 == l2 ? (r1 < p1) : 7) : ((ps->n + ((6 & pa[p1 & 7]) & 255)) & 255));
	pc[3] = ((((((g1 - g1) & 255) & *pc) & 255) ^ ((ps->m & ((r1 - pb[l1 & 7]) & 255)) & 255)) & 255);
	if ((g1 || *pa != 1) && pa[6] == 9) r1 = (((4 == pb[l1 & 7]) | ((pc[4] + *pb) & 255)) & 255); else pb[r1 & 7] = (((pa[l1 & 7] > 9 ? pc[p1 & 7] : pb[r1 & 7]) + ((pa[2] | r1) & 255)) & 255);
	l1 = (((((p1 != *pb) & (pa[4] < l1 ? pa[l1 & 7] : r1)) & 255) ^ ((((pc[l1 & 7] | pb[0]) & 255) + ((r1 + ps->c) & 255)) & 255)) & 255);
	pb = 0 == pc[p1 & 7] ? b : pb;
	pa[l2 & 7] = (ps->m ? (((pa[r1 & 7] == g1) | ((pa[g2 & 7] & p1) & 255)) & 255) : pa[l1 & 7]);
	g1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }
f11(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;
	ps->n = g1;
	if (!(pb[l2 & 7] != ps->n) && *pc && ((pc[l2 & 7] >= pb[r1 & 7] ? *pb >= pb[r1 & 7] : *pb > l2) || pb[p1 & 7] != pb[g1 & 7])) l1 = ((((pa[g1 & 7] ^ pa[g1 & 7]) & 255) ^ 7) & 255); else pa[p1 & 7] = pb[p1 & 7];
	if (*pc <= pb[l2 & 7]) l2 = ((((0 & pc[g2 & 7]) & 255) - ((pc[5] + ps->n) & 255)) & 255); else pb[g2 & 7] = pc[r1 & 7];
	r1 = pc[l2 & 7];
	pb[7] = r1;
	if ((l1 || (pc[g2 & 7] > -2 || ps->n <= ps->m))) g1 = l1; else pb[0] = (r1 >= pa[l2 & 7] ? ((pb[l1 & 7] & pc[g2 & 7]) & 255) : g1);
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
