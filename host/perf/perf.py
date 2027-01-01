#!/usr/bin/env python3
"""perf.py: how fast is the system, and where does the kernel spend its time (increment 435)? A fixed row of tests in MAME; README.md beside it.

  perf.py disk SYSTEM --built DIR --out WORK [--kernel FILE] [--tape TAPE]
                                                                the disk of the tests from a build of checkall (DIR: /tmp/wega_check.NAME); ZEUS from its tape
  perf.py run SYSTEM WORK [TEST ...] [--ram 1m]                 boots it, runs the tests (all by default); WORK/result.csv and WORK/prof;
                                                                the test ramdisk alone: guest/ramdisk, for a kernel with a RAM disk, --ram 4m (WEGA)
  perf.py top WORK TEST [-n N]                                  the functions of the kernel by their share of the samples
  perf.py compare OLD.csv NEW.csv [--limit PERCENT]             two results beside each other; exit status 1 when a test is slower by more than the limit (2)"""
import argparse
import bisect
import csv
import os
import random
import re
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'tools'))
import paths  # noqa: E402

TESTS = 'cpu sysc ping fork exec read raw again write copy find ls comp comp3'.split()
PROGS = 'cpu spawn sysc ping again nul'.split()
# where the console is written: the CPU, its ports, the port of the data, is the bus 16 bits wide?
LISTEN = {'wega': {'PERF_CPU': ':cpu16', 'PERF_LISTEN': ':maincpu', 'PERF_LO': '0x00', 'PERF_HI': '0xff', 'PERF_PORT': '0x26', 'PERF_WIDE': 'false', 'PERF_SPACE': 'io'},
          'zeus': {'PERF_CPU': ':slot_cpu:cpu_a:maincpu', 'PERF_LISTEN': ':slot_cpu:cpu_a:maincpu', 'PERF_LO': '0xff82', 'PERF_HI': '0xff83', 'PERF_PORT': '0xff83',
                   'PERF_WIDE': 'true', 'PERF_SPACE': 'io_std'}}
LIMIT = {'comp3': 6}		# percent, where the default is too narrow: swapping comes out differently in each run
FIGURES = ['block reads', 'logical reads', 'block writes', 'logical writes', 'swap in', 'swap out', 'p switch', 'syscall', 'iget', 'namei', 'dirblk',
           'disk0 I/O', 'disk0 blocks', 'disk0 busy']	# the drive itself, past the buffers too (issue #393); busy in percent


def emu(root, *args, cwd=None):
    return subprocess.run(['timeout', '100', paths.EMU, '-r', root, *args], cwd=cwd, check=True, capture_output=True, text=True, errors='replace').stdout


def disk(a):
    """the tests compiled by the compiler of the system itself, the file they read, the disk with the kernel and its symbols"""
    root = os.path.join(a.built, 'root.' + a.system)
    d = os.path.join(a.out, 'z', 'perf')
    shutil.rmtree(d, ignore_errors=True)
    shutil.copytree(os.path.join(HERE, 'guest'), d)
    for p in PROGS:
        emu(root, '/bin/cc', '-O', '-o', p, p + '.c', cwd=d)
        os.remove(os.path.join(d, p + '.o')) if os.path.exists(os.path.join(d, p + '.o')) else None
    r = random.Random(1)
    with open(os.path.join(d, 'big'), 'wb') as f:
        f.write(bytes(r.randrange(256) for _ in range(1 << 20)))
    tree = os.path.join(a.built, 'install' + ('.zeus' if a.system == 'zeus' else ''))
    kernel = a.kernel or os.path.join(tree, a.system)
    shutil.copyfile(kernel, os.path.join(a.out, 'kernel'))
    raw = os.path.join(a.out, 'disk.raw')
    release = os.path.join(HERE, '..', 'release')
    z = os.path.join(a.out, 'z')
    if a.system == 'wega':
        subprocess.run([sys.executable, os.path.join(release, 'mkdisk.py'), '--tree', tree, '--pack', os.path.join(a.built, 'tree/WEGA/host/pack/pack'),
                        '--drive', 'K5504', '--out', raw, '--z', z] + (['--kernel', kernel] if a.kernel else []), check=True)
    else:
        if not a.tape:
            sys.exit('perf: --tape TAPE.tap, the installation tape of ZEUS (host/tapes/mktape.py)')
        subprocess.run([sys.executable, os.path.join(release, 'mkzeusdisk.py'), a.tape, raw], check=True)
        add(raw, z, kernel if a.kernel else None)
    subprocess.run([paths.CHDMAN, 'createhd', '-i', raw, '-o', os.path.join(a.out, 'disk.chd'), '-chs', '1024,5,18' if a.system == 'wega' else '1024,8,32',
                    '-ss', '512', '-c', 'none', '-f'], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    os.remove(raw)
    names = emu(root, '/bin/nm', '-n', 'kernel', cwd=a.out)
    with open(os.path.join(a.out, 'kernel.nm'), 'w') as f:
        f.write(names)


def add(raw, z, kernel):
    """the files of the directory z into /z of a raw disk of ZEUS, kernel as /zeus"""
    sys.path.insert(0, os.path.join(HERE, '..', 'mame'))
    import netdisk
    import wegafs as W
    for (off, size), files in zip(netdisk.parts(raw)[1:], ([('/zeus', kernel, 0o644)] if kernel else [], [
            ('/' + os.path.relpath(os.path.join(d, n), z), os.path.join(d, n), 0o755 if os.access(os.path.join(d, n), os.X_OK) else 0o644)
            for d, _, fl in sorted(os.walk(z)) for n in sorted(fl)])):
        part = raw + '.part'
        with open(raw, 'rb') as f, open(part, 'wb') as o:
            f.seek(off * W.BSIZE)
            o.write(f.read(size * W.BSIZE))
        fs = W.Disk(part)
        t = W.be(fs.sb, W.SB_TIME, 4)
        for path, src, mode in files:
            try:
                fs.lookup(os.path.dirname(path))
            except KeyError:
                fs.make(os.path.dirname(path), W.IFDIR | 0o755, 0, 0, t)
            with open(src, 'rb') as f:
                fs.make(path, W.IFREG | mode, 0, 0, t, f.read())
        fs.save()
        with open(raw, 'r+b') as f, open(part, 'rb') as g:
            f.seek(off * W.BSIZE)
            f.write(g.read(size * W.BSIZE))
        os.remove(part)


def lua(system, out):
    with open(os.path.join(HERE, 'perf.lua')) as f:
        t = f.read()
    for k, v in sorted(dict(LISTEN[system], PERF_OUT=out).items(), key=lambda x: -len(x[0])):
        t = t.replace(k, v)
    return t


def seconds(t):
    """[[h:]m:]s.hh of timex in seconds"""
    r = 0.0
    for x in t.split(':'):
        r = r * 60 + float(x)
    return r


def figures(text):
    """what timex printed, of one test"""
    r = {}
    for k in ('real', 'user', 'sys'):
        m = re.search(r'(?m)^%s ([\d:. ]+)$' % k, text)	# timex prints 14.90 as "1 4.9 0"
        r[k] = seconds(m.group(1).replace(' ', '')) if m else ''
    for k in FIGURES:
        m = re.search(r'(?m)^%s\s+(-?\d+)' % k, text)
        r[k] = int(m.group(1)) if m else ''
    return r


def run_wega(work, command, ram):
    import mamerun
    mamerun.LUA += lua('wega', os.path.join(work, 'prof')).replace('%', '%%')
    d = os.path.join(work, 'mame')
    shutil.rmtree(d, ignore_errors=True)
    os.makedirs(d)
    shutil.copy(os.path.join(work, 'disk.chd'), d)
    with mamerun.Session('p8000_16', work=d, hard=os.path.join(d, 'disk.chd'), seconds=20000, extra=['-ram', ram]) as m:
        m.expect('Press RETURN', 120)
        m.send('\r')
        m.expect('>', 60)
        m.send('X\r')
        m.expect('Press NMI', 120)
        m.control('nmi')
        m.expect('login:', 900)
        m.send('wega\r', parity=True)
        m.expect('assword:', 60)
        m.send('root\r', parity=True)
        m.expect('\n#1 ', 120)
        m.send('cd /z/perf; %s\r' % command, parity=True)
        text = m.expect('@@END', 7200)
        m.send('sync;sync;/etc/halt\r', parity=True)
        try:
            m.expect('COMPLETED', 200)
        except TimeoutError:
            pass
    return text


def run_zeus(work, command, ram):
    sys.path.insert(0, os.path.join(HERE, '..', 'mame'))
    import zeus_boot
    zeus_boot.LUA += lua('zeus', os.path.join(work, 'prof'))
    zeus_boot.QUIET = 600
    z = zeus_boot.Zeus(os.path.join(work, 'mame'), os.path.join(work, 'disk.chd'), seconds=20000)
    try:
        z.boot()
        z.send('cd /z/perf; %s\r' % command)
        text = z.expect('@@END')
        z.expect('\n#')
        z.halt()
    finally:
        z.close()
    return text


def run(a):
    tests = a.test or TESTS
    work = os.path.abspath(a.work)
    shutil.rmtree(os.path.join(work, 'prof'), ignore_errors=True)
    os.makedirs(os.path.join(work, 'prof'))
    text = {'wega': run_wega, 'zeus': run_zeus}[a.system](work, 'sh run ' + ' '.join(tests) if tests != ['ramdisk'] else 'sh ramdisk', a.ram).replace('\r', '').replace('\0', '')
    with open(os.path.join(work, 'console.txt'), 'w') as f:
        f.write(text)
    rows = []
    for n, t in re.findall(r'(?s)@@E (\w+)\n(.*?)(?=@@B|@@END|\Z)', text):
        p = profile(os.path.join(work, 'prof', n + '.prof'))
        k = sum(p[2].values())
        idle = sum(c for x, c in p[2].items() if x in idle_of(work))
        rows.append(dict(test=n, time='%.2f' % p[0], cpu_user=p[1], cpu_kernel=k - idle, cpu_idle=idle, **figures(t)))
    with open(os.path.join(work, 'result.csv'), 'w', newline='') as f:
        w = csv.DictWriter(f, ['test', 'time', 'cpu_user', 'cpu_kernel', 'cpu_idle', 'real', 'user', 'sys'] + FIGURES, lineterminator='\n')
        w.writeheader()
        w.writerows(rows)
    show(rows)
    return 0 if tests == ['ramdisk'] or len(rows) == len(tests) else 1


def profile(path):
    """time, samples of the programs, {address: samples of the kernel}"""
    with open(path) as f:
        x = [line.split() for line in f]
    return float(x[0][1]), int(x[1][1]), {int(p, 16): int(n) for p, n in x[2:]}


def symbols(work):
    """the functions of the kernel in the order of their addresses, as the program counter shows them: segment << 16 | offset"""
    r = []
    with open(os.path.join(work, 'kernel.nm')) as f:
        for line in f:
            m = re.match(r'\s*([0-9a-fA-F]+)\s+([Tt])\s+(\S+)', line)
            if m:
                v = int(m.group(1), 16)
                r.append(((v >> 24 & 0x7f) << 16 | v & 0xffff, m.group(3)))
    return sorted(r)


def idle_of(work):
    return {a for a, n in symbols(work) if n in ('_waitloc', 'waitloc')}


def top(a):
    sec, user, hist = profile(os.path.join(a.work, 'prof', a.test + '.prof'))
    sym = symbols(a.work)
    at = [s[0] for s in sym]
    total = user + sum(hist.values())
    fn = {}
    for pc, n in hist.items():
        i = bisect.bisect_right(at, pc) - 1
        k = sym[i][1] if i >= 0 and sym[i][0] >> 16 == pc >> 16 else '%06x' % pc
        fn[k] = fn.get(k, 0) + n
    print('%s: %.1f s, %d samples: programs %.1f %%, kernel %.1f %% (idle in it: waitloc)' % (a.test, sec, total, 100 * user / total, 100 * sum(hist.values()) / total))
    for k, n in sorted(fn.items(), key=lambda x: -x[1])[:a.n]:
        print('%6.1f %%  %7.3f s  %s' % (100 * n / total, sec * n / total, k))


def show(rows):
    print('%-6s %8s  %6s %6s %6s  %7s %7s  %8s %7s %6s' % ('test', 'seconds', 'prog%', 'kern%', 'idle%', 'reads', 'writes', 'commands', 'blocks', 'busy%'))
    for r in rows:
        t = max(1, r['cpu_user'] + r['cpu_kernel'] + r['cpu_idle'])
        print('%-6s %8s  %6.1f %6.1f %6.1f  %7s %7s  %8s %7s %6s' % (r['test'], r['time'], *(100 * r[k] / t for k in ('cpu_user', 'cpu_kernel', 'cpu_idle')), r['block reads'], r['block writes'],
              r['disk0 I/O'], r['disk0 blocks'], r['disk0 busy']))


def compare(a):
    old, new = ({r['test']: r for r in csv.DictReader(open(p))} for p in (a.old, a.new))
    bad = 0
    print('%-6s %9s %9s %8s   %s' % ('test', 'old', 'new', 'change', 'figures of the kernel that changed by more than the limit'))
    for t in old:
        if t not in new:
            print('%-6s missing' % t)
            bad = 1
            continue
        o, n = float(old[t]['time']), float(new[t]['time'])
        c = 100 * (n - o) / o
        limit = max(a.limit, LIMIT.get(t, 0))
        bad |= c > limit
        d = [(k, int(old[t][k] or 0), int(new[t][k] or 0)) for k in FIGURES if k in old[t] and k in new[t]]
        print('%-6s %9.2f %9.2f %+7.1f %%%s  %s' % (t, o, n, c, ' !' if c > limit else '  ', ', '.join(
            '%s %d -> %d' % x for x in d if abs(x[2] - x[1]) > max(5, a.limit / 100 * x[1]))))
    return int(bad)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('disk')
    p.add_argument('system', choices=['wega', 'zeus'])
    p.add_argument('--built', required=True)
    p.add_argument('--out', required=True)
    p.add_argument('--kernel')
    p.add_argument('--tape')
    p.set_defaults(f=disk)
    p = sub.add_parser('run')
    p.add_argument('system', choices=['wega', 'zeus'])
    p.add_argument('work')
    p.add_argument('test', nargs='*')
    p.add_argument('--ram', default='1m')
    p.set_defaults(f=run)
    p = sub.add_parser('top')
    p.add_argument('work')
    p.add_argument('test')
    p.add_argument('-n', type=int, default=25)
    p.set_defaults(f=top)
    p = sub.add_parser('compare')
    p.add_argument('old')
    p.add_argument('new')
    p.add_argument('--limit', type=float, default=2)
    p.set_defaults(f=compare)
    a = ap.parse_args()
    return a.f(a)


if __name__ == '__main__':
    sys.exit(main())
