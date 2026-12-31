#!/usr/bin/env python3
"""installtest.py - the installation of WEGA in MAME from the start disk and the 14 installation floppies, as the
manual does it (increment 180, step 3); the disk is compared with host/release/expected-wega.csv afterwards.

  installtest.py IMAGES WORK [TREE]

IMAGES: the directory of the images of make release (build/wega/images: floppies/root1.raw .. usr9.raw, start/start.raw);
WORK: the scratch of MAME (host/tools/mamerun.py: its own process, its files in WORK; nothing else is stopped); TREE: the install
tree, for the check (default: IMAGES/../root).

The dialogue (the console log of an installation on a real P8000, www.pofo.de/P8000/notes/install/install_WEGA_3.1.log, and
the owner, 2026-12-21: which floppy lies in which drive when):
- An empty disk, ROB K5504.50 (1024/5/18). The start disk in drive 0, drive 1 empty. RETURN at the 8-bit monitor (it loads the
  coupling software from the start disk and goes on by itself), RETURN at the 16-bit one, O U: the boot loader of the start disk; boot.
- ud(0,0)sa.format: type 4, no bad tracks, format from cylinder 0, PAR and BTT written. ud(0,0)sa.mkfs: 13000 blocks md(0,0) (/usr),
  7000 blocks md(0,16000) (/).
- ud(0,0)sa.install with the start disk in drive 0 and drive 1 empty; when it is loaded (it asks the date) the start disk
  comes out of drive 0 and root1 goes into drive 1: input fd(1,0), output md(0,16000); every question of a floppy answered A
  (all), at "next input disk" the next floppy into drive 1 (root1 .. root5). Then the start disk back into drive 0, drive 1
  empty, sa.install again: usr1 .. usr9 to md(0,0).
- RETURN at the boot loader: the kernel md(0,16000)wega, single-user; /etc/new.install: j (make /tmp and /z), the sizes as
  given (RETURN, RETURN); sync.
Then the disk is read (chdman extracthd) and every entry of the list is looked for on it (mkdisk.py check); the files that the
running system writes (RUNTIME) are reported, not counted. The console goes to WORK/console.log. Exit status 0: all as expected."""
import csv
import os
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'tools'))
sys.path.insert(0, HERE)
import paths  # noqa: E402
from mamerun import Session  # noqa: E402
import mkdisk  # noqa: E402

GEO = (1024, 5, 18)
DATE = time.strftime('%m/%d/%y', time.gmtime(mkdisk.reldate.seconds()))
RUNTIME = ('/etc/mnttab', '/etc/utmp')	# written by mount (/etc/mfs of new.install) and by init (3.21 delivers an empty utmp)


def wait_any(m, texts, timeout):
    """wait until one of texts appears; -> its index (what came before it is dropped)"""
    end = time.time() + timeout
    texts = [t.encode('latin-1') for t in texts]
    while time.time() < end:
        s = m.strip7()
        hits = [(s.find(t), k) for k, t in enumerate(texts) if s.find(t) >= 0]
        if hits:
            i, k = min(hits)
            m.buf = m.buf[i + len(texts[k]):]
            return k
        if m.proc.poll() is not None:
            break
        m._pump()
        time.sleep(0.05)
    raise TimeoutError('none of %r; last output: %r' % (texts, m.strip7()[-300:]))


def ask(m, prompt, answer, timeout=300, parity=False):
    m.expect(prompt, timeout)
    time.sleep(0.3)
    m.send(answer + '\r', parity=parity)


def boot_sa(m, prog):
    """at the prompt ': ' of the boot loader: load a standalone program from the start disk"""
    m.send('ud(0,0)%s\r' % prog)


def install(m, flop, names, out):
    """sa.install of the floppies names into the file system out; the start disk in drive 1 at the start, drive 2 empty"""
    boot_sa(m, 'sa.install')
    m.expect('Enter Date (MM/DD/YY) : ', 300)
    m.eject(1)                          # sa.install is loaded: the start disk out, the first floppy into drive 2
    m.insert(2, os.path.join(flop, names[0] + '.raw'))
    time.sleep(0.3)
    m.send(DATE + '\r')
    ask(m, 'input file system : ', 'fd(1,0)')
    ask(m, 'output file system : ', out)
    k = 0
    while True:
        w = wait_any(m, ['(n/y/a/A/q/Q) ? : ', 'next input disk ? (y/n) : '], 3600)
        time.sleep(0.3)
        if w == 0:
            m.send('A\r')
            continue
        k += 1
        if k == len(names):
            m.send('n\r')
            break
        m.insert(2, os.path.join(flop, names[k] + '.raw'))
        print('installtest: %s' % names[k], flush=True)
        m.send('y\r')
    m.expect('Exit called', 300)
    m.expect(': ', 60)


def main():
    if len(sys.argv) not in (3, 4):
        sys.exit(__doc__.split('\n\n')[1])
    images, work = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
    tree = os.path.abspath(sys.argv[3]) if len(sys.argv) == 4 else os.path.join(os.path.dirname(images), 'root')
    flop, start = os.path.join(images, 'floppies'), os.path.join(images, 'start', 'start.raw')
    os.makedirs(work, exist_ok=True)
    raw, hard = os.path.join(work, 'empty.raw'), os.path.join(work, 'disk.chd')
    with open(raw, 'wb') as h:
        h.truncate(GEO[0] * GEO[1] * GEO[2] * mkdisk.BS)
    subprocess.run([paths.CHDMAN, 'createhd', '-i', raw, '-o', hard, '-chs', '%d,%d,%d' % GEO, '-ss', '512', '-c', 'none', '-f'],
                   check=True, capture_output=True)
    os.remove(raw)
    t0 = time.time()
    with Session('p8000_16', work=work, hard=hard, flop={1: start}, seconds=20000) as m:
        ask(m, 'Press RETURN', '', 120)         # with the start disk the 8-bit monitor goes on by itself (the coupling software)
        ask(m, 'Press NMI', '', 300)            # no NMI: the monitor
        ask(m, '*', 'O U', 60)
        ask(m, '> ', 'boot', 120)
        m.expect(': ', 120)
        print('installtest: sa.format', flush=True)
        boot_sa(m, 'sa.format')
        ask(m, 'Which Typ ? (No./n/q) ', '4')
        ask(m, 'Parameter for Drive ok ? (y/l/p/q)', 'y')
        ask(m, 'Manual Input of bad Track of Drive 0 (y/n/q) ? ', 'n')
        ask(m, 'Format Begin: Cylinder (a/Start-Cylinder) ', 'a')
        ask(m, '? (y/n/q) ', 'y')
        ask(m, 'Rewrite PAR&BTT from WDC-RAM to HD-Drive 0 ? (y/n)', 'y', 7200)
        ask(m, "End of 'sa.format' (y/n) ? ", 'y')
        m.expect(': ', 120)
        for size, fs in (('13000', 'md(0,0)'), ('7000', 'md(0,16000)')):
            print('installtest: sa.mkfs %s' % fs, flush=True)
            boot_sa(m, 'sa.mkfs')
            ask(m, 'file system size: ', size)
            ask(m, 'file system: ', fs)
            m.expect('Exit called', 600)
            m.expect(': ', 60)
        print('installtest: root1', flush=True)
        install(m, flop, ['root%d' % k for k in range(1, 6)], 'md(0,16000)')
        m.eject(2)                              # the start disk back for the next standalone program
        m.insert(1, start)
        print('installtest: usr1', flush=True)
        install(m, flop, ['usr%d' % k for k in range(1, 10)], 'md(0,0)')
        m.eject(2)
        print('installtest: the kernel, /etc/new.install', flush=True)
        m.send('\r')                            # the default kernel md(0,16000)wega
        m.expect('Single-User Mode', 900)
        ask(m, '#', '/etc/new.install', 120, parity=True)
        ask(m, '(j/n) : ', 'j', 300, parity=True)
        ask(m, '(Standard 4000) : ', '', 120, parity=True)
        ask(m, '(Standard 60732) : ', '', 120, parity=True)
        m.expect('init 2', 7200)
        ask(m, '#', 'sync', 120, parity=True)
        m.expect('#', 120)
        time.sleep(5)
    print('installtest: %d minutes in MAME' % ((time.time() - t0) // 60), flush=True)
    back = os.path.join(work, 'disk.raw')
    subprocess.run([paths.CHDMAN, 'extracthd', '-i', hard, '-o', back, '-f'], check=True, capture_output=True)
    pkg = tuple('/' + r['source'] for r in csv.DictReader(open(os.path.join(paths.REPO, 'host', 'floppies', 'packages.csv'))))
    rows = [r for r in csv.DictReader(open(mkdisk.LIST))	# the packages are installed by hand, from floppies of their own
            if not r['path'].startswith('/z/') and not any(r['path'] == p or r['path'].startswith(p + '/') for p in pkg)]
    rows, pages = mkdisk.packed(rows, tree, os.path.join(paths.REPO, 'build', 'wega', 'tree', 'host', 'pack', 'pack'))
    kernel = os.path.join(tree, 'wega')
    parts = mkdisk.md_sizes(kernel)
    try:
        mkdisk.check(back, [r for r in rows if r['path'] not in RUNTIME], parts, GEO[1] * GEO[2], kernel, {0: 0, 2: 0, 3: 0, 4: 0}, tree, pages)
    except SystemExit as e:
        print(e)
        return 1
    print('installtest: not compared (written by the running system): %s' % ' '.join(RUNTIME))
    return 0


if __name__ == '__main__':
    sys.exit(main())
