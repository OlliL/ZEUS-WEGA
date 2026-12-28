/* issue #761: a union or enumeration member with the name of a later structure tag */
struct a { int i; union { int x; char *y; } node; enum { red, green } col; } v;
struct node { int n; struct node *next; } *np;
struct col { long l; } cl;
f() { v.node.x = 1; v.col = green; np->n = np->next->n; cl.l = v.i; return v.node.x; }
