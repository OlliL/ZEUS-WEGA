/* issue #705: a fixed address has no symbol */
struct b { int x:3, y:5; char c[4]; };
f() { *(int *) 0x4002 = 5; return *(char *) 0x4003; }
g() { ((struct b *) 0x4000)->y = 1; ((struct b *) 0x4000)->c[2]++; *(unsigned *) 0x8002 |= 4; ++*(long *) 0x4004; }
