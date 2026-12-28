"""The cases of the corpora of the passes of the compilers (cpp, cparse, scparse, gopt, codgen, scodgen, popt, spopt, cas, as, plzsys, plzcg): the checked in
inputs of compare/compiler/PASS (made for the branches of the pass, increment 301), with the options of PASS/runs. A C file goes through the passes in front of
the pass in the case itself, all of the system built; only what the pass under test writes is left for the result: every run under a name of its own, NN.FILE.
PASS/loops: FILE LEVEL ...: gopt never ends on it with these levels. PASS/skip: runs whose result the program leaves undefined (FILE, pass, arguments); no case for them."""
import glob
import os
import shutil

SET = os.environ.get('CORPUS_COMPILER') or os.path.dirname(os.path.abspath(__file__))
HDR = ('Makefile',)


def lines(p):
    return [l.split() for l in open(p, encoding='latin-1').read().split('\n') if l.strip()] if os.path.exists(p) else []


def skips(name):
    return {(l[0], l[1], ' '.join(l[2:])) for l in ([w for w in x.replace('\t', ' ').split(' ') if w] for x in
            (open(os.path.join(SET, name, 'skip'), encoding='latin-1').read().split('\n') if os.path.exists(os.path.join(SET, name, 'skip')) else [])) if len(l) > 2}


def prepare(src, work, to=None):
    shutil.copyfile(src, os.path.join(work, to or os.path.basename(src)))
    for h in glob.glob(os.path.join(os.path.dirname(src), '*.h')):
        shutil.copyfile(h, os.path.join(work, os.path.basename(h)))
    if os.path.isdir(os.path.join(os.path.dirname(src), 'sub')):
        shutil.copytree(os.path.join(os.path.dirname(src), 'sub'), os.path.join(work, 'sub'))
    if b'#include' in open(src, 'rb').read():
        shutil.copytree(os.path.join(SET, 'include'), os.path.join(work, 'include'))
    return True


class Prep:
    """prepare for a file (the key of the store: the contents of the directory)"""
    def __init__(self, src, to=None):
        import hashlib
        self.src, self.to = src, to
        h = hashlib.sha1(open(src, 'rb').read())
        for p in sorted(glob.glob(os.path.dirname(src) + '/*.h') + glob.glob(os.path.dirname(src) + '/sub/*') + glob.glob(SET + '/include/**/*', recursive=True)):
            if os.path.isfile(p):
                h.update(open(p, 'rb').read())
        self.__name__ = 'compiler %s %s %s' % (os.path.basename(src), to, h.hexdigest())

    def __call__(self, src, work):
        return prepare(self.src, work, self.to)


class Text:
    """the text of a case: quiet() runs a pass in front, test() the one under test and names its files"""
    def __init__(self, pas, name, skip):
        self.t, self.n, self.pas, self.name, self.skip = [], 0, pas, name, skip

    def quiet(self, path, args, inp=None, out=None):
        self.t.append("step: /bin/sh -c '%s %s%s%s'" % (path, args, ' < ' + inp if inp else '', ' > ' + out if out else ''))

    def host(self, l):
        self.t.append('host: ' + l)

    def test(self, args, inp=None, files=()):
        if (self.name, self.pas, args) in self.skip or (self.name, self.pas.lstrip('s'), args) in self.skip:
            return
        self.t.append('step: %s %s' % (self.pas, args))
        if inp:
            self.t.append('stdin: ' + inp)
        if files:
            self.host('for f in %s; do test ! -f $f || mv $f %02d.$f; done' % (' '.join(files), self.n))
        self.n += 1

    def text(self, rm=()):
        return '\n'.join(self.t + (['host: rm -rf ' + ' '.join(rm)] if rm else [])) + '\n'


GEN = ('t.i', 'x.*', 'y.*', 'o.s', 'include', 'sub', '*.h')


def c_case(pas, src, runs, skip):
    seg = pas in ('scparse', 'scodgen', 'spopt', 'sgopt')
    kind = pas[1:] if seg else pas
    n = os.path.basename(src)
    s = 's' if seg else ''
    x = Text('gopt' if kind == 'gopt' else pas, n, skip)
    loops = [int(v) for l in lines(os.path.join(os.path.dirname(src), 'loops')) if l[0] == n for v in l[1:]]
    mine = [' '.join(r[2:]) for r in runs if r[0] == n and r[1] == kind]
    if kind == 'cpp':
        for a in mine:
            x.test(a, n)
        x.test('-I. -Iinclude %s t.i' % n, None, ('t.i',))
        return x.text(('include', 'sub', '*.h'))
    x.quiet('/lib/cpp', '-I. -Iinclude %s t.i' % n)
    if kind == 'cparse':
        for a in mine:
            x.test(a + ' -E y', 't.i', ('y.I', 'y.D', 'y.S'))
        x.test('-E x', 't.i', ('x.I', 'x.D', 'x.S'))
        return x.text(('t.i', 'include', 'sub', '*.h'))
    x.quiet('/lib/%scparse' % s, '-E x', 't.i')
    if kind == 'gopt':
        z = '-Z ' if seg else ''
        for a in mine:
            x.test('%s%s -E x' % (z, a))
        for lv in [v for v in range(1, 6) if v not in loops]:
            x.test('%s-%d -E x' % (z, lv))
        return x.text(GEN)
    if kind == 'codgen':
        for a in mine:
            x.test(a + ' -E x', 'x.I')
    x.host('cp x.I x.I0')
    for lv in [v for v in ((0, 3) if kind == 'popt' else (0, 1, 3, 5)) if v not in loops]:
        if lv:
            x.quiet('/lib/gopt', '%s-%d -E x' % ('-Z ' if seg else '', lv), None, 'x.G')
            x.host('mv x.G x.I')
        r = '-R ' if lv in (3, 5) else ''
        if kind == 'codgen':
            x.test(r + '-E x', 'x.I')
        else:
            x.quiet('/lib/%scodgen' % s, r + '-E x', 'x.I', 'o.s')
            for a in mine + ['']:
                x.test((a + ' o.s p.s').strip(), None, ('p.s',))
        x.host('cp x.I0 x.I')
    return x.text(GEN)


def ir_case(pas, src, skip):
    """the intermediate code of codgen: SEG FLAGS, then x.I, x.D and x.S (hexadecimal) behind lines @D and @S; no C source makes it"""
    n = os.path.basename(src)
    h = open(src, encoding='latin-1').readline().split()
    if (h[0] == '1') != (pas == 'scodgen'):
        return None
    x = Text(pas, n, skip)
    x.host("python3 -c 'import sys; h, t = open(sys.argv[1], encoding=\"latin-1\").read().split(\"\\n\", 1); i, t = t.split(\"@D\\n\", 1); d, y = t.split(\"@S\\n\", 1); "
           "[open(\"x.\" + e, \"wb\").write(v) for e, v in ((\"I\", i.encode(\"latin-1\")), (\"D\", d.encode(\"latin-1\")), (\"S\", bytes.fromhex(y)))]' %s" % n)
    x.test(' '.join(h[1:] + ['-E x']), 'x.I')
    return x.text(('x.?',))


def s_case(pas, src, runs, skip):
    n = os.path.basename(src)
    x = Text(pas, n, skip)
    b = n[:-2]
    if pas == 'cas':
        out = ('x.o', b + '.o', 'a.out') + tuple(b + e for e in ('.l', '.i'))
        x.test('-u -o x.o ' + n, None, out)
        for r in runs:
            if r[0] == n:
                a = ' '.join(n if w == '@' else w for w in r[2:])
                x.test(a, None if '@' in r else n, out)
    elif pas == 'as':
        out = ('t.o', 'z.o', 't.l', 'dstr')
        x.test('-u -f -l -o t.o t.s', None, out)
        x.test('-u -f -z -o z.o t.s', None, out)
        for r in runs:
            if r[0] == n:
                x.test(' '.join('t.s' if w == '@' else w for w in r[2:]), None, out)
    else:	# popt
        x.test('%s p.s' % n, None, ('p.s',))
        x.test('-l %s p.s' % n, None, ('p.s',))
    return x.text()


def p_case(pas, src, runs, skip):
    n = os.path.basename(src)
    x = Text(pas, n, skip)
    mine = [' '.join('t.p' if w == '@' else w for w in r[2:]) for r in runs if r[0] == n and r[1] == pas]
    if pas == 'plzsys':
        for t, o in (('u8000ns', 'n'), ('u8000s', 's'), ('u80', 'z')):
            x.test('-t %s -l -e -o %s.z t.p' % (t, o), None, (o + '.z', 't.l', 't.e'))
        for a in mine:
            x.test(a, None, ('t.z', 'n.z', 's.z', 'z.z', 'u.z', 'v.z', 't.l', 't.e', 't.o'))
        return x.text()
    for t, o in (('u8000ns', 'n'), ('u8000s', 's')):
        x.quiet('/usr/bin/plzsys', '-t %s -o %s.z t.p' % (t, o))
    for o in 'ns':	# no module: there is nothing to compile
        for a in ('-l -o %s.out %s.z' % (o, o), '-t -l -s -o %s2.out %s.z' % (o, o)):
            x.test(a, None, (o + '.out', o + '2.out', o + '.l', 't.out'))
    for a in mine:
        x.test(a, None, ('n.out', 's.out', 't.out', 'n.l', 's.l', 'a.out'))
    return x.text(('n.z', 's.z'))


def generate(g, pas, pre=''):
    """the cases of the pass PAS; pre: case lines in front (machine:, env:)"""
    kind = pas if pas in ('cas', 'plzsys', 'plzcg', 'cpp', 'as') else pas.lstrip('s') if pas != 'spopt' else 'popt'
    d = os.path.join(SET, kind)
    runs, skip = lines(os.path.join(d, 'runs')), skips(kind)
    for f in sorted(os.listdir(d)):
        src, to, t = os.path.join(d, f), None, None
        if f.endswith('.c'):
            t = c_case(pas, src, runs, skip)
        elif f.endswith('.ir'):
            t = ir_case(pas, src, skip)
        elif f.endswith('.s'):
            t, to = s_case(pas, src, runs, skip), 't.s' if pas == 'as' else None
        elif f.endswith('.p'):
            t, to = p_case(pas, src, runs, skip), 't.p'
        if t and ('step: ' + ('gopt' if pas == 'sgopt' else pas) + ' ') in t:
            yield g.case(None, Prep(src, to), pre + t, name=f.replace('.', '_') + ('_seg' if pas == 'sgopt' else ''), sources=[])
