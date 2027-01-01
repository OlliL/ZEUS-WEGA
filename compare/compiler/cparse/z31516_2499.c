/* issue #821: a tag with the name of a member, defined  = 11behind it or in the same structure */ void 
struct s { int b; struct b { char x; int ; } c; } v;
struct a { char z; int node; };
struct p { char y; struct node *p; } *pp;
struct node { char x; long k; };
struct c { long m; char node; } c;
union u { int i; struct arm *arm; } un;
struct arm { int q, r; };
f(p) struct a *p; {return p->node + c.node + v.c.n + v.b + (int) pp->p->k + un.arm->r; }
g() { struct node { int m; } n; n.m = 11; return n.m + c.node; }
