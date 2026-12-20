"""Fixtures of the corpus of gld: the objects and archives of sld (setup_seg of ../sld/fixtures.py) and those of its own (gx1 ... gx4,\npsec1, archives, damaged objects), the fixed command lines GFIXED and rnd_gld(n, seed) (a fixed seed)."""
import os
import random
import shutil
import subprocess
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'host', 'recon'))
import corpusc  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
TESTDIR = os.path.join(HERE, '..', 'ld', 'test')
ROOT = None		# the file tree of the original system, EMU the emulator, W the work directory: set by progcfg.py before the use
EMU = None
W = None


def orig(args, cwd, tool='ld'):
    return corpusc.run(['/bin/' + tool] + args, cwd, base=[EMU, '-r', ROOT])



def setup_gld():
    base = os.path.join(W, 'sbase')
    sh = lambda *a: subprocess.run(list(a), cwd=base, check=True, capture_output=True)
    for n, src in (('gx1', 'gx1.o'), ('gx2', 'gx2.o')):
        pass
    orig(['r', 'libgp.a', 'gx2.o', 'gx3.o', 'gx4.o', 'b.o', 'c.o', 'd.o', 'u.o', 'e.o', 'f.o'], base, 'ar')
    shutil.copy(os.path.join(base, 'libgp.a'), os.path.join(base, 'libgq.a'))
    orig(['libgq.a'], base, '../usr/bin/ranlib')
    shutil.copy(os.path.join(base, 'libgq.a'), os.path.join(base, 'libgo.a'))
    t = os.stat(os.path.join(base, 'libgo.a')).st_mtime + 100000      # older than the archive: table out of date
    os.utime(os.path.join(base, 'libgo.a'), (t, t))
    open(os.path.join(base, 'bad1.o'), 'w').write('hello world\n')
    open(os.path.join(base, 'bad2.o'), 'w').close()
    d = bytearray(open(os.path.join(base, 'gx1.o'), 'rb').read())
    d[5] |= 1
    open(os.path.join(base, 'bad3.o'), 'wb').write(d)
    d = bytearray(open(os.path.join(base, 'gx1.o'), 'rb').read())
    d[12:14] = b'\0\0'
    open(os.path.join(base, 'bad4.o'), 'wb').write(d)


GFIXED = [
    '/lib/scrt0.o a2.o b.o c.o d.o u.o /lib/slibc.a', '/lib/scrt0.o a2.o b.o c.o d.o u.o /lib/slibc.a -o t', '/lib/scrt0.o a2.o b.o c.o d.o u.o /lib/slibc.a -s',
    '/lib/scrt0.o a2.o b.o c.o d.o u.o /lib/slibc.a -e start', '/lib/scrt0.o a2.o b.o c.o d.o u.o /lib/slibc.a -t', '/lib/scrt0.o a2.o b.o c.o d.o u.o /lib/slibc.a -M',
    '/lib/scrt0.o a2.o b.o c.o d.o u.o -lc', '/lib/scrt0.o a2.o b.o c.o d.o u.o -L/lib -lc', '/lib/scrt0.o a2.o b.o c.o d.o u.o /lib/slibc.a -w',
    '/lib/scrt0.o a2.o b.o c.o e.o f.o d.o u.o /lib/slibc.a', '/lib/scrt0.o a2.o b.o c.o e.o f.o d.o u.o /lib/slibc.a -w', 'a2.o b.o c.o d.o u.o', 'a2.o b.o',
    '-e nosuch a2.o b.o c.o d.o u.o', 'nosuch.o', '-q a2.o', '-o', '-e', '-L', 'gx1.o gx2.o', 'gx2.o gx1.o', 'gx1.o gx2.o gx3.o', 'gx1.o gx3.o gx2.o',
    'gx1.o gx2.o gx3.o -w', 'gx1.o gx2.o gx4.o', 'gx1.o gx2.o gx3.o gx4.o', 'gx4.o gx3.o gx1.o -e _x4', 'gx4.o gx3.o gx1.o -e _xd', 'psec1.o', 'gx1.o gx2.o -o',
    'gx1.o gx2.o -lnone', 'gx1.o gx2.o -sl', 'gx1.o gx2.o -L/usr', 'gx1.o gx2.o -Lx', 'gx1.o gx2.o -Zq', 'gx1.o gx2.o -e _gx1 -s', 'gx3.o gx3.o',
    'gx1.o libgp.a', 'gx1.o libgq.a', 'gx1.o libgo.a', 'gx1.o libs1.a', 'gx1.o libgp.a -M', 'gx1.o libgq.a -M', 'gx1.o libgo.a -M',
    'gx4.o gx1.o libgq.a gx3.o', 'gx4.o gx1.o libgq.a gx3.o -w', 'gx4.o gx1.o libgp.a gx3.o', 'a2.o libgp.a', 'a2.o libgq.a', 'a2.o libs1.a libgp.a',
    '/lib/scrt0.o a2.o libgq.a /lib/slibc.a', '/lib/scrt0.o a2.o libs1.a /lib/slibc.a -M',
    'bad1.o', 'bad2.o', 'bad3.o gx2.o', 'bad4.o gx2.o',
]


# sources for what those of ld do not have: references of 12 and 16 bits to a near, a far and another module, short addresses, commons of several
# sizes, the names that gld defines, many sections, a library member for each
OWNSRC = {
    'h1.s': ' .seg\n .psec c1\n .code\n .extern _h2, _h3, _hd\n_h1:: calr _h2\n ldr r2,_h3\n ldar rr4,_h2\n ld r1,_h3\n ldl rr2,|_hd|\n ldb rl1,|_hd+1|\n ret\n',
    'h2.s': ' .seg\n .psec c1\n .code\n_h2:: .=.+100\n_h3:: ret\n .psec d1\n .data\n_hd:: .extern _h1\n .word 1\n .long _h1\n',
    'h3.s': ' .seg\n .psec c1\n .code\n .=.+5000\n ret\n',
    'h4.s': ' .seg\n .psec other\n .code\n_h2:: ret\n_h3:: ret\n_hd:: ret\n',
    'k1.s': ' .comm 10,_k1\n .comm 2,_k2\n .psec pp\n .data\n .word _k1\n .extern _etext, _edata, _end\n .long _etext\n .long _edata\n .long _end\n',
    'k2.s': ' .comm 100,_k1\n .comm 1,_k2\n .comm 60000,_k3\n',
    'k3.s': ' .psec pp\n .data\n_k1:: .word 5\n_end:: .word 6\n_etext:: .word 7\n',
    'k4.s': ' .comm 60000,_k4\n .comm 60000,_k5\n .comm 60000,_k6\n',
    'v1.s': '_v1 := 5\n .psec pp\n .code\n ld r1,#_v1\n_vabs:: ret\n .bss\n_vb:: .=.+300\n',
    'n1.s': '_n1:: ld r1,_n2\n .extern _n2\n ret\n',
    'w1.s': ' .psec w\n .code\n .=.+60000\n .psec w2\n .data\n .=.+50000\n .psec w3\n .bss\n .=.+50000\n',
    'w2.s': ' .psec w4\n .code\n .=.+40000\n .psec w5\n .data\n .=.+40000\n .psec w6\n .bss\n .=.+40000\n',
}
OWN = [
    'h1.o h2.o', 'h1.o h3.o h2.o', 'h1.o h4.o', 'h4.o h1.o', 'h2.o h1.o -M', 'h2.o h3.o h1.o', 'h1.o', 'k1.o', 'k1.o k2.o', 'k2.o k1.o -t', 'k1.o k2.o k3.o -t', 'k3.o k1.o', 'k1.o k2.o -s',
    'k2.o k4.o', 'k2.o k4.o -M', 'v1.o', 'v1.o v1.o', 'v1.o -t -M -w', 'n1.o', 'n1.o v1.o', 'w1.o', 'w1.o w2.o', 'w1.o w2.o w1.o -w', 'h1.o libown.a', 'libown.a h1.o', 'k1.o libown.a -t',
    '-u _x h1.o h2.o', '-x -X -z -i h2.o', '-tsMw h2.o', '-e _h2 h2.o', '-e _hd h2.o', '-o /nodir/t h2.o', '-L/lib -L/usr/lib -L. h2.o -lown', '-L. -t h1.o -lown',
    ' '.join('-L/d%d' % i for i in range(30)) + ' h2.o', '-l', '-lown h1.o -L.', 'h2.o -o', 'a.c', 'cut.o', '-o t -o t2 h2.o', 'h2.o ' * 12, 'h2.o ' * 12 + '-w',
]
# what gld leaves undefined or takes from the machine: no object, an archive cut off, a directory (not for the host program)
OWNUNDEF = ['-o t', '', '-t', 'cutlib.a', 'h1.o cutlib.a', 'sub']


def setup_own():
    """the objects of OWN (cas), the library of them and damaged files, in sbase"""
    base = os.path.join(W, 'sbase')
    for n, t in OWNSRC.items():
        open(os.path.join(base, n), 'w').write(t if n == 'n1.s' or t.startswith(' .seg') else ' .seg\n' + t)
        r = orig(['-o', n[:-2] + '.o', n], base, 'cas')
        if not os.path.exists(os.path.join(base, n[:-2] + '.o')):
            sys.exit('%s failed: %s' % (n, r.stderr.decode()))
    orig(['r', 'libown.a', 'h2.o', 'h3.o', 'k2.o', 'k3.o', 'v1.o'], base, 'ar')
    good = open(os.path.join(base, 'h2.o'), 'rb').read()
    open(os.path.join(base, 'cut.o'), 'wb').write(good[:-25])
    open(os.path.join(base, 'cutlib.a'), 'wb').write(open(os.path.join(base, 'libown.a'), 'rb').read()[:200])
    os.makedirs(os.path.join(base, 'sub'), exist_ok=True)


def rnd_gld(n, seed):
    random.seed(seed)
    objs = ['gx1.o', 'gx2.o', 'gx3.o', 'gx4.o', 'a2.o', 'b.o', 'c.o', 'd.o', 'e.o', 'f.o', 'u.o']
    libs = ['libgp.a', 'libgq.a', 'libgo.a', 'libs1.a', '/lib/slibc.a']
    for _ in range(n):
        args = ['/lib/scrt0.o'] if random.random() < 0.6 else []
        args += [random.choice(objs) if random.random() < 0.7 else random.choice(libs) for _ in range(random.randint(1, 6))]
        if random.random() < 0.5:
            args.append('/lib/slibc.a')
        for o in ('-s', '-w', '-t', '-M'):
            if random.random() < 0.1:
                args.insert(random.randint(0, len(args)), o)
        if random.random() < 0.15:
            args += ['-e', random.choice(['start', '_x1', '_xd', '_main', '_x4'])]
        yield args
