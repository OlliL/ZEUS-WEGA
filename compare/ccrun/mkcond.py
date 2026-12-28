"""A random program with ?:, && and || in values and conditions, to compare the compiler with gcc: mkcond.py SEED > FILE.c (issue #557). Not a part of the corpus."""
import random,sys
R=random.Random(int(sys.argv[1])); I=['g1','g2','l1','l2','r1','p1']; P=['pa','pb','pc']
def idx(): return '%s & 7'%R.choice(I) if R.random()<.7 else str(R.randint(0,7))
def at():
    r=R.random()
    if r<.35: return R.choice(I)
    if r<.65: return '%s[%s]'%(R.choice(P),idx())
    if r<.75: return 'ps->%s'%R.choice('mnc')
    if r<.85: return '*%s'%R.choice(P)
    return str(R.randint(-3,9))
def ex(d=0):
    r=R.random()
    if d>2 or r<.3: return at()
    if r<.6: return '(%s ? %s : %s)'%(cd(d+1),ex(d+1),ex(d+1))
    if r<.68: return '(%s)'%cd(d+1)
    return '((%s %s %s) & 255)'%(ex(d+1),R.choice('+-^&|'),ex(d+1))
def cd(d=0):
    r=R.random()
    if d>2 or r<.5: return '%s %s %s'%(at(),R.choice(['==','!=','>','<','>=','<=']),at())
    if r<.65: return '%s && %s'%(cd(d+1),cd(d+1))
    if r<.8: return '(%s || %s)'%(cd(d+1),cd(d+1))
    if r<.88: return '!(%s)'%cd(d+1)
    if r<.95: return '(%s ? %s : %s)'%(cd(d+1),cd(d+1),cd(d+1))
    return at()
def st():
    r=R.random()
    if r<.35: return '%s[%s] = %s;'%(R.choice(P),idx(),ex())
    if r<.55: return '%s = %s;'%(R.choice(I),ex())
    if r<.65: return 'ps->%s = %s;'%(R.choice('mn'),ex())
    if r<.75: return 'if (%s) %s else %s'%(cd(),'%s = %s;'%(R.choice(I),ex(1)),'%s[%s] = %s;'%(R.choice(P),idx(),ex(1)))
    if r<.85: return 'lg = %s ? (long) %s : lg + %s;'%(cd(),at(),R.choice(['3L','70000L','(long) g1']))
    if r<.93: return '%s = %s ? %s : %s;'%(R.choice(P),cd(),R.choice(['a','b','c']),R.choice(P))
    return 'ps = %s ? &s1 : &s2;'%cd()
print('int a[8], b[8], c[8], *pa, *pb, *pc, g1, g2; long lg; struct s { int m; char c; int n; } s1, s2, *ps;')
print('pr(n) { int i; long t; t = 0; for (i = 0; i < 8; i++) t = (t * 3 + a[i] + b[i] * 2 + c[i] * 5) & 0xffffL; printf("%d %ld %d %d %ld %d %d %d\\n", n, t, g1, g2, lg, s1.m + s1.n, s2.m + s2.n, (int) (pa == b) + (pb == b) * 2 + (pc == b) * 4); }')
for f in range(12):
    print('f%d(p1) { int l1, l2; register r1; l1 = p1 + 1; l2 = p1 ^ 5; r1 = p1 * 2;'%f)
    for _ in range(R.randint(3,6)): print('\t'+st())
    print('\tg1 = (g1 + l1 + r1) & 63; g2 = (g2 ^ l2) & 63; }')
print('main() { int i, k; for (i = 0; i < 8; i++) { a[i] = i; b[i] = 7 - i; c[i] = i * 3 - 5; } pa = a; pb = b; pc = c; ps = &s1; s1.c = 1; s2.c = 2; s2.m = 4; for (k = 0; k < 6; k++) {')
for f in range(12): print('\tf%d(k); pr(%d);'%(f,f))
print('} return 0; }')
