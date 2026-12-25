#!/usr/bin/env python3
"""mktape.py: the installation tape of ZEUS 3.21 as a SIMH .tap (increment 270) from the install tree of the ZEUS build, the tables
in install/ and, for the old versions only the tape has, the files in missing/ (README.md).

Usage: mktape.py --tree INSTALL.zeus --out TAP [--compare TAP]

--compare: the original tape; the first difference of every file of the tape is named. Exit status 1: a file is missing in
the tree, or the tapes differ. A file of missing/ that the tree has too, byte for byte, is named: empty its column "source"
and delete it.

The lists .contents of upkeep(M), one in each directory, are not taken from anywhere: they are made from the tables, for a dump every entry of
the directory in its order, for a package its members of the directory in the order of the tar file; what differs from that
stands in contents.csv (name *: sorted; a mode: a directory, which tar does not have).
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
    def __init__(self, tree, built):
        self.tree, self.built, self.bad, self.used = tree, built, [], set()

    def top(self, name):
        """a file of the tape itself: what "make tape" built, else the one in missing/"""
        p = os.path.join(self.built or '', name)
        if self.built and os.path.isfile(p):
            with open(p, 'rb') as f:
                return f.read()
        return self.get(name, name)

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


def owner(r):
    return int(r['mode'], 8), int(r['uid']), int(r['gid'])


def dump(files, t, known):
    """known: mode, uid, gid of the inodes of the file system, from its level 0 dump"""
    dirs, entries, prefix = {}, {}, 'usr' if t['name'].startswith('usr') else ''
    with open(os.path.join(HERE, 'install', t['name'] + '.dir')) as f:
        for line in f:
            w = line.rstrip('\n').split(' ')
            if w[0] == 'dir':
                cur = dirs.setdefault(int(w[1]), bytearray())
                names = entries.setdefault(prefix if w[2] == '.' else os.path.join(prefix, w[2]), [])
            else:
                cur += struct.pack('>H14s', int(w[0]), w[1].encode())
                if w[0] != '0' and w[1] not in ('.', '..'):
                    names.append((int(w[0]), w[1]))
    rows = table(t['name'])
    known.update({int(r['ino']): owner(r) for r in rows})
    d = Z.Dump(int(t['date']), int(t['ddate']), t['label'])
    inos = {int(r['ino']) for r in rows}
    d.maps(inos | Z.from_ranges(t['rest']), inos, int(t['clri']), int(t['bits']))
    for r in rows:
        ino, mode, size, data = int(r['ino']), int(r['mode'], 8), int(r['size']), b''
        if mode & Z.IFMT == Z.IFDIR:
            data = bytes(dirs[ino])
        elif os.path.basename(r['path']) == '.contents' and not r['source']:
            data = Z.contents([(n,) + known[i] for i, n in entries[os.path.dirname(r['path'])]])
        elif mode & Z.IFMT == Z.IFREG and r['path']:
            data = files.get(r['path'], r['source'])
        if mode & Z.IFMT in (Z.IFDIR, Z.IFREG) and len(data) != size and not files.bad:
            sys.exit('mktape: %s: %d bytes, the table has %d' % (r['path'], len(data), size))
        di = struct.pack('>HHHHi40siii', mode, int(r['nlink']), int(r['uid']), int(r['gid']), size, bytes.fromhex(r['addr']),
                         int(r['atime']), int(r['mtime']), int(r['ctime']))
        d.inode(ino, di, Z.blocks(data, bytes.fromhex(r['slack'])))
    return d.end()


def tar_contents(rows, package, d):
    have = {os.path.basename(r['path']): owner(r) for r in rows if os.path.dirname(r['path']) == d}
    with open(os.path.join(HERE, 'contents.csv'), newline='') as f:
        odd = [r for r in csv.DictReader(f) if (r['package'], r['dir']) == (package, d)]
    if not odd:
        names = list(have)
    elif odd[0]['name'] == '*':
        names = sorted(have)
    else:
        names = [r['name'] for r in odd]
        have.update({r['name']: owner(r) for r in odd if r['mode']})
    return Z.contents([(n,) + have[n] for n in names])


def tar(files, t):
    a, rows = Z.Tar(), table(t['name'])
    for r in rows:
        d, name = os.path.split(r['path'])
        if name == '.contents' and not r['source']:
            data = tar_contents(rows, t['name'], d)
        else:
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
    ap.add_argument('--built', help='the directory of "make tape" (src/zeus/cmd): the programs that are only on the tape')
    ap.add_argument('--out', required=True)
    ap.add_argument('--compare')
    a = ap.parse_args()
    files, out, known = Files(a.tree, a.built), [], {'root': {}, 'usr': {}}
    for t in table('tape'):
        kind, name, rec = t['kind'], t['name'], int(t['record'])
        if kind == 'dump':
            d = dump(files, t, known[name[:-1]])
        elif kind == 'tar':
            d = tar(files, t)
        elif kind == 'image':
            d = files.get(name, '')[HEADER:]
        else:
            d = files.top(name)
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
