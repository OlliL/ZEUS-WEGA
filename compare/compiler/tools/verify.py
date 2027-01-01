#!/usr/bin/env python3
"""verify.py PASS [WANTED...]: every file of PASS/ through the host pass and through the original of ZEUS (ZEUS_ROOT, z8k-emu): the steps of
covset.py, the original on the inputs the host passes made. Written to tools/verify.PASS: FILE STEP same|differs|timeout|signal"""
import sys, os, subprocess, shutil, tempfile, shlex
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
a = sys.argv[1:]; sys.argv = ['covset.py']
import covset
from concurrent.futures import ThreadPoolExecutor
R = os.path.realpath(os.environ.get('VROOT') or covset.TOP + '/../zeus321update_root')
TAG = os.environ.get('VTAG', ''); EMU = os.path.realpath(covset.TOP + '/../../host/z8k-emu/z8k-emu')
G = {'cpp': 'lib/cpp', 'cas': 'bin/cas', 'as': 'bin/as', 'plzsys': 'usr/bin/plzsys', 'plzcg': 'usr/bin/plzcg'}
H = {p: os.path.realpath(covset.TOP + '/../../host/' + ('cas/cas' if p == 'cas' else 'cc/' + b.split('/')[1] + '/' + p)) for p, b in covset.BIN.items()}
for p, b in (('as', 'z8000/plzasm/plzasmz8000'), ('plzsys', 'sys/plzsys'), ('plzcg', 'z8000/plzcg/plzcgz8000')): H[p] = os.path.realpath(covset.TOP + '/../../host/PLZ/' + b)


class V(covset.Chain):
    def __init__(self, path, p, runs):
        self.p = p; self.res = []
        super().__init__(path, '/nonexistent', (p,), runs, 20)

    inc = 'include'

    def run(self, p, args, inp=None, out=None):
        mine = p == self.p or p == 's' + self.p
        if p == 'cpp' and not os.path.isdir(self.w + '/include') and any(b'#include' in open(self.w + '/' + f, 'rb').read() for f in args if os.path.isfile(self.w + '/' + f)):
            shutil.copytree(covset.INC, self.w + '/include')
        r = []
        for side in ((0, 1) if mine else (0,)):
            d = tempfile.mkdtemp(dir=covset.SHM)
            try:
                for f in os.listdir(self.w):
                    (shutil.copytree if os.path.isdir(self.w + '/' + f) else shutil.copy)(self.w + '/' + f, d + '/' + f)
                cmd = [EMU, '-r', R, '/' + G.get(p, 'lib/' + p)] + args if side else [H[p]] + args
                if side and p == 'plzcg':	# the listing has the date
                    os.makedirs(d + '/.md'); open(d + '/.md/machine', 'w').write('time 400000000\n')
                if side and p in ('gopt', 'cas'):
                    os.makedirs(d + '/.md'); open(d + '/.md/machine', 'w').write('segment0\n')
                with open(self.w + '/' + inp if inp else '/dev/null', 'rb') as i:
                    try:
                        q = subprocess.run(cmd, cwd=d, env=dict(PATH='/usr/bin:/bin', TZ='MET-1MES' if p == 'plzcg' else 'PST8PDT', SOURCE_DATE_EPOCH='400007200', WEGA_ROOT=R, HOME='/', **({'Z8K_MACHINE': d + '/.md'} if os.path.exists(d + '/.md') else {})), stdin=i, capture_output=True, timeout=(12 if p == "cas" else 60) if side else 20)
                        fs = {f: open(d + '/' + f, 'rb').read() for f in os.listdir(d) if f != '.machine' and os.path.isfile(d + '/' + f)}
                        r.append((q.returncode, q.stdout, q.stderr, fs))
                    except subprocess.TimeoutExpired:
                        r.append(('timeout', b'', b'', {}))
            finally:
                shutil.rmtree(d, ignore_errors=True)
        if mine:
            x, y = r
            if p == 'cas':	# as compare/cas/corpus.py: behind an error the files and the warnings are undefined; of the intermediate file only its size counts
                x, y = [(c, a, b''.join(l for l in e.splitlines(True) if not l.startswith(b'Warning')) if c else e,
                         {k: len(v) if k.endswith('.i') else v for k, v in fs.items() if not (c and (k.endswith(('.o', '.i')) or '.l' in k))}) for c, a, e, fs in r]
            if x == y: v = 'same'
            elif 'timeout' in (x[0], y[0]): v = 'timeout host=%s orig=%s' % (x[0], y[0])
            else:
                w = [n for n, k in (('exit', 0), ('stdout', 1), ('stderr', 2)) if x[k] != y[k]] + [f for f in sorted(set(x[3]) | set(y[3])) if x[3].get(f) != y[3].get(f)]
                v = 'differs exit %s %s: %s' % (x[0], y[0], ' '.join(w))
            self.res.append((p, ' '.join(args), v))
        if r[0][0] == 'timeout':
            self.bad.append((p, ' '.join(args), 'timeout', b'')); return False
        if r[0][0]:
            self.bad.append((p, ' '.join(args), r[0][0], r[0][2][-100:]))
        for f, t in r[0][3].items(): open(self.w + '/' + f, 'wb').write(t)
        if out: open(self.w + '/' + out, 'wb').write(r[0][1])
        return r[0][0] == 0


p = a[0]; rs = covset.runs_of(p); fs = covset.files(p)
tag = ''
if len(a) > 1 and a[1][0] == '-':
    i, m = map(int, a[1][1:].split('/')); fs = fs[i::m]; tag = '.%d' % i
elif len(a) > 1: fs = [f for f in fs if any(w in os.path.basename(f) for w in a[1:])]
o = open('%s/tools/verify%s.%s%s' % (covset.TOP, TAG, p, tag), 'w'); n = c = bad = 0
with ThreadPoolExecutor(covset.JOBS) as ex:
    for f, v in zip(fs, ex.map(lambda f: V(f, p, rs), fs)):
        for s in v.res:
            c += 1; bad += s[2] != 'same'; o.write('%s\t%s\t%s\t%s\n' % ((os.path.basename(f),) + s)); o.flush()
print(p, len(fs), 'files', c, 'runs', bad, 'not the same'); shutil.rmtree(covset.SHM, ignore_errors=True)
