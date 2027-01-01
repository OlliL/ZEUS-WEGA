#!/usr/bin/env python3
"""mktape.py: the installation tape of ZEUS as a SIMH .tap, from the install tree of the ZEUS build and manifest.csv (increment 320; README.md).

Usage: mktape.py --tree INSTALL.zeus --built DIR --out TAP

The 19 files of the tape, the first 18 as those of 3.21, so that its installation manual and /etc/package fit:
  0          boot0, the boot program of the monitor
  1          /usr/boot without its header
  2 3 4      sawbz, samkfs, sarestor
  5 6        / : the dump of level 0 with everything; a dump of level 1 with nothing in it, because sarestor reads two
  7 8        /usr, the same
  9 to 18    the packages, tar; the last one is net (4.0): its files for /etc lie below /z/net/etc, netinst copies them
DIR: what "make tape TAPE=DIR" in src/zeus/cmd built. Every time is that of src/RELEASE_DATE. The tape is read back and compared at the end."""
import argparse
import io
import os
import re
import sys
import tarfile
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.append(os.path.join(HERE, '..', 'floppies'))
import mkpkg  # noqa: E402
import zeusfiles as F  # noqa: E402
import reldate  # noqa: E402  (host/tools)
import zeustape as Z  # noqa: E402
from zeusfiles import W  # noqa: E402

HEADER = 40			# the header of a nonsegmented s.out file with one segment
RECORD = 10240			# of the dumps and packages


def dumps(fs, top, t):
    """the dumps of level 0 and 1 of a file system"""
    d = Z.Dump(t, 0, 'ZEUS %s, level 0' % top)
    last = (fs.isize - 2) * W.INOPB
    inodes = [x for x in (fs.inode(i) for i in range(1, last + 1)) if x.mode]
    every = {x.num for x in inodes}
    d.maps(every, every)
    for x in sorted(inodes, key=lambda x: x.kind() != W.IFDIR):		# the directories first, as dump
        n, o = 2 + (x.num - 1) // W.INOPB, (x.num - 1) % W.INOPB * W.ISIZE
        d.inode(x.num, bytes(fs.block(n)[o:o + W.ISIZE]), Z.blocks(fs.read(x)) if x.kind() in (W.IFDIR, W.IFREG) else b'')
    e = Z.Dump(t + 1, t, 'ZEUS %s, level 1' % top)
    e.maps(every, set())
    return d.end(), e.end()


def name(package, p):
    """the name of a file in the tar file of its package"""
    return 'z/net' + p if package == 'net' and p.startswith('/etc/') else p[1:]


def tar(package, entries, t):
    a = Z.Tar()
    for p, e in sorted(entries.items()):
        if e.type == 'f':
            a.file(name(package, p), e.mode, e.uid, e.gid, t, e.link[1:], b'' if e.link else e.data)
    return a.end()


def restor(fs, d):
    """a dump into a file system (restor r)"""
    _, maps, inodes = Z.dump_read(d)
    for num in range(1, (fs.isize - 2) * W.INOPB + 1):
        if num not in maps[Z.TS_CLRI]:
            fs.clear(num)
    for num, dinode, data in inodes:
        fs.clear(num)
        x = W.Inode(num, dinode)
        raw = bytearray(dinode)
        if x.kind() in (W.IFREG, W.IFDIR):
            raw[12:52] = b''.join(a.to_bytes(3, 'big') for a in (fs.write_data(data[:x.size]) + [0] * 13)[:13]) + b'\0'
        fs.raw_inode(num, raw)


def check(path, files, tmp):
    """the tape read back: the dumps restored, the packages unpacked"""
    tape, bad = [b''.join(r) for r in Z.tap_read(path)], 0
    for k, top in ((5, 'root'), (7, 'usr')):
        p = os.path.join(tmp, 'check')
        W.format_fs(p, F.SYSTEM[top], 0, F.INTERLEAVE, F.CYLINDER)
        fs = F.Fs(p)
        restor(fs, tape[k])
        restor(fs, tape[k + 1])
        bad += F.check_fs(fs, top, files[top], 'file %d' % k)
    for k, x in enumerate(F.PACKAGES, 9):
        with tarfile.open(fileobj=io.BytesIO(tape[k])) as t:
            got = {'/' + m.name: (m.mode, m.uid, m.gid, '/' + m.linkname if m.islnk() else '', t.extractfile(m).read()) for m in t}
        want = {'/' + name(x, p): (e.mode, e.uid, e.gid, e.link, e.data) for p, e in files[x].items() if e.type == 'f'}
        for p in sorted(set(got) | set(want)):
            if got.get(p) != want.get(p):
                print('mktape: file %d, %s: differs: %s' % (k, x, p))
                bad += 1
    return bad + sizes(files['net'], files['root']['/etc/package'].data.decode())


def sizes(entries, text):
    """/etc/package asks for enough free blocks for the package net (the last number of szroot, szusr and szz)"""
    need, bad = {'root': 0, 'usr': 0, 'z': 0}, 0
    for p, e in entries.items():
        n = mkpkg.blocks(len(e.data))
        if p.startswith('/etc/'):
            need['root'] += n		# the copy of netinst
        need['usr' if p.startswith('/usr/') else 'z'] += n
    for k, n in need.items():
        w = re.search(r'(?m)^set sz%s\s*=\s*\((.*)\)' % k, text)
        if not w or int(w[1].split()[-1]) < n:
            print('mktape: the package net needs %d blocks of %s, /etc/package has %s' % (n, k, w and w[1].split()[-1]))
            bad += 1
    return bad


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--tree', required=True)
    ap.add_argument('--built', required=True, help='the directory of "make tape" (src/zeus/cmd): the programs that are only on the tape')
    ap.add_argument('--out', required=True)
    a = ap.parse_args()
    files, t = F.load(os.path.normpath(a.tree)), reldate.seconds()

    def built(name):
        with open(os.path.join(a.built, name), 'rb') as f:
            return f.read(), 512
    with tempfile.TemporaryDirectory() as tmp:
        out = [built('boot0'), (files['usr']['/usr/boot'].data[HEADER:], 512), built('sawbz'), built('samkfs'), built('sarestor')]
        for top in ('root', 'usr'):
            out += [(d, RECORD) for d in dumps(F.make_fs(os.path.join(tmp, top), top, files[top], t), top, t)]
        out += [(tar(x, files[x], t), RECORD) for x in F.PACKAGES]
        Z.tap_write(a.out, [(d + b'\0' * (-len(d) % rec), rec) for d, rec in out])
        bad = check(a.out, files, tmp)
    n = sum(e.type == 'f' for es in files.values() for e in es.values())
    print('mktape: %s, %d files, %d bytes; %d names read back, %d not as expected' % (a.out, len(out), os.path.getsize(a.out), n, bad))
    return bad != 0


if __name__ == '__main__':
    sys.exit(main())
