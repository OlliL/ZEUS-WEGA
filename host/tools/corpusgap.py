#!/usr/bin/env python3
"""corpusgap.py - the functions that no corpus runs, or only in part (increment 315).

  corpusgap.py [-l] [-m N] [-o FILE] [-p PERCENT] SYSTEM:BUILD:OUT ...

OUT is a directory of corpuscov.py (NAME.cov: what each corpus runs), BUILD the tree it was measured on, SYSTEM zeus or wega. corpuscov.py
measures one program by its own corpus; here all counts together: every program with symbols of BUILD, in every corpus that runs it, and a
function that several programs have (the same module, name and number of instructions: libraries, shared units) as one: an instruction
is reached when one of them reached it. A program no corpus runs is only named (the kernel, the standalone programs). A program of several
systems counts in the first one that is given.

Printed: the sum, then a line per function not complete, the largest gaps first: the instructions not reached, all, module, function, the programs
that have it, "never" or the offsets not reached (from the start of the function). -l: with the functions of the libraries. -m: only from N
instructions on (default 1). -o: the lines into FILE, the sum alone on the output.
-p: the programs of which less than PERCENT is reached, counted in this way: percent, instructions reached and all, the functions never run.
"""
import collections
import concurrent.futures
import glob
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import corpuscov as cc  # noqa: E402


def reached(path):
    """{program: the addresses} of one record file"""
    r = {}
    for line in open(path, errors='replace'):
        p = line.split()
        if p:
            r.setdefault(p[0], set()).update(p[1:])
    return {k: {int(x, 16) for x in v} for k, v in r.items()}


def program(a):
    """[((module, function, instructions), own, the offsets not reached)] of one program"""
    path, sym, tree, seen = a
    ins = sorted(cc.instructions(path))
    full, single = os.path.join(cc.REPO, os.path.dirname(os.path.relpath(sym, tree))), None
    while full != cc.REPO and not (os.path.isdir(full) and any(f.endswith(cc.SRCEXT) for f in os.listdir(full))):
        full = os.path.dirname(full)
    if os.path.basename(full) == 'cmd':
        single = os.path.splitext(os.path.basename(sym))[0]
    fs, files = cc.functions(cc.load(sym), full, single)
    r = []
    for k, (at, n, m, own) in enumerate(fs):
        b = min([fs[k + 1][0] if k + 1 < len(fs) else 1 << 30] + [f for f, _ in files if f > at])
        body = [x for x in ins if at <= x < b]
        if body:
            r.append(((m, n, len(body)), own, frozenset(x - at for x in body if x not in seen)))
    return r


def main():
    a, libs, least, to, below = sys.argv[1:], False, 1, None, 0
    while a and a[0].startswith('-'):
        o = a.pop(0)
        if o == '-l':
            libs = True
        elif o == '-m':
            least = int(a.pop(0))
        elif o == '-p':
            below = float(a.pop(0))
        elif o == '-o':
            to = open(a.pop(0), 'w')
        else:
            sys.exit(__doc__)
    if not a:
        sys.exit(__doc__)
    miss, has, own = {}, collections.defaultdict(set), collections.defaultdict(bool)
    done, unrun = set(), set()
    with concurrent.futures.ProcessPoolExecutor(max(1, (os.cpu_count() or 2) // 2)) as ex:
        for x in a:
            system, tree, out = x.split(':')
            seen = {}
            for r in ex.map(reached, sorted(glob.glob(os.path.join(out, '*.cov')))):
                for k, v in r.items():
                    seen.setdefault(k, set()).update(v)
            sym, jobs, keys = cc.built(tree), {}, {}
            for d, dn, fn in os.walk(cc.ROOTS[system]):
                for f in fn:
                    p = os.path.join(d, f)
                    o = None if os.path.islink(p) or not os.path.isfile(p) else cc.load(p)
                    if o and o.segs:
                        keys['/' + os.path.relpath(p, cc.ROOTS[system])] = cc.codekey(o)
            for p, k in sorted(keys.items()):	# links and copies are one program
                if k in sym and not any(q in done for q, x in keys.items() if x == k):
                    j = jobs.setdefault(k, [os.path.join(cc.ROOTS[system], p[1:]), sym[k], tree, set()])
                    j[3] |= seen.get(p, set())
            done |= {p for p, k in keys.items() if k in jobs and jobs[k][3]}
            unrun |= {p for p, k in keys.items() if k in jobs and not jobs[k][3]}
            jobs = {k: j for k, j in jobs.items() if j[3]}
            for j, fs in zip(jobs.values(), ex.map(program, jobs.values())):
                for key, o, m in fs:
                    miss[key] = miss[key] & m if key in miss else m
                    has[key].add(os.path.basename(j[0]))
                    own[key] |= o
    for what in (True, False):
        k = [x for x in miss if own[x] == what]
        n, m = sum(x[2] for x in k), sum(len(miss[x]) for x in k)
        print('%s: %d functions, %d instructions, %.1f %% reached; %d functions never, %d in part' % (
            'programs' if what else 'libraries', len(k), n, 100.0 * (n - m) / max(1, n), sum(len(miss[x]) == x[2] for x in k),
            sum(0 < len(miss[x]) < x[2] for x in k)))
    progs = collections.defaultdict(lambda: [0, 0, 0])
    for x in miss:
        for n in has[x] if own[x] else ():
            progs[n][0] += x[2] - len(miss[x])
            progs[n][1] += x[2]
            progs[n][2] += len(miss[x]) == x[2]
    for n, (h, t, v) in sorted(progs.items(), key=lambda x: x[1][0] / x[1][1]):
        if 100.0 * h / t < below:
            print('%5.1f %%  %-14s %5d/%5d  never %d' % (100.0 * h / t, n, h, t, v))
    print('run by no corpus: ' + ' '.join(sorted(unrun - done)))
    for key in sorted(miss, key=lambda x: (-len(miss[x]), str(x))):
        if len(miss[key]) >= least and (libs or own[key]):
            p = sorted(has[key])
            print('%5d/%5d %-14s %-20s %-30s %s' % (len(miss[key]), key[2], key[0], key[1], ','.join(p[:4]) + (',..%d' % len(p) if len(p) > 4 else ''),
                  'never' if len(miss[key]) == key[2] else ' '.join('%x' % x for x in sorted(miss[key]))), file=to or sys.stdout)


if __name__ == '__main__':
    main()
