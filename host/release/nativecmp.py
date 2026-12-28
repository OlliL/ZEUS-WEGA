#!/usr/bin/env python3
"""nativecmp.py wega|zeus INSTALL TREE: the install tree of a native build (host/tools/nativebuild.sh, or /z/install out of the image of a disk,
275 step 12) against the list expected-*321.csv; what differs from the list is held against TREE, the install tree of a checkall. No fault is
what a native build cannot have alike:
  - the archives of ar: the dates, owners and modes in the heads of the members (on the host ar writes fixed ones); every member must be the same
  - /wega: the date "Generated" (its length may differ: the year 2026 is 126)
  - lib/adventure of the games: it saves its memory with the buffers of stdio; the size must be the same and at most 400 bytes differ
  - cmp.n.d.m, cmp.t.d.m of ZEUS: nroff and troff save their registers with the date (4 bytes)
Exit status 1 when anything else differs, is missing or too many."""
import contextlib
import io
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mkexpected as X  # noqa: E402


def members(d):
    """[(name, contents)] of an archive (magic 2 bytes; head 26: name 14, date 4, uid, gid, mode 2, size 4), None when it is none"""
    o, r = 2, []
    while o < len(d):
        if o + 26 > len(d):
            return None
        size = struct.unpack('>I', d[o + 22:o + 26])[0]
        r.append((d[o:o + 14].split(b'\0')[0], d[o + 26:o + 26 + size]))
        o += 26 + size + (size & 1)
    return r if o in (len(d), len(d) + 1) else None


def date(d):
    return re.sub(rb'Generated \d+/\d+/\d+ \d+:\d+:\d+', b'Generated', d)


def why(p, a, b):
    """the reason a difference is none, or None"""
    if a[:2] == b[:2] and members(a) and members(a) == members(b):
        return '%d members the same, only their heads differ' % len(members(a))
    if p == '/wega':
        x, y = (re.search(rb'Generated \d+/\d+/\d+ \d+:\d+:\d+', d) for d in (a, b))
        if x and y and len(a) - len(b) in range(len(x[0]) - len(y[0]), len(x[0]) - len(y[0]) + 2):
            return 'the date of the build; the rest is not compared, the addresses move with it' if len(x[0]) != len(y[0]) else \
                ('the date of the build' if date(a) == date(b) else None)
    if p.endswith('/lib/adventure') and len(a) == len(b) and sum(x != y for x, y in zip(a, b)) <= 400:
        return 'the saved memory: the buffers of stdio'
    if p in ('/usr/lib/macros/cmp.n.d.m', '/usr/lib/macros/cmp.t.d.m') and len(a) == len(b):
        d = [(x, y) for x, y in zip(a, b) if x != y]  # the registers dw, mo, dy, yr: on the host Monday, 13.8.84
        if len(d) <= 4 and all(y in (2, 8, 13, 84) for x, y in d):
            return 'the date of the build in the registers of nroff, troff'
    return None


def main():
    if len(sys.argv) != 4 or sys.argv[1] not in ('wega', 'zeus'):
        sys.exit(__doc__)
    sysname, new, tree = sys.argv[1:]
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        X.check(new, X.LISTZ if sysname == 'zeus' else X.LIST)
    lines, bad = out.getvalue().splitlines(), 0
    for s in lines[:-1]:
        kind, p = s.split(None, 1)
        r = None
        if kind == 'differs' and os.path.isfile(tree + p):
            r = why(p, *(open(t + p, 'rb').read() for t in (new, tree)))
        bad += r is None
        print('%-9s %s%s' % ('ok' if r else 'FAULT', p, ': ' + r if r else ': ' + kind))
    print(lines[-1])
    print('nativecmp %s: %s' % (sysname, '%d faults' % bad if bad else 'no fault'))
    return bad != 0


if __name__ == '__main__':
    sys.exit(main())
