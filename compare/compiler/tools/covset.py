#!/usr/bin/env python3
"""covset.py - the set of sources that covers the passes of the compiler (increment 305)

  covset.py add PASS FILE...       keep in PASS/ those of the files that reach a branch of PASS nothing in PASS/ reaches
  covset.py report [PASS...]       branches and lines of every pass reached by the files of its own directory (gcov)
  covset.py missing PASS [FUNC]    without FUNC: the functions with the most missing branches; with it its lines
  covset.py fuzz PASS SECONDS SEED generated programs (gen.py): the smallest that reach something new are kept
  covset.py min PASS               drop the files of PASS/ the others make superfluous

A directory of a pass holds .c (or .s for cas) files; PASS/runs: more runs of a file, `FILE PASS ARGS`. A .c file goes through cpp,
cparse, gopt -1 to -5, codgen, popt, both segmented and not. The passes are those of host/, built with --coverage in ../build: copies of
host/cc, host/cas, host/PLZ, host/tools/lib and host/tools/paths.sh (as tools/) there, every one made with CFLAGS='-O0 --coverage -w
-std=gnu99' (cas: -funsigned-char, the passes of cc: -fsigned-char) and LDFLAGS=--coverage. Work on a copy of compare/compiler: fuzz and min
change the directories of the passes; seeds 1 to 26, 31515 and 31516 are used."""
import shlex, collections, glob, gzip, json, os, pickle, re, shutil, struct, subprocess, sys, tempfile, time
from concurrent.futures import ThreadPoolExecutor
TOP = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REPO = os.path.realpath(os.path.join(os.path.dirname(os.path.abspath(sys.argv[0])), '..', '..', '..'))
B = TOP + '/build'
JOBS = int(os.environ.get('JOBS', 5))
PASSES = ('cpp', 'cparse', 'codgen', 'popt', 'gopt', 'cas', 'as', 'plzsys', 'plzcg')
INC = os.environ.get('COV_INC') or TOP + '/include'
SHM = tempfile.mkdtemp(prefix='covset', dir='/dev/shm')
BIN = {'cpp': 'cc/cpp/cpp', 'cparse': 'cc/cparse/cparse', 'scparse': 'cc/cparse/scparse', 'codgen': 'cc/codgen/codgen', 'scodgen': 'cc/codgen/scodgen',
       'popt': 'cc/popt/popt', 'spopt': 'cc/popt/spopt', 'gopt': 'cc/gopt/gopt', 'cas': 'cas/cas',
       'as': 'PLZ/z8000/plzasm/plzasmz8000', 'plzsys': 'PLZ/sys/plzsys', 'plzcg': 'PLZ/z8000/plzcg/plzcgz8000'}


GRAPH = {}


def graph(k):
    """{function: [(arc, ((counter, sign), ...))]}: every branch of the .gcno as a sum of the counters of the .gcda (gcov's solve_flow_graph)"""
    if k in GRAPH:
        return GRAPH[k]
    b = open(B + '/' + k + '.gcno', 'rb').read()
    i = b.find(struct.pack('<I', 0x01000000), 16)
    if i < 0:	# only data
        return GRAPH.setdefault(k, {})
    fns, cur = {}, None
    while i + 8 <= len(b):
        tag, n = struct.unpack_from('<Ii', b, i)
        i += 8
        if tag == 0x01000000:
            cur = fns.setdefault(struct.unpack_from('<I', b, i)[0], [])
        elif tag == 0x01430000:
            v = struct.unpack_from('<%dI' % (n // 4), b, i)
            cur += [(v[0], v[j], v[j + 1]) for j in range(1, len(v), 2)]
        i += max(n, 0)
    out = {}
    for ident, arcs in fns.items():
        val, c = {}, 0
        ins, outs = collections.defaultdict(list), collections.defaultdict(list)
        for x, (s, d, fl) in enumerate(arcs):
            ins[d].append(x); outs[s].append(x)
            if not fl & 1:
                val[x] = {c: 1}; c += 1
        todo = [y for y in set(ins) | set(outs) if y > 1]
        while todo:
            again = []
            for y in todo:
                un = [x for x in ins[y] + outs[y] if x not in val]
                if len(un) == 1:
                    u = un[0]; r = {}
                    sg = 1 if u in ins[y] else -1
                    for side, q in ((outs[y], sg), (ins[y], -sg)):
                        for x in side:
                            if x != u:
                                for e, m in val[x].items():
                                    r[e] = r.get(e, 0) + q * m
                    val[u] = {e: m for e, m in r.items() if m}
                elif un:
                    again.append(y)
            if len(again) == len(todo):
                break
            todo = again
        br = []
        for y, o in outs.items():
            o = [x for x in o if not arcs[x][2] & 2]
            if len(o) > 1:
                br += [(x, tuple(val[x].items())) for x in o if x in val]
        out[ident] = br
    GRAPH[k] = out
    return out


def features(prefix, only=None):
    """the branches taken: (gcda, function, arc)"""
    r = set()
    base = prefix + B + '/'
    for d, _, fs in os.walk(base):
        for f in fs:
            if not f.endswith('.gcda'):
                continue
            k = os.path.relpath(d + '/' + f, base)[:-5]
            if only and only not in passof(k) or k.endswith('exedir'):
                continue
            g = graph(k)
            b = open(d + '/' + f, 'rb').read()
            i, fn = 16, 0
            while i + 8 <= len(b):
                tag, n = struct.unpack_from('<Ii', b, i)
                i += 8
                if tag == 0x01000000 and n > 0:
                    fn = struct.unpack_from('<I', b, i)[0]
                elif tag == 0x01a10000 and n > 0:
                    v = struct.unpack_from('<%dQ' % (n // 8), b, i)
                    for x, e in g.get(fn, ()):
                        if sum(v[c] * m for c, m in e):
                            r.add((k, fn, x))
                if tag == 0:
                    break
                i += max(n, 0)
    return r


def passof(k):
    p = k.split('/')
    if p[0] == 'PLZ':
        return {'plzasm': 'as', 'sys': 'plzsys'}.get(p[-2], p[-2])
    return 'cas' if p[0] == 'cas' else p[1]


def skips():
    """the runs of the lists skip.PASS (verify.py): FILE, pass, arguments"""
    return {tuple(l.rstrip('\n').split('\t')[:3]) for g in glob.glob(TOP + '/tools/skip.*') for l in open(g)}


SKIP = skips()


class Chain:
    """one file through the passes in a directory of its own; the counters below prefix"""
    inc = INC

    def __init__(self, path, prefix, passes=None, runs=(), limit=5):
        self.w = tempfile.mkdtemp(dir=SHM)
        self.env = {'GCOV_PREFIX': prefix, 'PATH': '/usr/bin:/bin', 'WEGA_ROOT': '/nonexistent'}
        self.bad = []
        self.limit = limit
        self.passes = passes
        self.name = os.path.basename(path)
        try:
            shutil.copy(path, self.w)
            for x in glob.glob(os.path.dirname(path) + '/*.h'):
                shutil.copy(x, self.w)
            if os.path.isdir(os.path.dirname(path) + '/sub'):
                shutil.copytree(os.path.dirname(path) + '/sub', self.w + '/sub')
            n = os.path.basename(path)
            mine = [r for r in runs if r[0] == n]
            (self.plzasm if passes == ('as',) else self.plz if n.endswith('.p') else self.asm if n.endswith('.s') else self.ir if n.endswith('.ir') else self.c)(n, mine)
        finally:
            shutil.rmtree(self.w, ignore_errors=True)

    def want(self, p):
        return self.passes is None or p in self.passes

    def run(self, p, args, inp=None, out=None):
        env = self.env
        if (self.name, p, ' '.join(args).replace(INC, 'include')) in SKIP:	# host and original differ (undefined): it does not count
            env = dict(env, GCOV_PREFIX=self.w + '/.nocount')
        try:
            with open(os.path.join(self.w, inp) if inp else '/dev/null', 'rb') as i, open(os.path.join(self.w, out) if out else '/dev/null', 'wb') as o:
                r = subprocess.run([B + '/' + BIN[p]] + args, cwd=self.w, env=env, stdin=i, stdout=o, stderr=subprocess.PIPE, timeout=self.limit)
            if r.returncode:
                self.bad.append((p, ' '.join(args), r.returncode, r.stderr[-100:]))
            return r.returncode == 0
        except subprocess.TimeoutExpired:
            self.bad.append((p, ' '.join(args), 'timeout', b''))
            return False

    def c(self, n, runs):
        # cpp
        for r in runs:
            if r[1] == 'cpp':
                self.run('cpp', list(r[2:]), n)
        if not self.run('cpp', ['-I.', '-I' + self.inc, n, 't.i']) or not (self.want('cparse') or self.want('codgen') or self.want('gopt') or self.want('popt')):
            return
        for s in ('', 's'):
            for r in runs:
                if r[1] == 'cparse':
                    self.run(s + 'cparse', list(r[2:]) + ['-E', 'y'], 't.i', 'y.out')
            if not self.run(s + 'cparse', ['-E', 'x'], 't.i') or not (self.want('codgen') or self.want('gopt') or self.want('popt')):
                continue
            for r in runs:
                if r[1] == 'gopt':
                    self.run('gopt', (['-Z'] if s else []) + list(r[2:]) + ['-E', 'x'])
                if r[1] == 'codgen':
                    self.run(s + 'codgen', list(r[2:]) + ['-E', 'x'], 'x.I', 'r.s')
            for lv in range(6):
                inp = 'x.I'
                if lv:
                    if self.passes == ('popt',) and lv not in (3,) or self.passes == ('codgen',) and lv in (2, 4):
                        continue
                    if not self.run('gopt', (['-Z'] if s else []) + ['-%d' % lv, '-E', 'x'], None, 'g.I'):
                        if self.bad[-1][2] == 'timeout':
                            break
                        continue
                    inp = 'g.I'
                    if not (self.want('codgen') or self.want('popt')):
                        continue
                if lv:	# D and S of x stay
                    os.rename(self.w + '/x.I', self.w + '/x.I0'); os.rename(self.w + '/g.I', self.w + '/x.I'); inp = 'x.I'
                ok = self.run(s + 'codgen', (['-R'] if lv in (3, 5) else []) + ['-E', 'x'], inp, 'o.s')
                if lv:
                    os.rename(self.w + '/x.I0', self.w + '/x.I')
                if ok and self.want('popt'):
                    for r in runs:
                        if r[1] == 'popt':
                            self.run(s + 'popt', list(r[2:]) + ['o.s', 'p.s'])
                    self.run(s + 'popt', ['o.s', 'p.s'])

    def ir(self, n, runs):
        """the intermediate code of codgen: SEG FLAGS, then x.I, x.D and x.S (hexadecimal) behind lines @D and @S"""
        h, t = open(self.w + '/' + n, encoding='latin-1').read().split('\n', 1)
        i, t = t.split('@D\n', 1); d, y = t.split('@S\n', 1)
        for e, v in (('I', i.encode('latin-1')), ('D', d.encode('latin-1')), ('S', bytes.fromhex(y))):
            open(self.w + '/x.' + e, 'wb').write(v)
        h = h.split()
        self.run(('s' if h[0] == '1' else '') + 'codgen', h[1:] + ['-E', 'x'], 'x.I', 'o.s')

    def plzasm(self, n, runs):
        shutil.move(self.w + '/' + n, self.w + '/t.s')
        for a in (['-u', '-f', '-l', '-o', 't.o', 't.s'], ['-u', '-f', '-z', '-o', 'z.o', 't.s']):
            self.run('as', a)
        for r in runs:
            self.run('as', ['t.s' if a == '@' else a for a in r[2:]])

    def plz(self, n, runs):
        shutil.move(self.w + '/' + n, self.w + '/t.p')
        for t, o in (('u8000ns', 'n'), ('u8000s', 's'), ('u80', 'z')):
            if t == 'u80' and not self.want('plzsys'):
                continue
            ok = self.run('plzsys', ['-t', t, '-l', '-e', '-o', o + '.z', 't.p'])
            if ok and t != 'u80' and self.want('plzcg'):
                self.run('plzcg', ['-l', '-o', o + '.out', o + '.z'])
                self.run('plzcg', ['-t', '-l', '-s', '-o', o + '2.out', o + '.z'])
        for r in runs:
            if r[1] in self.passes:
                self.run(r[1], ['t.p' if a == '@' else a for a in r[2:]])

    def asm(self, n, runs):
        if self.want('cas'):
            self.run('cas', ['-u', '-o', 'x.o', n])
            for r in runs:
                if r[1] == 'cas':
                    self.run('cas', [n if a == '@' else a for a in r[2:]], None if '@' in r else n)
        if self.want('popt'):
            for s in ('', 's'):
                self.run(s + 'popt', [n, 'p.s'])
                self.run(s + 'popt', ['-l', n, 'p.s'])


def runs_of(p):
    try:
        return [tuple(shlex.split(l)) for l in open('%s/%s/runs' % (TOP, p)) if l.strip() and l[0] != '#']
    except OSError:
        return []


def one(path, p, runs=(), limit=5):
    d = tempfile.mkdtemp(dir=SHM)
    try:
        c = Chain(path, d, (p,), runs, limit)
        return features(d, p), c.bad
    finally:
        shutil.rmtree(d, ignore_errors=True)


def files(p):
    return sorted(f for f in glob.glob('%s/%s/*.[cs]' % (TOP, p)) + glob.glob('%s/%s/*.ir' % (TOP, p)) + glob.glob('%s/%s/*.p' % (TOP, p)))


CACHE = lambda p: '%s/tools/.%s.pickle' % (TOP, p)


def state(p):
    """file -> its counters, those of files changed or new made now"""
    try:
        old = pickle.load(open(CACHE(p), 'rb'))
    except Exception:
        old = {}
    rs = runs_of(p)
    new, todo = {}, []
    for f in files(p):
        n = os.path.basename(f)
        k = (open(f, 'rb').read(), tuple(r for r in rs if r[0] == n))
        if n in old and old[n][0] == k:
            new[n] = old[n]
        else:
            todo.append((n, f, k))
    with ThreadPoolExecutor(JOBS) as ex:
        for (n, f, k), (s, bad) in zip(todo, ex.map(lambda t: one(t[1], p, rs), todo)):
            new[n] = (k, s, bad)
    if todo or len(new) != len(old):
        t = '%s.%d' % (CACHE(p), os.getpid())
        with open(t, 'wb') as o:
            pickle.dump(new, o)
        os.replace(t, CACHE(p))	# several may run at once
    return new


def greedy(cands, have):
    """[(name, size, set)] -> the names, most new counters per size first"""
    keep = []
    cands = [(n, z, s - have) for n, z, s in cands]
    while True:
        cands = [(n, z, s) for n, z, s in cands if s]
        if not cands:
            return keep
        n, z, s = max(cands, key=lambda c: (len(c[2]) / (c[1] + 400.0), c[0]))
        keep.append(n)
        cands = [(a, b, c - s) for a, b, c in cands]


def cmd_add(p, fs):
    have = set().union(*[v[1] for v in state(p).values()] or [set()])
    with ThreadPoolExecutor(JOBS) as ex:
        res = list(ex.map(lambda f: one(f, p), fs))
    c = [(f, os.path.getsize(f), s) for f, (s, b) in zip(fs, res)]
    k = greedy(c, have)
    for f in k:
        shutil.copy(f, '%s/%s/%s' % (TOP, p, os.path.basename(f)))
    st = state(p)
    print('%s: %d of %d files kept, %d in the directory, counters %d -> %d' % (p, len(k), len(fs), len(st), len(have), len(set().union(*[v[1] for v in st.values()]))))


def cmd_min(p):
    st = state(p)
    k = set(greedy([(n, len(v[0][0]), v[1]) for n, v in st.items()], set()))
    rs = {r[0] for r in runs_of(p)}
    gone = [n for n in st if n not in k and n not in rs]
    for n in gone:
        os.remove('%s/%s/%s' % (TOP, p, n))
    print('%s: %d files, %d dropped' % (p, len(k | rs), len(gone)))


def measure(p):
    """{(variant, file, line): (count, [branch counts], function)} by gcov over the files of the directory"""
    d = tempfile.mkdtemp(dir=SHM)
    rs = runs_of(p)
    with ThreadPoolExecutor(JOBS) as ex:
        list(ex.map(lambda f: Chain(f, d, (p,), rs), files(p)))
    todo = []
    for g in glob.glob(d + B + '/**/*.gcda', recursive=True):
        k = os.path.relpath(g, d + B)[:-5]
        if passof(k) == p and not k.endswith('exedir'):
            shutil.copy(B + '/' + k + '.gcno', g[:-5] + '.gcno')
            todo.append((k, g))
    res = {}
    src = B + '/' + os.path.dirname(BIN[p])

    def gc(t):
        return t[0], subprocess.run(['gcov', '-b', '-j', '-t', t[1]], capture_output=True, cwd=src).stdout
    with ThreadPoolExecutor(JOBS) as ex:
        for k, o in ex.map(gc, todo):
            b = os.path.basename(k)
            v = ('s' + p) if b.startswith('s' + p) or b == 'scgram1' else p
            for line in o.splitlines():
                for f in json.loads(line)['files']:
                    if f['file'].startswith('/usr'):
                        continue
                    for l in f['lines']:
                        key = (v, f['file'], l['line_number'])
                        c, br, fn = res.get(key, (0, [], None))
                        nb = [x['count'] for x in l['branches']]
                        if len(br) == len(nb):
                            nb = [x + y for x, y in zip(br, nb)]
                        else:
                            nb = max(nb, br, key=len)
                        res[key] = (c + l['count'], nb, l.get('function_name') or fn)
    shutil.rmtree(d, ignore_errors=True)
    pickle.dump(res, open('%s/tools/.%s.cov' % (TOP, p), 'wb'))
    return res


def cmd_report(ps):
    print('%-8s %6s %8s %7s %8s %7s' % ('pass', 'files', 'branches', '%', 'lines', '%'))
    for p in ps or PASSES:
        r = measure(p)
        for v in sorted({k[0] for k in r}):
            x = [y for k, y in r.items() if k[0] == v]
            nb = sum(len(y[1]) for y in x)
            hb = sum(1 for y in x for z in y[1] if z)
            print('%-8s %6d %8d %6.1f%% %8d %6.1f%%' % (v, len(files(p)), nb, 100 * hb / nb, len(x), 100 * sum(1 for y in x if y[0]) / len(x)))
        sys.stdout.flush()


def cmd_missing(p, fn=None, n=40):
    r = pickle.load(open('%s/tools/.%s.cov' % (TOP, p), 'rb'))
    vs = sorted({k[0] for k in r}, key=len)
    if fn is None:
        for v in vs:
            c = collections.Counter(); a = collections.Counter(); dead = collections.Counter()
            for (w, f, l), (k, b, g) in r.items():
                if w == v:
                    c[(f, g)] += sum(1 for x in b if not x); a[(f, g)] += len(b); dead[(f, g)] += k > 0
            print(v, 'missing', sum(c.values()), 'of', sum(a.values()))
            for (f, g), m in c.most_common(n):
                print('  %4d of %4d %s %s%s' % (m, a[(f, g)], f, g, '' if dead[(f, g)] else ' (never called)'))
        return
    v = vs[0] if not fn.startswith('s:') else vs[-1]
    fn = fn[2:] if fn.startswith('s:') else fn
    src = B + '/' + os.path.dirname(BIN[p])
    for (w, f, l), (k, b, g) in sorted(r.items()):
        if w == v and g == fn and (not k or any(not x for x in b)):
            t = open(os.path.join(src, f), encoding='latin-1').read().split('\n')[l - 1].strip()
            print('%s:%d %s %s' % (os.path.basename(f), l, '-' if not k else ''.join('1' if x else '0' for x in b), t[:150]))


def cmd_fuzz(p, secs, seed):
    sys.path.insert(0, TOP + '/tools')
    import gen
    have = set().union(*[v[1] for v in state(p).values()] or [set()])
    t0 = time.time(); n = kept = 0
    fdir = tempfile.mkdtemp(dir=SHM)
    pend = []
    with ThreadPoolExecutor(JOBS) as ex:
        while time.time() - t0 < secs:
            batch = []
            for i in range(JOBS * 4):
                t = gen.program(p, seed * 1000003 + n); n += 1
                f = '%s/z%d_%d.%s' % (fdir, seed, n, gen.kind(p, t))
                open(f, 'w').write(t); batch.append(f)
            for f, (s, bad) in zip(batch, ex.map(lambda f: one(f, p, (), 3), batch)):
                if s - have:
                    have |= s; kept += 1
                    shutil.copy(f, '%s/%s/' % (TOP, p))
    print('%s seed %d: %d programs, %d kept, %d counters, %.0f s' % (p, seed, n, kept, len(have), time.time() - t0))


if __name__ == '__main__':
    a = sys.argv[1:]
    try:
        if not a: print(__doc__)
        elif a[0] == 'add': cmd_add(a[1], a[2:])
        elif a[0] == 'min': cmd_min(a[1])
        elif a[0] == 'report': cmd_report(a[1:])
        elif a[0] == 'missing': cmd_missing(*a[1:3])
        elif a[0] == 'fuzz': cmd_fuzz(a[1], float(a[2]), int(a[3]))
        else: print(__doc__)
    finally:
        shutil.rmtree(SHM, ignore_errors=True)
