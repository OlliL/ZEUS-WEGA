/* pointers to structures, made at random: the results are those of gcc (issue #824) */
struct nd { short a, b; long c; char d, e; struct nd *l, *r; } n[6];
short ga, gb; long gl; char gc;
short f0(p, q, w) struct nd *p, *q; short w; { short x; register short y; long z; short arr[4]; short *ip;
x = 3; y = 5; z = 7; arr[0] = 1; arr[1] = 2; arr[2] = 3; arr[3] = 4; ip = arr;
p = p->l;
x = (x + p->e) & 63;
q->b = 52;
if (arr[0]) { q->e = p->a; } else { n[0].d = gl; }
if (n[0].b) { if (q->c) { x = (x + w) & 63; } else { q->d = p->l->e; } } else { p = q; q = p->l; }
q->r->a = 14;
q->e = p->l->b;
p->d = (w & gb) & 63;
x = (x + p->l->b) & 63;
arr[2] = (w ^ w) & 63;
p->e = p->a;
q = p->r;
p = &n[x & 3];
n[5].d = *ip;
return (x + y * 2 + (short)z * 3 + arr[0] + arr[1] + arr[2] + arr[3] + w) & 1023; }
short f1(p, q, w) register struct nd *p, *q; short w; { short x; register short y; long z; short arr[4]; short *ip;
x = 3; y = 5; z = 7; arr[0] = 1; arr[1] = 2; arr[2] = 3; arr[3] = 4; ip = arr;
if (gc) { p->b = z; } else { y = (q->r->a - *ip) & 63; }
q->a = (y + q->a) & 63;
if (z) { q->e = w; } else { gb = ga; }
z = p->c;
if (q->b) { if (y == p->c) { p->c = 34; gl = 56; } } else { w = (q->a | gc) & 63; }
p->d = p->c;
q->b = *ip;
q->d = 16;
if (y) { q->a = q->c; } else { x = w; }
p[1].e = p->b;
x = 41;
q->e = n[2].b;
x = x;
x = (x + q->r->d) & 63;
ga = gc;
*ip = p->e;
q->d = p->e;
if (*ip > y) { q->a = arr[2]; gc = arr[0]; }
ga = w;
p = q; q = p->l;
p = &n[x & 3];
return (x + y * 2 + (short)z * 3 + arr[0] + arr[1] + arr[2] + arr[3] + w) & 1023; }
short f2(p, q, w) register struct nd *p, *q; short w; { register short x; register short y; register long z; short arr[4]; short *ip;
x = 3; y = 5; z = 7; arr[0] = 1; arr[1] = 2; arr[2] = 3; arr[3] = 4; ip = arr;
*ip = (q->d | ga) & 63;
gl = p->c;
x = *ip;
if (y) { x = (x + *ip) & 63; } else { w = q->e; }
if (q->r->b) { x = (x + arr[2]) & 63; } else { w = p->b; }
ga = q->d;
q = q->r;
if (y) { if (z) { z = gc; } else { x = (x + gc) & 63; } } else { arr[3] = arr[3]; }
p = &n[x & 3];
if (p->e != 41) { p->b = (p->l->e | q->e) & 63; if (n[4].d < p->e) { ga = (q->a | n[4].b) & 63; x = (x + p->d) & 63; } }
p = q; q = p->l;
q->b = gb;
q->b = (gb ^ p->e) & 63;
y = y;
p->l->c = 14;
return (x + y * 2 + (short)z * 3 + arr[0] + arr[1] + arr[2] + arr[3] + w) & 1023; }
short f3(p, q, w) struct nd *p, *q; short w; { register short x; short y; long z; short arr[4]; short *ip;
x = 3; y = 5; z = 7; arr[0] = 1; arr[1] = 2; arr[2] = 3; arr[3] = 4; ip = arr;
p->l->b = gc;
p->e = p->b;
p->b = 3;
gb = n[2].d;
w = q->c;
q->e = x;
if (y > w) { q->b = (ga & q->d) & 63; q->c = q->b; }
p->a = gc;
p->b = (p->e ^ y) & 63;
y = gl;
q->d = p->e;
p[1].b = p->e;
p->b = z;
if (p->l->e > 1) { y = n[5].e; p[1].a = (q->r->a ^ p[1].b) & 63; }
if (w < 41) { z = gl; x = p->l->e; }
x = (x + q->d) & 63;
ga = (ga & z) & 63;
p->d = n[2].c;
return (x + y * 2 + (short)z * 3 + arr[0] + arr[1] + arr[2] + arr[3] + w) & 1023; }
short f4(p, q, w) struct nd *p, *q; short w; { short x; short y; long z; short arr[4]; short *ip;
x = 3; y = 5; z = 7; arr[0] = 1; arr[1] = 2; arr[2] = 3; arr[3] = 4; ip = arr;
x = (x + gc) & 63;
if (arr[2]) { gb = q->d; } else { p->e = w; }
p = &n[x & 3];
if (ga) { n[0].e = z; } else { x = (x + z) & 63; }
if (p->e) { w = p->c; } else { if (w == 26) { arr[2] = w; x = (x + gb) & 63; } }
p = p->l;
gb = (gc - p->a) & 63;
x = (x + p->a) & 63;
p->l->e = q->e;
q->e = 47;
if (p->d) { if (x) { p->d = p[1].e; } else { *ip = y; } } else { z = q->b; }
q->d = (q->d & p[1].b) & 63;
p->c = *ip;
arr[2] = p[1].a;
x = (x + q->b) & 63;
x = (x + n[4].d) & 63;
p->e = gl;
x = (x + gb) & 63;
if (q->d) { x = (x + w) & 63; } else { if (gc == 18) { gl = 9; ga = gc; } }
x = q->c;
p->b = w;
return (x + y * 2 + (short)z * 3 + arr[0] + arr[1] + arr[2] + arr[3] + w) & 1023; }
short f5(p, q, w) register struct nd *p, *q; short w; { short x; register short y; register long z; short arr[4]; short *ip;
x = 3; y = 5; z = 7; arr[0] = 1; arr[1] = 2; arr[2] = 3; arr[3] = 4; ip = arr;
p->a = (gc ^ x) & 63;
gl = w;
*ip = 28;
p->a = p->e;
q->r->a = w;
x = (x + p->b) & 63;
x = (x + w) & 63;
arr[2] = q->c;
*ip = 26;
x = (x + z) & 63;
*ip = y;
w = arr[1];
p = p->l;
q->e = (gl - q->c) & 63;
x = (x + n[3].c) & 63;
gc = 25;
if (q->a) { z = x; } else { y = p->a; }
p->b = *ip;
return (x + y * 2 + (short)z * 3 + arr[0] + arr[1] + arr[2] + arr[3] + w) & 1023; }
main() { short i, j, s; for (j = 0; j < 6; j++) { for (i = 0; i < 6; i++) { n[i].a = i; n[i].b = i + 7; n[i].c = i * 3 + j; n[i].d = i + 1; n[i].e = i + 20; n[i].l = &n[(i + 1) % 5]; n[i].r = &n[(i * 3 + 1) % 5]; }
ga = 4; gb = 9; gl = 11; gc = 13;
s = f0(&n[j % 5], &n[(j + 2) % 5], j); printf("%d ", s);
s = f1(&n[j % 5], &n[(j + 2) % 5], j); printf("%d ", s);
s = f2(&n[j % 5], &n[(j + 2) % 5], j); printf("%d ", s);
s = f3(&n[j % 5], &n[(j + 2) % 5], j); printf("%d ", s);
s = f4(&n[j % 5], &n[(j + 2) % 5], j); printf("%d ", s);
s = f5(&n[j % 5], &n[(j + 2) % 5], j); printf("%d ", s);
for (s = i = 0; i < 6; i++) s = (s * 3 + n[i].a + n[i].b + (short)n[i].c + n[i].d + n[i].e) & 1023; printf("%d %d %d %d %d\n", s, ga, gb, (int)gl, gc); }
return 0; }
