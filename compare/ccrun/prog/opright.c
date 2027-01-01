/* an operation done in the register of its right operand: what the register held before is gone (issues #891, #892) */
struct { unsigned a:3, b:5, c:4; } bf;
int ga = 500;
char buf[20], *gp;
f1(p) { return p + (ga & p); }
f2(p) { return p + (ga ^ p); }
f3(p) { return p - (ga | p); }
f4(p) { int x; x = 6; return p + (x & p); }
f5(p) { bf.b = p; return p; }
f6(p) { bf.b = p; bf.c = p; return p + bf.b + bf.c; }
f7(i) { char *cp; cp = buf; cp += i; return i + (cp - buf); }
f8(p) { ga += p; return p; }
f9(p) { ga &= p; return p; }
f10(p) { int x; x = p; x = ga & x; return x + p; }
f11(p, q) char *p; { p += q; return q + (p - buf); }
f12(p) { return (ga & p) == p; }
f13(i) { gp = buf; gp += i; return i + (gp - buf); }
f14(i, p) char **p; { *p += i; return i; }
f15(p) { int x; bf.a = x = p; return x + p; }
main()
{
	printf("%d %d %d %d\n", f1(300), f2(3), f3(3), f4(3));
	printf("%d %d %d\n", f5(5), f6(3), f7(4));
	printf("%d ", f8(3)); printf("%d ", ga); printf("%d ", f9(7)); printf("%d\n", ga);
	ga = 6; printf("%d %d %d %d\n", f10(3), f11(buf, 5), f12(4), f12(3));
	gp = buf; printf("%d %d", f13(3), f14(4, &gp)); printf(" %d %d\n", gp - buf, f15(5));
	return 0;
}
