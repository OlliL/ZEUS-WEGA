struct l { struct l *p; int v; int w[4]; } m, n;
union un { struct l *p; int v[6]; } um, un;
self() { m.p = &n; n.p = &m; m.v = 1; n.v = 2; m = *m.p; return m.p->v * 10 + m.v; }
sel2() { um.p = (struct l *)&un; un.p = &m; un.v[4] = 6; um = *(union un *)um.p; return um.p == &m && um.v[4] == 6; }
sel3() { static struct l a, b; a.p = &b; b.v = 5; a = *a.p; return a.v; }
sel4() { struct l a, b; a.p = &b; b.v = 6; a = *a.p; return a.v; }
main() { printf("%d ", self()); printf("%d ", sel2()); printf("%d ", sel3()); printf("%d\n", sel4()); return 0; }
