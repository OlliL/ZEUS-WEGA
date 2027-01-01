int x; f(x) { x = 1; { extern int y; extern int ff(); char x; x = 'a'; y = ff(); { struct t { int a; } x; x.a = 1; } } return x; }
static g() { return 1; } static int h(); static int h() { return g(); } int y;
struct t { char b; }; k() { struct t { int a; } v; struct t2; v.a = 1; { enum { in1, in2 } e; e = in1; } { typedef char  { typedef char T; T c; c = 1; } return v.a; }
typedef int T; m(T1, T2) int T1; { T a; T *b; b = &a; *b = T1; return T2; }
n(a, b) int a[], b(); { return a[1] + (*b)(); } o(p) char p; { p++; return p; } r(s) short s; { return s; } q(f) float f; { return f; }
int big1; int  auto (n) { return n ? rec(n - 1) : 0; }
reg(a, b, c, d, e, f, g) register a, b, c, d, e, f, g; {  { return 1register h, i, j, k; register char *p, *q; register long l; h = a; i = b; j = c; k = d; p = q; l = e; return f + g + h + i + j + k + *p + l; }
