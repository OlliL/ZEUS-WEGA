#!/usr/bin/env python3
"""placement.py - the place of every file of src/ in the tree of increment 178 (src/common, src/wega), from the rules of
host/increments/178-final-structure.md, section "Placement of the packages". Not kept by hand: the CSV is written from the
rules below, checked, and the move (4d, 4e) works from it.

  placement.py csv [FILE]     write the CSV (default tmp/tmp/placement.csv): path, target, package, reason
  placement.py check          every file of src/ has exactly one target; a package is never split; print the counts
  placement.py list [TARGET]  the packages of a target (wega, common, ...)
  placement.py move           git mv of every file to its target (the Makefiles of the directories to both sides), then
                              the relative paths of the Makefiles, scripts and #include lines turned to the new places

Targets: src/common/..., src/wega/..., `split` (a Makefile of a directory: each side gets its own, written by the move),
`stay` (the top of src/: the build), host/... (moved out of src/), `delete`.
"""
import csv
import re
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
WEGA_HEAD = {'sys/koppel.h', 'sys/sio.h', 'sys/sioconst.h', 'sys/z.out.h'}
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


def side_of(target):
    return target.split('/')[1] if target.startswith('src/') else None


def map_old(old, side):
    """where the old path OLD of the repository (a file, a directory, a product of the build) is now; SIDE: the side
    (common, wega) of the file that names it, for the directories that both sides have"""
    p = old.split('/')
    if p[0] != 'src' or len(p) == 1:
        return old
    if len(p) == 2:
        if p[1] in ('cmd', 'head', 'etc'):
            return 'src/%s/%s' % (side or 'common', p[1])
        if p[1] == 'lib':
            return 'src/common/lib'
        if p[1] in ('uts', 'man'):
            return 'src/wega/' + p[1]
        return old			# Makefile, mkdirs.sh, chksys.sh: the top of src
    t, _, _ = place(old)
    if t == 'split':
        return 'src/%s/%s' % (side or 'common', '/'.join(p[1:]))
    if t is None or not t.startswith('src/'):
        return old
    return t


REF = re.compile(r'(?:(?<![\w./$-])|(?<=-I)|(?<=-L))((?:\.\./)+(?:[\w.+-]+(?:/[\w.+-]+)*)?)')


_OLD = None


def old_tree():
    """the files and directories of src/ before the move (git HEAD, or PLACEMENT_BASE)"""
    global _OLD
    if _OLD is None:
        out = subprocess.run(['git', 'ls-tree', '-r', '--name-only', os.environ.get('PLACEMENT_BASE', 'HEAD'), 'src'], cwd=REPO, stdout=subprocess.PIPE,
                             universal_newlines=True, check=True).stdout.split()
        t = set(out)
        for f in out:
            d = os.path.dirname(f)
            while d and d not in t:
                t.add(d)
                d = os.path.dirname(d)
        _OLD = t
    return _OLD


def relink_text(text, old, new, side, include_only, mapf=None):
    """the relative paths of TEXT (a file once at OLD, now at NEW) turned to the new places of what they name. A Makefile
    may run below its directory (build/X, cd old; make -f ../Makefile): the depth K (0 to 3 levels below) is the first
    at which the path names something of the old tree (a file or a directory, else the directory of a product)"""
    od, nd = os.path.dirname(old), os.path.dirname(new)
    tree = old_tree()

    def fix(m):
        ref = m.group(1)
        cands = []
        for want in ('self', 'dir'):
            if cands:
                break		# a reading that names an existing file or directory wins over one that names only a directory
            for k in range(4):
                tgt = os.path.normpath(os.path.join(od, *(['x'] * k), ref))
                if tgt.startswith('src') and ((tgt in tree) if want == 'self' else (os.path.dirname(tgt) in tree)):
                    r = os.path.relpath((mapf or map_old)(tgt, side), os.path.join(nd, *(['x'] * k)))
                    if ref.endswith('/') and not r.endswith('/'):
                        r += '/'
                    cands.append(r)
        if not cands or any(os.path.normpath(r) == os.path.normpath(ref) for r in cands):
            return ref		# nothing of the old tree, or a reading at which the path still holds (it moved along)
        return cands[0]

    if not include_only:
        return REF.sub(fix, text)
    return re.sub(r'(?m)^([ \t]*#[ \t]*include[ \t]*")([^"]*)(")',
                  lambda m: m.group(1) + REF.sub(fix, m.group(2)) + m.group(3), text)


def textual(path):
    b = os.path.basename(path)
    if b in DIR_MAKEFILES or b.startswith('Make') or b.endswith('.mk'):
        return False		# the whole text (scripts are not touched: those of cmd/ are installed as they are)
    if b.endswith(('.c', '.h', '.s', '.y', '.l', '.p')):
        return True		# only #include lines
    return None			# not touched


def do_move(rows):
    """git mv of every file to its target; the Makefiles of the directories (split) to both sides; then relink"""
    def git(*a):
        subprocess.run(['git'] + list(a), cwd=REPO, check=True)
    moved = []
    for f, t, p, _ in rows:
        if t in ('stay',):
            moved.append((f, f, None))
            continue
        if t == 'delete':
            git('rm', '-q', f)
            continue
        if t == 'split':
            sub = f.split('/', 1)[1]
            a, b = 'src/common/' + sub, 'src/wega/' + sub
            os.makedirs(os.path.join(REPO, os.path.dirname(a)), exist_ok=True)
            os.makedirs(os.path.join(REPO, os.path.dirname(b)), exist_ok=True)
            git('mv', f, a)
            subprocess.run(['cp', os.path.join(REPO, a), os.path.join(REPO, b)], check=True)
            moved += [(f, a, 'common'), (f, b, 'wega')]
            continue
        os.makedirs(os.path.join(REPO, os.path.dirname(t)), exist_ok=True)
        git('mv', f, t)
        moved.append((f, t, side_of(t)))
    n = relink(moved)
    git('add', '-A', 'src', 'host')
    print('%d files moved, %d rewritten' % (len(moved), n))
    return 0


def relink(moved):
    n = 0
    for old, new, side in moved:
        kind = textual(new)
        if kind is None:
            continue
        fn = os.path.join(REPO, new)
        try:
            s = open(fn, encoding='latin-1').read()
        except OSError:
            continue
        t = relink_text(s, old, new, side, kind)
        if t != s:
            open(fn, 'w', encoding='latin-1').write(t)
            n += 1
    return n


def main():
    a = sys.argv[1:] or ['check']
    rows = table()
    if a[0] == 'move':
        if check(rows):
            return 1
        return do_move(rows)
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
