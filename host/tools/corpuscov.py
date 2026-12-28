#!/usr/bin/env python3
"""corpuscov.py - how much of the own code of each program its corpus executes (increment 175).

  corpuscov.py [-s zeus|wega] [-j N] [-n] BUILD OUT [NAME ...]

-s: the system whose programs are measured (default zeus); a corpus that does not run on it is left out.

BUILD is the tree of a checkall.sh -b kept with CHECK_KEEP=1 (its src: the programs with their symbols; a program is
found there by its code, which is that of the root). OUT is a directory: NAME.cov (the records of z8k-emu Z8K_COVER of
corpusref.py check -n NAME), NAME.out (its output), NAME.funcs (the functions not complete with the
addresses not reached), table.tsv. Without NAME: every corpus of compare/CORPORA. -n: no run, only the report of what OUT
has. -j: corpora at a time (default half the cores; each runs its cases with JOBS, default 2).

Own code: the modules of the program itself; those of the libraries and the start-up are left out. A module is a file
symbol of the symbol table; it is own when a source of that name lies in the directory of the program
(host/COVERAGE_ZEUS.md, COVERAGE.md). A program that is a shell script has no instructions: "script"; "nosyms": no program with symbols in BUILD, the whole
code is counted (with the libraries). A process ended by SIGKILL (the timeout of a step) leaves no record.
"""
import ast
import concurrent.futures
import glob
import hashlib
import os
import re
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
from sout import SOut  # noqa: E402

SYSTEM = 'zeus'
ROOTS = {x: os.environ.get('SHIP_' + x.upper()) or os.path.join(REPO, 'tmp', 'root.' + x) for x in ('zeus', 'wega')}	# as corpusref.py
TABLES = {'zeus': 'COVERAGE_ZEUS.md', 'wega': 'COVERAGE.md'}
SRCEXT = ('.c', '.s', '.y', '.l', '.p', '.plz', '.m')


def load(path):
    try:
        with open(path, 'rb') as f:
            data = f.read()
        return SOut(data) if len(data) > 24 else None
    except Exception:	# not an s.out file
        return None


def codekey(o):
    """the code of a program: its magic and the code of its first segment (the data may be patched after the build)"""
    return hashlib.sha1(b'%04x' % o.magic + o.image[:o.segs[0]['code']]).hexdigest()


def instructions(path):
    """{segment << 16 | offset: text} of the instructions of the text segments (no .word, .byte lines)"""
    out = subprocess.run([sys.executable, os.path.join(HERE, 'sdis.py'), '-l', path], capture_output=True, text=True).stdout
    ins, text, seg = {}, True, 0
    for line in out.split('\n'):
        h = re.match(r'^// segment table entry \d+ \(segment (\d+)\), (\w+), \d+ bytes', line)
        if h:
            text, seg = h.group(2) == 'text', int(h.group(1))
            continue
        m = re.match(r'^([0-9a-f]{4}) [0-9a-f ]+\t(.*)$', line)
        if m and text and not m.group(2).startswith('.'):
            ins[seg << 16 | int(m.group(1), 16)] = m.group(2).replace('\t', ' ')
    return ins


def setsystem(x):	# in every process of the pool (macOS starts them anew)
    global SYSTEM
    SYSTEM = x


def original(name):
    """(the program of a corpus below the root of SYSTEM, the systems of the corpus)"""
    txt = open(os.path.join(REPO, 'compare', name, 'corpus.py'), errors='replace').read()
    v = {}
    for k in ('ORIG', 'SYSTEMS'):
        m = re.search(r'^%s\s*=\s*(.*?)\s*(?:#.*)?$' % k, txt, re.M)
        v[k] = ast.literal_eval(m.group(1)) if m else None
    o = v['ORIG']
    return o.get(SYSTEM) if isinstance(o, dict) else o, v['SYSTEMS'] or ('wega',)


def coverage_sources():
    """{file of the root: source path}"""
    r = {}
    for line in open(os.path.join(REPO, 'host', TABLES[SYSTEM])):
        c = [x.strip() for x in line.split('|')]
        if len(c) > 4 and c[1].startswith('`'):
            s = next((x.strip('`') for x in c[2:] if x.startswith('`src/')), None)
            r[c[1].strip('`')] = s
    return r


def built(tree):
    """{code key: path} of the programs with symbols in the tree"""
    r = {}
    for d, dn, fn in os.walk(os.path.join(tree, 'src')):
        for f in fn:
            p = os.path.join(d, f)
            if f.endswith(('.o', '.a', '.c', '.s', '.h')) or os.path.islink(p):
                continue
            o = load(p)
            if o and o.symbols and o.segs:
                r.setdefault(codekey(o), p)
    return r


def functions(o, srcdir, single):
    """[(address, function, module, own)] of the text of o, by address"""
    files, fs = [], []
    own = {}
    names = set()
    for d, dn, fn in os.walk(srcdir) if srcdir else []:
        names |= set(fn)
    stems = {single} if single else {os.path.splitext(f)[0] for f in names if f.endswith(SRCEXT)}
    cut = {(x + '.o')[:8] for x in stems}	# the symbol table cuts a name to 8 characters
    for y in o.symbols:
        n, a = y['name'], y['value'] & 0xFFFF | o.segs[0]['segno'] << 16
        if y['type'] & 0x1F == 0x1F:	# a file
            files.append((a, n))
            own[n] = n[:8] in cut or bool(re.match(r'^cc\.\d+', n))
        elif y['type'] & 0x1F == 2 and not re.match(r'^L\w*_?[0-9a-f]*$', n) and not n.startswith('~'):
            fs.append((a, n.lstrip('_')))
    files.sort()
    if not any(own.values()):	# objects with other names than their source (lp.o of backend.c): what no library has
        lib = {(os.path.splitext(f)[0] + '.o')[:8] for d, dn, fn in os.walk(os.path.join(REPO, 'src', 'common', 'lib')) for f in fn
               if f.endswith(SRCEXT)}
        own = {n: n[:8] not in lib and not n.startswith(('crt0', 'scrt0')) for n in own}
    out = []
    for a, n in sorted(set(fs)):
        m = None
        for fa, fnn in files:
            if fa <= a:
                m = fnn
            else:
                break
        out.append((a, n, m, own.get(m, False)))
    return out, files


def run(name, out, jobs):
    cov = os.path.join(out, name + '.cov')
    if os.path.exists(cov):
        os.unlink(cov)
    env = dict(os.environ, Z8K_COVER=cov, JOBS=str(jobs))
    t = time.time()
    with open(os.path.join(out, name + '.out'), 'w') as f:
        r = subprocess.run([sys.executable, os.path.join(REPO, 'host', 'recon', 'corpusref.py'), 'check', '-n', '-s', SYSTEM, name],
                           stdout=f, stderr=subprocess.STDOUT, env=env)
    with open(cov, 'a') as f:	# the maps of the processes ended by SIGKILL (z8k-emu cover.c): their records
        for live in sorted(glob.glob(glob.escape(cov) + '.live.*')):
            with open(live, 'rb') as g:
                b = g.read()
            at = [i * 8 + k for i, x in enumerate(b[1024:]) if x for k in range(8) if x >> k & 1]
            f.write(' '.join([b[:1024].split(b'\0')[0].decode('latin-1')] + ['%x' % x for x in at]) + '\n')
            os.unlink(live)
    return name, r.returncode, time.time() - t


def report(name, out, progs, srcs):
    orig = original(name)[0]
    path = os.path.join(ROOTS[SYSTEM], orig)
    o = load(path)
    m = re.search(r'^\S+: \d+ of (\d+) as recorded', open(os.path.join(out, name + '.out'), errors='replace').read(), re.M)
    cases = int(m.group(1)) if m else 0
    if not o or not o.segs:
        return [name, orig, 'script', cases]
    key = codekey(o)
    want, seen = {}, set()
    cov = os.path.join(out, name + '.cov')
    for line in open(cov) if os.path.exists(cov) else []:
        p = line.split()
        if not p:
            continue
        if p[0] not in want:
            x = load(os.path.join(ROOTS[SYSTEM], p[0].lstrip('/')))
            want[p[0]] = bool(x and x.segs and codekey(x) == key)
        if want[p[0]]:
            seen.update(int(a, 16) for a in p[1:])
    ins = instructions(path)
    sp = progs.get(key)
    if not sp:
        return [name, orig, 'nosyms', cases, len(set(ins) & seen), len(ins)]
    src = srcs.get(orig)
    full = os.path.join(REPO, src) if src else None
    single = None
    if full and os.path.isfile(full):
        single, full = os.path.splitext(os.path.basename(full))[0], os.path.dirname(full)
    fs, files = functions(load(sp), full, single)
    addrs = sorted(ins)
    rows, hit, tot = [], 0, 0
    for k, (a, n, m, own) in enumerate(fs):
        if not own:
            continue
        b = fs[k + 1][0] if k + 1 < len(fs) else 1 << 30
        for fa, _ in files:	# a module begins: the function ends there
            if a < fa < b:
                b = fa
        body = [x for x in addrs if a <= x < b]
        h = [x for x in body if x in seen]
        hit += len(h)
        tot += len(body)
        if len(h) < len(body):
            miss = [x for x in body if x not in seen]
            rows.append('%06x %-20s %-14s %4d/%4d  %s' % (a, n, m, len(h), len(body), 'never' if not h else
                                                          ' '.join('%x' % x for x in miss)))
    with open(os.path.join(out, name + '.funcs'), 'w') as f:
        f.write('# %s %s: %d of %d instructions of the own code\n' % (name, sp, hit, tot) + '\n'.join(rows) + '\n')
    never = sum(1 for r in rows if r.endswith('never'))
    return [name, orig, 'ok' if tot else 'noown', cases, hit, tot, never, len([1 for x in fs if x[3]]),
            len(set(ins) & seen), len(ins)]


def main():
    global SYSTEM
    a = sys.argv[1:]
    n, norun = max(1, (os.cpu_count() or 2) // 2), False
    while a and a[0].startswith('-'):
        o = a.pop(0)
        if o == '-j':
            n = int(a.pop(0))
        elif o == '-n':
            norun = True
        elif o == '-s' and a and a[0] in ROOTS:
            SYSTEM = a.pop(0)
        else:
            sys.exit(__doc__)
    if len(a) < 2:
        sys.exit(__doc__)
    tree, out, names = a[0], os.path.abspath(a[1]), a[2:]
    os.makedirs(out, exist_ok=True)
    if not names:
        names = [x.strip() for x in open(os.path.join(REPO, 'compare', 'CORPORA')) if x.strip() and x[0] != '#']
    other = [x for x in names if SYSTEM not in original(x)[1]]
    names = [x for x in names if x not in other]
    if other:
        print('%d corpora do not run on %s: %s' % (len(other), SYSTEM, ' '.join(other)))
    if not norun:
        with concurrent.futures.ThreadPoolExecutor(n) as ex:
            for name, rc, t in ex.map(lambda x: run(x, out, os.environ.get('JOBS') or 2), names):
                if rc or t > 300:
                    print('run %s: exit %d, %.0f s' % (name, rc, t), flush=True)
    progs, srcs = built(tree), coverage_sources()
    with concurrent.futures.ProcessPoolExecutor(n * 2, initializer=setsystem, initargs=(SYSTEM,)) as ex:
        rows = list(ex.map(report, names, [out] * len(names), [progs] * len(names), [srcs] * len(names)))
    with open(os.path.join(out, 'table.tsv'), 'w') as f:
        f.write('name\torig\tstate\tcases\thit\town\tnever\tfuncs\thit_all\tall\n')
        for r in rows:
            f.write('\t'.join(map(str, r)) + '\n')
    for r in sorted((r for r in rows if r[2] == 'ok'), key=lambda r: r[4] / r[5]):
        print('%5.1f %%  %-14s %5d/%5d  never called %3d of %3d  cases %d' % (100.0 * r[4] / r[5], r[0], r[4], r[5], r[6], r[7], r[3]))
    for r in rows:
        if r[2] != 'ok':
            print('%-8s %s' % (r[2], ' '.join(map(str, r[:2] + r[3:]))))


if __name__ == '__main__':
    main()
