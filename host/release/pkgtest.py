#!/usr/bin/env python3
"""pkgtest.py - the three floppies of the packages (learn1, learn2, games) installed in MAME with their INSTALL, as their README says, on the
WEGA that installtest.py has installed; then learn and the games are started (increment 275, step 6).

  pkgtest.py IMAGES DISK.chd WORK

IMAGES: the images of make release (build/wega/images); DISK.chd: the disk of installtest.py (copied into WORK: MAME writes into it).
The system starts with the start disk in the first drive (it loads the coupling software: without it the floppies cannot be reached), NMI at the
16-bit monitor: multi-user, login wega. Then every file of the packages is looked for on the disk (expected-wega.csv: type, mode, owner,
data). The console goes to WORK/console.log. Exit status 0: all as expected."""
import csv
import os
import shutil
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'tools'))
sys.path.insert(0, HERE)
import paths  # noqa: E402
from mamerun import Session  # noqa: E402
from installtest import GEO, ask, wait_any  # noqa: E402
import mkdisk  # noqa: E402

FLOPPIES = ('learn1', 'learn2', 'games')
# a program, then pairs: the text to wait for, the answer
PROGRAMS = [
    ('/z/bin/learn', [('files', 'files'), ('\n', ''), ('$ ', 'bye')]),
    ('/z/games/fortune', []),
    ('/z/games/wump', [('nstructions', 'n'), ('oom', '\x7f')]),
    ('/z/games/arithmetic', [('=', '\x7f')]),
    ('/z/games/adventure', [('nstructions', 'no'), ('building', 'quit'), ('?', 'yes')]),
]


def command(m, cmd, timeout=900):
    """a command at the shell; -> its output"""
    time.sleep(1)
    m.send(cmd + " ; echo '=EN''D='\r", parity=True)
    return m.expect('\n=END=', timeout)


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__.split('\n\n')[1])
    images, disk, work = [os.path.abspath(x) for x in sys.argv[1:]]
    os.makedirs(work, exist_ok=True)
    hard, bad = os.path.join(work, 'disk.chd'), 0
    shutil.copy(disk, hard)
    with Session('p8000_16', work=work, hard=hard, flop={1: os.path.join(images, 'start', 'start.raw')}, seconds=20000) as m:
        ask(m, 'Press RETURN', '', 120)
        m.expect('Press NMI', 300)
        m.control('nmi')
        if wait_any(m, ['NO SYNC!', 'login:'], 1800) == 0:	# issue #757: the count of sa.mkfs was one too high
            sys.exit('pkgtest: fsck has repaired the root at the first start after the installation')
        m.send('wega\r', parity=True)
        m.expect('assword:', 60)
        m.send('root\r', parity=True)
        m.expect('#', 120)
        for f in FLOPPIES:
            m.insert(2, os.path.join(images, 'packages', f + '.raw'))
            out = command(m, 'cd /tmp ; tar -xv README INSTALL')
            print('pkgtest: %s: %s' % (f, ' '.join(out.split('\n', 1)[-1].split())[:200]), flush=True)
            time.sleep(1)
            m.send("csh INSTALL ; echo '=EN''D='\r", parity=True)
            while wait_any(m, ['(j/n): ', '\n=END='], 3600) == 0:
                time.sleep(0.5)
                m.send('j\r', parity=True)
            command(m, 'rm README INSTALL')
            m.eject(2)
        for prog, dialogue in PROGRAMS:
            time.sleep(1)
            m.send(prog + " ; echo '=EN''D='\r", parity=True)
            try:
                for text, answer in dialogue:
                    m.expect(text, 120)
                    time.sleep(1)
                    m.send(answer + ('' if answer == '\x7f' else '\r'), parity=True)
                m.expect('#' if dialogue and dialogue[-1][1] == '\x7f' else '\n=END=', 120)	# DEL ends the rest of the line of the csh too
                print('ok   %s' % prog, flush=True)
            except TimeoutError as e:
                bad += 1
                print('FAIL %s: %s' % (prog, e), flush=True)
                break			# the program still runs: the next command would go to it
        else:
            command(m, 'sync')
        time.sleep(5)
    back = os.path.join(work, 'disk.raw')
    subprocess.run([paths.CHDMAN, 'extracthd', '-i', hard, '-o', back, '-f'], check=True, capture_output=True)
    pkg = tuple('/' + r['source'] for r in csv.DictReader(open(os.path.join(paths.REPO, 'host', 'floppies', 'packages.csv'))))
    rows = [r for r in csv.DictReader(open(mkdisk.LIST))
            if r['path'].startswith('/z/') or any(r['path'] == p or r['path'].startswith(p + '/') for p in pkg)]
    tree = os.path.join(os.path.dirname(images), 'root')
    kernel = os.path.join(tree, 'wega')
    try:
        mkdisk.check(back, rows, mkdisk.md_sizes(kernel), GEO[1] * GEO[2], kernel, {0: 0, 2: 0, 3: 0, 4: 0}, tree, {})	# no page is packed on these floppies
    except SystemExit as e:
        print(e)
        bad += 1
    return bad > 0


if __name__ == '__main__':
    sys.exit(main())
