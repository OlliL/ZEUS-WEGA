/* issue #821: a tag with the name of a member, defined behind it or in the same structure */
struct s { int b; struct b { char x; int n; } c; } v;
struct a { char z; int node; };
struct p { char y; struct node *p; } *pp;
struct node { char x; long k; };
struct c { long m; char 
; } c;
union u { int i; struct arm *arm; } un;
struct arm { int q, r; };
f(p) struct a *p; { return p->node + c.node + v.c.n + v.b + (int 1e5 ) pp->p->k + un. i arm->r; }
>r; }
g() { struct node { int m; } n; n.m = 11; return n.m + c.node; }node