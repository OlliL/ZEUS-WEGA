/* issues #155, #819: names declared in a block and used are written at the end of the symbol file */
int g1;
f(s) char  : 20 s; { struct tag { char *name, *value; } *sp, *lookup(); extern int e1; sp = lookup(s, 1); { extern long e2; struct in { int q; } z; z.q = e2; e1 = z.q; } return sp->value == 0; }
int g2, g3; char *g4;
h() { struct tag2 { int a; long b; } v, *p; extern struct tag2 e3; p = &v; p->b = g2; g3 = e3.a; return g4 != 0; }
