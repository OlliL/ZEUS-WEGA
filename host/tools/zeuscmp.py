#!/usr/bin/env python3
"""zeuscmp.py: the install tree of the ZEUS build against the root of ZEUS 3.21 (increment 207), with the list of the files
not yet byte-identical (host/OPEN_ZEUS, kept by hand: the safeguard, never made from COVERAGE.md).

Usage: zeuscmp.py INSTALL ROOT [OPEN]       (OPEN default host/OPEN_ZEUS)
       zeuscmp.py --write INSTALL ROOT [OPEN] writes OPEN once: every file that is not byte-identical (in both and other, in
                                              one of them only), sorted; afterwards it is kept by hand and only shrinks

The devices of ROOT (/dev) are left out: make install does not make any (only root can), the tape and the disk have them from host/tapes/install.
The lists .contents of upkeep(M) (mode, owner and name of each file of a directory) are left out: make install does not make them, mktape.py
makes them for the tape, where they are compared (increment 272).
The kernel (KERNEL: /zeus and its link) is left out (owner 2026-12-26; increment 290): INSTALL of the update makes none, ROOT has that of 3.21, ours is linked
with the sys1.o and md.o of the update. All it is linked from is compared; that both names are there and one file is checked.

Every file below INSTALL and below ROOT (not ROOT/tmp, no symbolic links) is either byte-identical or in OPEN. A file in OPEN
that is byte-identical now fails ("identical now: take it out of OPEN"), as one that is not identical and not in OPEN.
Prints one line per failure and a last line with the counts; exit status 0 when nothing failed.
"""
import filecmp
import os
import stat
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
OPEN = os.path.join(HERE, '..', 'OPEN_ZEUS')
KERNEL = ('zeus', 'zeus2_3.21')


def files(root, skip_tmp):
    out = set()
    for d, dirs, names in os.walk(root):
        if skip_tmp and os.path.abspath(d) == os.path.abspath(root):
            dirs[:] = [x for x in dirs if x != 'tmp']
        for n in names:
            p = os.path.join(d, n)
            m = os.lstat(p).st_mode
            if n != '.contents' and not (stat.S_ISLNK(m) or stat.S_ISCHR(m) or stat.S_ISBLK(m)):
                out.add(os.path.relpath(p, root))
    return out


def read_open(path):
    with open(path) as f:
        return {l.strip() for l in f if l.strip() and not l.startswith('#')}


def compare(inst, root):
    a, z = files(inst, False), files(root, True)
    same = {f for f in a & z if filecmp.cmp(os.path.join(inst, f), os.path.join(root, f), shallow=False)}
    return a | z, same, a, z


def main():
    args = sys.argv[1:]
    write = args and args[0] == '--write'
    if write:
        args = args[1:]
    if len(args) not in (2, 3):
        sys.exit(__doc__)
    inst, root = args[0], args[1]
    opath = args[2] if len(args) == 3 else OPEN
    every, same, a, z = compare(inst, root)
    if write:
        with open(opath, 'w') as f:
            f.write('# The files of ZEUS 3.21 (and of the ZEUS build) not yet byte-identical (increment 207): kept by hand, never made from\n'
                    '# COVERAGE.md; checkall fails on a file in here that is identical now, and on one not in here that is not.\n'
                    '# Written once by host/tools/zeuscmp.py --write; a path per line.\n')
            for p in sorted(every - same):
                f.write(p + '\n')
        print('zeuscmp: %d paths written to %s' % (len(every - same), opath))
        return 0
    opn = read_open(opath)
    bad = 0
    if not set(KERNEL) <= a or not os.path.samefile(*(os.path.join(inst, k) for k in KERNEL)):
        print('not built, or not one file: %s' % ' '.join(KERNEL))
        bad += 1
    every -= set(KERNEL)
    same -= set(KERNEL)
    for p in sorted(every):
        if p in opn:
            if p in same:
                print('identical now: take it out of OPEN_ZEUS: %s' % p)
                bad += 1
        elif p not in same:
            why = 'not in the ZEUS root' if p not in z else 'not built' if p not in a else 'differs'
            print('%s: %s' % (why, p))
            bad += 1
    for p in sorted(opn - every):
        print('not there any more: take it out of OPEN_ZEUS: %s' % p)
        bad += 1
    print('zeuscmp: %d identical with ZEUS 3.21, %d open, %d failed, the kernel left out' % (len(same), len(opn & (every - same)), bad))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
