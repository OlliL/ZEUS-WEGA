/* issues #754, #154: a pointer to a structure that is never declared */
struct state *u_state;
struct other { struct nowhere *n; int i; } o, *op;
int i1, i2, i3, i4, i5, i6, i7, i8, i9;
f() { return u_state != 0 && op->n == o.n; }
struct last *lp;
