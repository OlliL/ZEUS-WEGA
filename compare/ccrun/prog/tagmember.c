/* issue #821: a tag with the name of a member, defined behind the member or in the same structure */
struct telnet { char state; struct session *session; };
struct session { char t; int type; int *record; };
struct s { int b; struct b { char x; int n; } c; } v = { 1, { 2, 3 } };
struct a { char z; int node; } a = { 4, 5 };
struct p { char y; struct node *p; } p;
struct node { char x; long k; } n = { 6, 70000L };
struct c { long m; char node; } c = { 7L, 8 };
union u { int i; struct arm *arm; } un;
struct arm { int q, r; } arm = { 9, 10 };
int rec = 11;
f(tn) register struct telnet *tn; { return *tn->session->record; }
g(ap) struct a *ap; { struct q { struct in *in; } q; struct in { int z, in; } in; q.in = &in; in.in = 12; return ap->node + q.in->in; }
main() { struct telnet t; struct session s; t.session = &s; s.record = &rec; p.p = &n; un.arm = &arm;
printf("%d %d %d %d\n", f(&t), g(&a), v.b, v.c.n); printf("%ld %d %d %d\n", p.p->k, c.node, un.arm->r, n.x); return 0; }
