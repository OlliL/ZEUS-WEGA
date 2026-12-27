#!/usr/bin/env python3
"""mkupdate.py: the tape "ZEUS 3.21 UPDATE" as a SIMH .tap (increment 292) from the install tree of the ZEUS build and update/.

Usage: mkupdate.py --tree INSTALL.zeus --slibc FILE --out TAP [--compare TAP]

One tar file; tar wrote it in records of 4096 bytes (what is left in its last one shows it), the image of the original has records of 10240. update/update.csv: a line per member in the order of the tape (name, mode, owner, date, link, what tar left behind
the end of the file in its last block, the path in the install tree); update/INSTALL: the script of the tape.
--slibc: the slibc.a of the tape (src/common/lib/libc, "make tape"): INSTALL puts malloc.o into it only on the system, the tree has the result.
--compare: the original; exit status 1 when a byte differs."""
import argparse
import csv
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
import mktape  # noqa: E402
import zeustape as Z  # noqa: E402


def members():
    with open(os.path.join(HERE, 'update', 'update.csv'), newline='') as f:
        return list(csv.DictReader(f))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    for x in ('--tree', '--slibc', '--out'):
        ap.add_argument(x, required=True)
    ap.add_argument('--compare')
    a = ap.parse_args()
    tar = Z.Tar(8)
    for r in members():
        p = a.slibc if r['path'] == 'lib/slibc.a' else os.path.join(a.tree, r['path']) if r['path'] else os.path.join(HERE, 'update', r['name'])
        data = b''
        if not r['link']:
            with open(p, 'rb') as f:
                data = f.read()
        tar.file(r['name'], int(r['mode'], 8), int(r['uid']), int(r['gid']), int(r['mtime']), r['link'], data, bytes.fromhex(r['slack']))
    d = tar.end()
    Z.tap_write(a.out, [(d, Z.NTREC * Z.TBLOCK)])
    print('mkupdate: %s, %d bytes' % (a.out, os.path.getsize(a.out)))
    if a.compare and mktape.compare(a.out, a.compare):
        sys.exit(1)


if __name__ == '__main__':
    main()
