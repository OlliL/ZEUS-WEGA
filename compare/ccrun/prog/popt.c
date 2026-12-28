/* what popt did wrong (issues #71, #76, #165, #168, #668) */
int r14 = 5, r13 = 7, r12 = 9;
int _r3 = 100, _r1 = 200;
int a_name_that_is_a_good_deal_longer_than_thirty_two_characters = 3;
int a_name_that_is_a_good_deal_longer_than_thirty_two_chars_too[4] = {1, 2, 3, 4};
char ca[10];
long la[10], gl;

/* globals with the names of registers, in a function without a call */
t1(n) { register int i, s; s = 0; for (i = 0; i < n; i++) { s += r13; s ^= r12; r14 += i; } return s + r14; }
/* long constants: more than 16 bits */
t2() { register long x; x = 65536; if (x == 0) return 1; return 2; }
t3() { register long x; x = 0x20000; if (x) return 1; return 2; }
t4() { register long x; x = 40000; if (x > 0) return 1; return 2; }
t5() { long x, y; x = 65537; y = 1; if (x == 1) return 1; if (y < 65536) return 3; return 2; }
t6() { gl = 131072; if (gl == 0) return 1; if (gl < 100000) return 3; return 2; }
/* a constant stored through an index that changes */
t7() { register int i; register int n; n = 0; i = 1; ca[2] = 0; ca[i] = 5; i++; if (ca[i] == 5) n = 1; return n; }
t8(i) register int i; { register int n; n = 0; la[i + 1] = 7; la[i] = 0; i++; if (la[i] == 0) n = 1; return n; }
/* the flags of x & 0 */
char *t9(x) { char *a, *b; a = x & 2 ? "two" : ""; b = x & 0 ? " zero" : " none"; printf("%s%s\n", a, b); return b; }
t10(x) { return x & 0 ? 1 : 2; }
/* long names */
t11(p) register int *p; { register int i; a_name_that_is_a_good_deal_longer_than_thirty_two_characters = 5; if (a_name_that_is_a_good_deal_longer_than_thirty_two_characters == 5) p[1] = 4;
	for (i = 0; i < 4; i++) p[0] += a_name_that_is_a_good_deal_longer_than_thirty_two_chars_too[i]; p = a_name_that_is_a_good_deal_longer_than_thirty_two_chars_too; return *p + p[3]; }
/* a register that holds the copy of another */
t12(a, b) register int a, b; { register int c, d; c = a; d = b; a = d; b = c; c = a + 1; if (a == c) return 0; return a * 100 + b * 10 + c; }
t13(x) register long x; { register long y; register int i; y = x; i = y; x++; if (x == y) return 0; i += (int)x; return i; }
t14(c) register char c; { register char d; char e; d = c; c = c + 1; e = d; if (e == c) return 0; return e * 10 + c; }
/* two registers with the same variable; a part of a long; a byte that becomes a word */
int gx; union { long l; int i[2]; } gu;
t16(n) { register int a, b; a = gx; b = gx; gx = n; a += gx; b += gx * 2; return a * 100 + b; }
t17() { gu.l = 0; gu.i[1] = 5; if (gu.l == 0) return 1; return 2; }
t18(x) long x; { int i; i = (int)x; x = 5; if (i == (int)x) return 0; return i + (int)x; }
/* the operand behind a pointer that moves on, or that is stored over */
struct nd { int op, ty; struct nd *l, *r; } nd[4];
t19(a, b, c) { return a * 100 + b * 10 + c; }
t20(p) register struct nd *p; { return t19(p[-2].ty, p[-1].ty, p[0].ty); }
t21(p) struct nd **p; { return t19(p[0]->ty, p[1]->ty, p[2]->ty); }
t22(p, q) register struct nd *p; int *q; { int a, b; a = p->ty; *q = 7; b = p->ty; return a * 10 + b; }
t23(p) register struct nd *p; { int a, b; a = p->ty; nd[1].ty = 8; b = p->ty; return a * 10 + b; }
t24(p) register struct nd *p; { int a; a = p->l->ty; p = p->l; a = a * 10 + p->ty; p = p->l; return a * 10 + p->ty; }
/* the new p, not the one still in the register (issue #824) */
struct ch { int a; char e; struct ch *r; } ch[3];
t25(p) struct ch *p; { p = p->r; return p->e; }
t26(p, q) struct ch *p, *q; { long z; q = q->r; z = q->e; p = q; q = p->r; p->e = p->a; return (int)z * 100 + p->e * 10 + q->e; }
t15() { register unsigned u; register char c; u = 40000; c = 200; if (u < 0x8000) return 1; if (c < 0) return 2; return 3; }

main()
{
	int v[2]; v[0] = 1; v[1] = 0;
	v[0] = t1(5); printf("%d %d %d %d\n", v[0], r14, _r3, _r1); v[0] = 1;
	printf("%d %d %d %d %d\n", t2(), t3(), t4(), t5(), t6());
	printf("%d %d\n", t7(), t8(2));
	t9(2); t9(0);
	printf("%d %d\n", t10(1), t10(0));
	printf("%d ", t11(v)); printf("%d %d\n", v[0], v[1]);
	printf("%d %d %d %d\n", t12(3, 4), t13(10L), t14(5), t15());
	gx = 1; printf("%d ", t16(3)); printf("%d %d\n", t17(), t18(7L));
	{ register int i; struct nd *pp[3]; for (i = 0; i < 4; i++) { nd[i].ty = i + 1; nd[i].l = &nd[(i + 1) % 4]; pp[i % 3] = &nd[i]; }
	printf("%d %d %d ", t20(&nd[2]), t21(pp), t24(nd)); printf("%d ", t22(&nd[1], &nd[1].ty)); printf("%d\n", t23(&nd[1])); }
	ch[0].r = &ch[1]; ch[1].r = &ch[2]; ch[0].e = 1; ch[1].e = 2; ch[2].e = 3; ch[1].a = 4;
	printf("%d ", t25(ch)); printf("%d\n", t26(ch, ch));
	return 0;
}
