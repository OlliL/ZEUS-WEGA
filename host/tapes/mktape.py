#!/usr/bin/env python3
"""mktape.py: the installation tape of ZEUS 3.21 as a SIMH .tap (increment 270) from the install tree of the ZEUS build, the tables
in install/ and, for what has no source yet, the files in missing/ (README.md).

Usage: mktape.py --tree INSTALL.zeus --out TAP [--compare TAP]

--compare: the original tape; the first difference of every file of the tape is named. Exit status 1: a file is missing in
the tree, or the tapes differ. A file of missing/ that the tree has too, byte for byte, is named: empty its column "source"
and delete it.
"""
import argparse
import csv
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
import zeustape as Z  # noqa: E402

HEADER = 40			# the header of a nonsegmented s.out file with one segment


class Files:
    def __init__(self, tree):
        self.tree, self.bad, self.used = tree, [], set()

    def get(self, path, source):
        p = os.path.join(self.tree, path)
        try:
            if source:
                self.used.add(source)
                with open(os.path.join(HERE, 'missing', source), 'rb') as f:
                    d = f.read()
                if os.path.isfile(p):
                    with open(p, 'rb') as f:
                        if f.read() == d:
                            print('mktape: the tree has it now: %s' % source)
                return d
            with open(p, 'rb') as f:
                return f.read()
        except OSError:
            self.bad.append(source or path)
            return b''


def table(name):
    with open(os.path.join(HERE, 'install', name + '.csv'), newline='') as f:
        return list(csv.DictReader(f))


def dump(files, t):
    dirs = {}
    with open(os.path.join(HERE, 'install', t['name'] + '.dir')) as f:
        for line in f:
            w = line.rstrip('\n').split(' ')
            if w[0] == 'dir':
                cur = dirs.setdefault(int(w[1]), bytearray())
            else:
                cur += struct.pack('>H14s', int(w[0]), w[1].encode())
    rows = table(t['name'])
    d = Z.Dump(int(t['date']), int(t['ddate']), t['label'])
    inos = {int(r['ino']) for r in rows}
    d.maps(inos | Z.from_ranges(t['rest']), inos, int(t['clri']), int(t['bits']))
    for r in rows:
        ino, mode, size, data = int(r['ino']), int(r['mode'], 8), int(r['size']), b''
        if mode & Z.IFMT == Z.IFDIR:
            data = bytes(dirs[ino])
        elif mode & Z.IFMT == Z.IFREG and r['path']:
            data = files.get(r['path'], r['source'])
        if mode & Z.IFMT in (Z.IFDIR, Z.IFREG) and len(data) != size and not files.bad:
            sys.exit('mktape: %s: %d bytes, the table has %d' % (r['path'], len(data), size))
        di = struct.pack('>HHHHi40siii', mode, int(r['nlink']), int(r['uid']), int(r['gid']), size, bytes.fromhex(r['addr']),
                         int(r['atime']), int(r['mtime']), int(r['ctime']))
        d.inode(ino, di, Z.blocks(data, bytes.fromhex(r['slack'])))
    return d.end()


def tar(files, t):
    a = Z.Tar()
    for r in table(t['name']):
        data = b'' if r['link'] else files.get(r['path'], r['source'])
        a.file(r['path'], int(r['mode'], 8), int(r['uid']), int(r['gid']), int(r['mtime']), r['link'], data, bytes.fromhex(r['slack']))
    return a.end()


def compare(new, orig):
    bad = 0
    a, b = Z.tap_read(new), Z.tap_read(orig)
    if len(a) != len(b):
        print('mktape: %d files, the original has %d' % (len(a), len(b)))
        bad = 1
    for i, (x, y) in enumerate(zip(a, b)):
        if x == y:
            continue
        bad = 1
        p, q = b''.join(x), b''.join(y)
        at = next((k for k in range(min(len(p), len(q))) if p[k] != q[k]), min(len(p), len(q)))
        print('mktape: file %d differs: %d and %d records, first at byte %d (block %d): %s / %s' % (
            i, len(x), len(y), at, at // Z.TBLOCK, p[at:at + 8].hex(), q[at:at + 8].hex()))
    if not bad:
        with open(new, 'rb') as f, open(orig, 'rb') as g:
            bad = f.read() != g.read()
        print('mktape: %s' % ('the images differ' if bad else 'identical with the original'))
    return bad


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--tree', required=True)
    ap.add_argument('--out', required=True)
    ap.add_argument('--compare')
    a = ap.parse_args()
    files, out = Files(a.tree), []
    for t in table('tape'):
        kind, name, rec = t['kind'], t['name'], int(t['record'])
        if kind == 'dump':
            d = dump(files, t)
        elif kind == 'tar':
            d = tar(files, t)
        elif kind == 'image':
            d = files.get(name, '')[HEADER:]
        else:
            d = files.get(name, name)
        out.append((d + b'\0' * (-len(d) % rec), rec))
    if files.bad:
        sys.exit('mktape: missing in %s:\n  %s' % (a.tree, '\n  '.join(files.bad)))
    left = {os.path.relpath(os.path.join(p, f), os.path.join(HERE, 'missing')) for p, _, fs in os.walk(os.path.join(HERE, 'missing')) for f in fs} - files.used
    if left:
        print('mktape: not used in missing/: %s' % ' '.join(sorted(left)))
    Z.tap_write(a.out, out)
    print('mktape: %s, %d files, %d bytes' % (a.out, len(out), os.path.getsize(a.out)))
    if a.compare and compare(a.out, a.compare):
        sys.exit(1)


if __name__ == '__main__':
    main()
