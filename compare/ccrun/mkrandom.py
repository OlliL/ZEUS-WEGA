"""A random program for the comparison of the compiler levels with gcc (issue #818, increment 318): mkrandom.py SEED > FILE.c. Not a part of the corpus."""
import random,sys
seed=int(sys.argv[1]); R=random.Random(seed)
G=['ga','gb','gc','sa','sb']; L=['x','y','z']; W=['la','lb']
def ex(d=0):
    r=R.random()
    if r<.3 or d>1: return R.choice(G+L+['p0','p1',str(R.randint(0,9)),'ar[%s & 7]'%R.choice(L+G),'*q'])
    return '(%s %s %s)'%(ex(d+1),R.choice('+-^&|'),ex(d+1))
def cond(): return '(%s & %d) %s %d'%(ex(1),R.choice([1,3,7]),R.choice(['==','!=','>','<']),R.randint(0,4))
nl=[0]
def asg():
    r=R.random()
    if r<.55: 
        v=R.choice(G+L); return '%s = (%s) & 1023;'%(v,ex())
    if r<.7: return 'ar[%s & 7] = (%s) & 255;'%(R.choice(L+G),ex())
    if r<.85: v=R.choice(W); return '%s = (%s %s %s) & 0xffffL;'%(v,v,R.choice('+^|'),R.choice(['(long) '+R.choice(G+L),'70001L','lb','la']))
    if r<.93: return 'q = &ar[%s & 7];'%R.choice(L+G)
    return '%s++;'%R.choice(G)
def st(d,loop):
    r=R.random()
    if d<=0 or r<.45: return asg()
    if r<.6: return 'if (%s) { %s }%s'%(cond(),blk(d-1,loop),' else { %s }'%blk(d-1,loop) if R.random()<.5 else '')
    if r<.85:
        nl[0]+=1; i='i%d'%(nl[0]%4); body=blk(d-1,True)
        if ('for (%s '%i) in body or i+' =' in body or i in body: return asg()
        return 'for (%s = 0; %s < %d; %s++) { %s }'%(i,i,R.randint(1,4),i,body)
    if r<.92 and loop: return 'if (%s) %s;'%(cond(),R.choice(['break','continue']))
    if r<.96: return 'switch (%s & 3) { case 0: %s break; case 1: %s case 2: %s break; }'%(R.choice(G+L),blk(d-1,False),blk(d-1,False),blk(d-1,False))
    return 'h(%s);'%R.choice(L)
def blk(d,loop): return ' '.join(st(d,loop) for _ in range(R.randint(1,3)))
print('int ga, gb, gc, ar[8]; static int sa, sb; long la, lb;\nh(a) { ga = (ga + a) & 511; sb ^= 1; }')
for k in range(3): print('f%d(p0, p1) { int x, y, z, i0, i1, i2, i3; int *q; x = p1; y = 1; z = 2; q = ar; %s return (x + y + z) & 1023; }'%(k,' '.join(st(3,False) for _ in range(5))))
print('main() { int r, i; ga = 100; gb = 200; gc = 300; sa = 400; sb = 500; la = 100000L; lb = 5; for (i = 0; i < 8; i++) ar[i] = i * 3; for (i = 0; i < 3; i++) { r = f0(i, 3); printf("%d ", r); r = f1(i, 5); printf("%d ", r); r = f2(7, i); printf("%d ", r); printf("%d %d %d %d %d %ld %ld\\n", ga, gb, gc, sa, sb, la, lb); } for (i = 0; i < 8; i++) printf("%d ", ar[i]); printf("\\n"); return 0; }')
