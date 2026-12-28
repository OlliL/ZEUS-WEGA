"""The command lines of the corpus of gld; the files they work on: objects/trees/gld (mktrees.py)"""
import random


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
OWN = [
    'h1.o h2.o', 'h1.o h3.o h2.o', 'h1.o h4.o', 'h4.o h1.o', 'h2.o h1.o -M', 'h2.o h3.o h1.o', 'h1.o', 'k1.o', 'k1.o k2.o', 'k2.o k1.o -t', 'k1.o k2.o k3.o -t', 'k3.o k1.o', 'k1.o k2.o -s',
    'k2.o k4.o', 'k2.o k4.o -M', 'v1.o', 'v1.o v1.o', 'v1.o -t -M -w', 'n1.o', 'n1.o v1.o', 'w1.o', 'w1.o w2.o', 'w1.o w2.o w1.o -w', 'h1.o libown.a', 'libown.a h1.o', 'k1.o libown.a -t',
    '-u _x h1.o h2.o', '-x -X -z -i h2.o', '-tsMw h2.o', '-e _h2 h2.o', '-e _hd h2.o', '-o /nodir/t h2.o', '-L/lib -L/usr/lib -L. h2.o -lown', '-L. -t h1.o -lown',
    ' '.join('-L/d%d' % i for i in range(30)) + ' h2.o', '-l', '-lown h1.o -L.', 'h2.o -o', 'a.c', 'cut.o', '-o t -o t2 h2.o', 'h2.o ' * 12, 'h2.o ' * 12 + '-w',
]
# what gld leaves undefined or takes from the machine: no object, an archive cut off, a directory (not for the host program)
OWNUNDEF = ['-o t', '', '-t', 'cutlib.a', 'h1.o cutlib.a', 'sub']


# trees/gldrel (ldtrees.py, setup_rel): relative and short references (issue #113), long names in a table of contents (#111), rejected members before
# the first object (#112), a big section (#114), -L with an l, o or e in it (#110)
OK = 'expect: exit 0'
REL = [
    ('r1.o r2.o', OK), ('r2.o r1.o', OK), ('r1.o far.o r2.o', 'expect: output contains "relativ adress(12) to large"'),
    ('r1.o rd.o', 'expect: output contains "to another segment"'), ('si.o', OK), ('si.o si.o', OK), ('far.o si.o', 'expect: output contains "offset too large"'),
    ('ri.o', 'expect: output contains "relative address of another section"'), ('m.o liblong.a', OK), ('liblong.a m.o', 'expect: exit 4'),
    ('liblong.a', 'expect: output contains "nothing to load"'), ('liblong.a liblong.a m.o liblong.a', OK), ('big.o', OK), ('big.o big.o -w', OK),
    ('m.o -L/usr/lib -L./nodir -L/z/bin/lib liblong.a', OK), ('-L/usr/lib -L/foo -o t m.o liblong.a', OK),
]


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
