#!/usr/bin/env python3
"""placement.py - the place of every file of src/ in the tree of increment 178 (src/common, src/wega), from the rules of
host/increments/178-final-structure.md, section "Placement of the packages". Not kept by hand: the CSV is written from the
rules below, checked, and the move (4d, 4e) works from it.

  placement.py csv [FILE]     write the CSV (default tmp/tmp/placement.csv): path, target, package, reason
  placement.py check          every file of src/ has exactly one target; a package is never split; print the counts
  placement.py list [TARGET]  the packages of a target (wega, common, ...)

Targets: src/common/..., src/wega/..., `split` (a Makefile of a directory: each side gets its own, written by the move),
`stay` (the top of src/: the build), host/... (moved out of src/), `delete`.
"""
import csv
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, '..', '..'))

# owner 2026-12-20: the packages of src/wega (made with the shipped cc/scc, or the kernel and the machine)
WEGA_CMD = {
    'standalone': 'cc, as: the standalone programs of the P8000',
    'BOOT0': 'cc, as: the boot block of the P8000',
    'copydisk': 'the P8000 floppies', 'format': 'the P8000 floppies', 'verify': 'the P8000 floppies',
    'pburn': 'the EPROM programmer of the P8000', 'getud.c': 'the 8-bit part', 'putud.c': 'the 8-bit part',
    'doscopy': 'cc: DOS disks',
    'fse': 'scc: the screen editor of WEGA',
    'gld.c': 'scc', 'bcmp.c': 'only in WEGA', 'bd.c': 'only in WEGA', 'dfilter.c': 'only in WEGA',
    'tar.c': 'cc, other than in ZEUS', 'dump.c': 'cc, other than in ZEUS', 'restor.c': 'cc, other than in ZEUS',
    'dumpdir.c': 'cc, other than in ZEUS',
    'UGETT1.sh': 'a shell script only of WEGA', 'mlf.sh': 'a shell script only of WEGA',
    'new.install.sh': 'a shell script only of WEGA', 'uuclear.sh': 'a shell script only of WEGA',
    'sysgen.sh': 'a shell script only of WEGA',
}
WEGA_HEAD = {'sys/koppel.h', 'sys/pk.p', 'sys/sio.h', 'sys/sioconst.h', 'sys/z.out.h'}
WEGA_ETC = {'default/dos', 'whois', 'mnttab', 'motd', 'ttytype', 'termcap', 'dot.cshrc'}
DIR_MAKEFILES = ('Makefile', 'Make.vars', 'Make.1', 'Make.2', 'Make.3', 'Make.4', 'Make.5', '.gitignore')


def files():
    out = subprocess.run(['git', 'ls-files', 'src'], cwd=REPO, stdout=subprocess.PIPE, universal_newlines=True,
                         check=True).stdout
    return [l for l in out.splitlines() if l]


def place(path):
    """(target, package, reason) of a file of src/"""
    p = path.split('/')[1:]		# without src/
    top = p[0]
    if len(p) == 1:
        if top in ('Makefile', 'mkdirs.sh', 'chksys.sh'):
            return 'stay', 'src', 'the build of the tree'
        if top == 'COVERAGE.md':
            return 'host/COVERAGE.md', 'src', 'the state of WEGA until ZEUS begins (owner 2026-12-20)'
        if top == 'make_linux.sh':
            return 'delete', 'src', 'owner 2026-12-20'
    rest = '/'.join(p[1:])
    if top == 'uts':
        return 'src/wega/' + '/'.join(p), 'uts', 'the kernel (owner)'
    if top == 'man':
        return 'src/wega/' + '/'.join(p), 'man', 'the manual pages, German (owner 2026-12-20)'
    if top == 'lib':
        pkg = 'lib/' + p[1] if len(p) > 2 else 'lib'
        if len(p) == 2 and p[1] in DIR_MAKEFILES:
            return 'src/common/' + '/'.join(p), 'lib', 'the Makefile of lib (all libraries are common)'
        why = 'an old library: old/libc in step 5' if p[1].startswith('old') else 'a library of both systems'
        return 'src/common/' + '/'.join(p), pkg, why
    if top == 'head':
        if rest in DIR_MAKEFILES:
            return 'split', 'head', 'each side installs its headers'
        if rest in WEGA_HEAD:
            return 'src/wega/' + '/'.join(p), 'head/' + rest, 'a header only of WEGA (owner 2026-12-20)'
        why = 'a header of the old compilers: old/ in step 5' if p[1].startswith('old') else 'a header of both systems'
        return 'src/common/' + '/'.join(p), 'head/' + rest, why
    if top == 'etc':
        if rest in DIR_MAKEFILES:
            return 'split', 'etc', 'each side installs its files'
        if rest in WEGA_ETC:
            return 'src/wega/' + '/'.join(p), 'etc/' + rest, 'the configuration of the P8000 (owner 2026-12-20)'
        if rest == 'dirs':
            return 'src/common/' + '/'.join(p), 'etc/dirs', 'the directories of the root (make dirs of common/etc)'
        return 'src/common/' + '/'.join(p), 'etc/' + rest, 'a file of both systems (owner 2026-12-20)'
    if top == 'cmd':
        if len(p) == 2 and p[1] in DIR_MAKEFILES:
            return 'split', 'cmd', 'each side gets the parts of its commands'
        name = p[1]
        pkg = 'cmd/' + name
        if name in WEGA_CMD:
            return 'src/wega/' + '/'.join(p), pkg, WEGA_CMD[name]
        return 'src/common/' + '/'.join(p), pkg, 'Zilog\'s original or made with an old compiler (owner 2026-12-20)'
    return None, None, 'no rule'


def table():
    return [(f,) + place(f) for f in files()]


def check(rows):
    bad = [r for r in rows if r[1] is None]
    for r in bad:
        print('no rule: %s' % r[0])
    pk = {}
    for f, t, p, _ in rows:
        side = t.split('/')[1] if t and t.startswith('src/') else t
        pk.setdefault(p, set()).add(side)
    split = {p: s for p, s in pk.items() if len(s - {'split'}) > 1 and p not in ('src',)}
    for p, s in sorted(split.items()):
        print('package split: %s %s' % (p, sorted(s)))
    tgt = [r[1] for r in rows if r[1] and r[1].startswith('src/')]
    dup = len(tgt) - len(set(tgt))
    if dup:
        print('%d targets twice' % dup)
    cnt = {}
    for f, t, p, _ in rows:
        k = t.split('/')[1] if t and t.startswith('src/') else t
        cnt[k] = cnt.get(k, 0) + 1
    print(' '.join('%s %d' % kv for kv in sorted(cnt.items(), key=lambda kv: str(kv[0]))), '(files)')
    return 1 if bad or split or dup else 0


def main():
    a = sys.argv[1:] or ['check']
    rows = table()
    if a[0] == 'csv':
        out = a[1] if len(a) > 1 else os.path.join(REPO, 'tmp', 'tmp', 'placement.csv')
        with open(out, 'w', newline='') as fh:
            w = csv.writer(fh)
            w.writerow(['path', 'target', 'package', 'reason'])
            w.writerows(rows)
        print(out)
        return check(rows)
    if a[0] == 'check':
        return check(rows)
    if a[0] == 'list':
        want = a[1] if len(a) > 1 else None
        pk = {}
        for f, t, p, why in rows:
            side = t.split('/')[1] if t and t.startswith('src/') else t
            if want is None or side == want:
                pk.setdefault((side, p), [0, why])[0] += 1
        for (side, p), (n, why) in sorted(pk.items()):
            print('%-7s %-28s %4d  %s' % (side, p, n, why))
        return 0
    print(__doc__)
    return 2


if __name__ == '__main__':
    sys.exit(main())
