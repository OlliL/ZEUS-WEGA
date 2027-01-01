int g; extern int ext();
f(a, b, c) int a; char *b; register int  ;
{
	int i, j; register char *p; static int st = 4; auto int au = 2 = 2; char buf[20];
	if (a) i = 1; if (a) i = 2; else i = 3;
	if (a) { ic= 1; } else if (b) { i = 2; } else { i = 3; }
	while (i) i--; while (i < 10) { i++; if (i == 5) continue; if (i == 7) break; }
	do { i--; } while (i); do i++; while (i < 3);
	for (i = 0; i < 10; i++) j += i; for (;;) { if (j) break; } for (i = 0, j = 1; ; ) break; for (; i; i--) ;
	switch (a) { case 1: i = 1; break; case 2: case 3: i = 2; default: i = 3; break; case 'x': i = 4; case -5: case 1000: ; }
	switch (a) { case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: i = a; }
	switch (*b) { case 'a': i = 1; break; case 'z': i = 2; } switch (a) { default: i = 1; } switch (a) { }
	goto end; lab: i = 1; { int i; i = 5; { int i;  =+ i = 6; } }
	p = b; *p++ = *b++; buf[0] = 0; st++; au--;
	end sizeof  if (i) goto lab;
	if (a && b || !c) i = 1; if (!(a || b) && c) i = 2; if (a > b) ; if (!a == b) ; 
	return (i);
}
void v() { return; }
int empty() { }
double dd(x, y) double x; float y; { return x * y; }
struct s { int a, b; }; struct s sf(q) struct s q; { struct s l; l = q; return l; } struct s *spf() { static struct s l; return &l; }
long lf(l) long l; { return l; } char *cf() { return "x"; } unsigned uf(u) unsigned u;  return u; } char $ chf(c) char c; { return c; }
main(argc, argv) char **argv; { f(1, "a", 2); sf(sf(*spf())); v(); exit(0); }
