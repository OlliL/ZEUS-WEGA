#!/usr/bin/env python3
"""mkpkg.py - the floppies of the packages for /z (learn, the games, the network) as RAW images: a tar written straight onto a floppy, as the
software for WEGA was delivered (owner 2026-12-25).

  mkpkg.py --tree PREFIX --out OUTDIR [--convert cqm,td0] [--dskconv PATH]

packages.csv: floppy, the name in the tar, the file or directory below PREFIX (make install). First in each tar lie README and INSTALL of
src/wega/pkg/FLOPPY; in INSTALL @Z@ and @USR@ become the blocks the files need below /z and /usr (with their indirect blocks).
The tar is that of WEGA (src/wega/cmd/tar.c: the header of V7, no entries for directories), owner 0/0, modes of the tree without the right to write for others than the owner (a tree has them by the umask), all with the
time SOURCE_DATE_EPOCH (default 600000000, as mkfloppies.py). Exit status 1 when a file is missing or a floppy is too small."""
import argparse
import csv
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import mkfloppies  # noqa: E402

PKG = os.path.join(HERE, '..', '..', 'src', 'wega', 'pkg')
SIZE = 1440 * 512
TIME = int(os.environ.get('SOURCE_DATE_EPOCH', '600000000'))


def blocks(n):
    """the blocks a file of n bytes takes on the disk"""
    b = (n + 511) // 512
    return b + (b > 10) + (1 + (b - 138 + 127) // 128 if b > 138 else 0)


def entry(name, mode, data):
    if len(name) > 99:
        sys.exit('mkpkg: the name is too long: ' + name)
    h = bytearray(512)
    h[0:len(name)] = name.encode('ascii')
    for at, text in ((100, '%6o ' % mode), (108, '%6o ' % 0), (116, '%6o ' % 0), (124, '%11o ' % len(data)), (136, '%11o ' % TIME), (148, ' ' * 8)):
        h[at:at + len(text)] = text.encode()
    h[148:155] = b'%6o\0' % sum(h)
    return bytes(h) + data + bytes(-len(data) % 512)


def mode(p):
    return os.stat(p).st_mode & 0o7755


def files(tree, name, source):
    p = os.path.join(tree, source)
    if os.path.isfile(p):
        return [(name, p)]
    if os.path.isfile(p + '.z'):	# a manual page packed in the tree (src/packman.sh)
        return [(name + '.z', p + '.z')]
    out = []
    for d, ds, fs in os.walk(p):
        ds.sort()
        out += [(os.path.normpath(os.path.join(name, os.path.relpath(os.path.join(d, f), p))), os.path.join(d, f)) for f in sorted(fs)]
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--tree', required=True)
    ap.add_argument('--out', required=True)
    ap.add_argument('--convert', default='')
    ap.add_argument('--dskconv', default='dskconv')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    rows, bad = {}, 0
    with open(os.path.join(HERE, 'packages.csv'), newline='') as f:
        for r in csv.DictReader(f):
            got = files(a.tree, r['name'], r['source'])
            if not got:
                print('missing: ' + r['source'])
                bad += 1
            rows.setdefault(r['floppy'], []).extend(got)
    for floppy, lst in rows.items():
        need, tar = {'@Z@': 0, '@USR@': 0}, b''
        for name, p in lst:
            with open(p, 'rb') as f:
                data = f.read()
            need['@USR@' if name.startswith(('man/', 'usr/')) else '@Z@'] += blocks(len(data))
            tar += entry(name, mode(p), data)
        head = b''
        for name, m in (('README', 0o644), ('INSTALL', 0o755)):
            with open(os.path.join(PKG, floppy, name)) as f:
                text = f.read()
            for k, v in need.items():
                text = text.replace(k, str(v))
            head += entry(name, m, text.encode('ascii'))
        tar = head + tar + bytes(1024)
        print('%s: %d files, %d of 1440 blocks, on the disk %d in /z, %d in /usr' % (floppy, len(lst) + 2, len(tar) // 512, need['@Z@'], need['@USR@']))
        if len(tar) > SIZE:
            print('does not fit: ' + floppy)
            bad += 1
            continue
        raw = os.path.join(a.out, floppy + '.raw')
        with open(raw, 'wb') as f:
            f.write(tar + bytes(SIZE - len(tar)))
        for kind in filter(None, a.convert.split(',')):
            err = mkfloppies.convert(a.dskconv, raw, kind)
            if err:
                print(err)
                bad += 1
    return bad > 0


if __name__ == '__main__':
    sys.exit(main())
