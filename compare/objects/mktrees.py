#!/usr/bin/env python3
"""mktrees.py ROOT OUT: the prepared directories of the corpora of size, nm, strip, ranlib (OUT/binutils), ld, sld and gld (OUT/ld, sld, gld), made once
(increment 301): with cc, scc, cas, ar, ranlib, strip, ld below ROOT (an installed tree of 3.3) and the small libc of out/ in the place of its libraries.
What is made does not depend on the day and the user: the dates and owners in the archives are set to fixed ones. Needs make.sh first."""
import glob
import importlib.util
import os
import shutil
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.realpath(os.path.join(HERE, '..', '..'))
DATE = 600000000
NS, SEG = os.path.join(HERE, 'out', 'ns'), os.path.join(HERE, 'out', 'seg')


def ar_fix(p):
    """the headers of an archive (name 14, date 4, uid 1, gid 1, mode 2, size 4): a fixed date and owner"""
    d = bytearray(open(p, 'rb').read())
    if d[:2] != b'\xff\x65':
        return
    o = 2
    while o + 26 <= len(d):
        d[o + 14:o + 18] = DATE.to_bytes(4, 'big')
        d[o + 18:o + 20] = b'\3\3'
        n = int.from_bytes(d[o + 22:o + 26], 'big')
        o += 26 + n + (n & 1)
    open(p, 'wb').write(d)


def load(path):
    s = importlib.util.spec_from_file_location('m_' + path.replace('/', '_').replace('.', '_'), path)
    m = importlib.util.module_from_spec(s)
    s.loader.exec_module(m)
    return m


def main(root, out):
    w = tempfile.mkdtemp(prefix='mktrees.')
    try:
        r = os.path.join(w, 'root')
        os.makedirs(r)
        for d in ('bin', 'lib', 'usr/bin', 'usr/include'):
            shutil.copytree(os.path.join(root, d), os.path.join(r, d), symlinks=True, ignore=shutil.ignore_patterns('lib*.a', 'slib*.a'))
        for d in ('tmp', 'usr/tmp', 'dev', 'etc', 'usr/lib'):
            os.makedirs(os.path.join(r, d), exist_ok=True)
        if os.path.exists(os.path.join(root, 'zeus')):	# which system the emulator takes it for
            shutil.copy(os.path.join(root, 'zeus'), r)
        for a, b in ((NS + '/crt0.o', 'crt0.o'), (NS + '/libc.a', 'libc.a'), (SEG + '/crt0.o', 'scrt0.o'), (SEG + '/slibc.a', 'slibc.a')):
            p = os.path.join(r, 'lib', b)
            if os.path.exists(p):
                os.remove(p)
            shutil.copy(a, p)
        os.environ['WEGA_ROOT'] = r
        os.environ['TZ'] = 'GMT0'
        sys.path.insert(0, os.path.join(REPO, 'host', 'recon'))
        import corpusc
        assert os.path.realpath(corpusc.root()) == os.path.realpath(r), corpusc.root()
        fx = load(os.path.join(HERE, 'ldtrees.py'))
        fx.ROOT, fx.EMU = r, corpusc.emu()
        for n, l in (('ld', ['setup']), ('sld', ['setup_seg']), ('gld', ['setup_seg', 'setup_gld', 'setup_own']),
                     ('gldrel', ['setup_rel'])):
            fx.W = d = os.path.join(w, n)
            os.makedirs(d)
            for f in l:
                getattr(fx, f)()
            if n == 'gld':	# its table is out of date (casefile.py, Tree)
                open(os.path.join(d, 'sbase', '.late'), 'w').write('libgo.a\n')
            put(os.path.join(d, 'base' if n == 'ld' else 'sbase'), os.path.join(out, n))
        load(os.path.join(HERE, 'bintree.py')).build(os.path.join(w, 'b'), NS, SEG, lambda a, cwd: corpusc.run(a, cwd, 300))
        put(os.path.join(w, 'b'), os.path.join(out, 'binutils'))
    finally:
        shutil.rmtree(w, ignore_errors=True)


def put(d, to):
    for p in glob.glob(d + '/**/*', recursive=True):
        if os.path.isfile(p):
            ro = not os.access(p, os.W_OK)
            if not ro:
                ar_fix(p)
    shutil.rmtree(to, ignore_errors=True)
    shutil.copytree(d, to)
    n = [os.path.getsize(p) for p in glob.glob(to + '/**/*', recursive=True) if os.path.isfile(p)]
    print('%s: %d files, %d KB' % (os.path.basename(to), len(n), sum(n) // 1024))


main(*[os.path.abspath(a) for a in sys.argv[1:3]])
