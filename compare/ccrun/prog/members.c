/* members with the name of a tag, declared before or after it (issues #761, #821) */
struct a { int i; int node, col, uni; union { int x; char *y; } un; } v = { 1, 2, 4, 5 };
struct b { long l; int node; } w = { 70000L, 6 };
struct node { int n; struct node *next; } nn = { 7, 0 }, *np = &nn;
struct un { int q; } u = { 8 };
enum col { r1, g1, b1 } c = b1;
union uni { int k; } k;
g(p) struct a *p; { struct uni2 { int uni2; } z; z.uni2 = 10; return p->node + p->un.x + z.uni2; }
ff() { struct node { int m; } n; n.m = 11; v.node++; { struct i { int i; } j; j.i = 12; return v.i + n.m + j.i; } }
main() { v.un.x = 3; k.k = 9; printf("%d %d %d %d %d %d\n", v.node, w.node, np->n, u.q, c, k.k); printf("%d %d\n", g(&v), ff()); printf("%d %d %d %d\n", v.un.x, v.col, v.uni, v.node); return 0; }
