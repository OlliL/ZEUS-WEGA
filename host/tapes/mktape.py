#!/usr/bin/env python3
"""mktape.py: the installation tape of ZEUS 3.21 as a SIMH .tap (increment 270) from the install tree of the ZEUS build, the tables
in install/ and, for the old versions only the tape has, the files in missing/ (README.md).

Usage: mktape.py --tree INSTALL.zeus --out TAP [--update] [--changed] [--net] [--compare TAP]

--compare: the original tape; the first difference of every file of the tape is named. Exit status 1: a file is missing in
the tree, or the tapes differ. A file of missing/ that the tree has too, byte for byte, is named: empty its column "source"
and delete it.

--update: the tape of 3.21 with its update in it (increment 292), which never existed: the tables stay those of the original, and what INSTALL of the update
does is laid over them (class Update): its files with mode, owner and date of update/update.csv, LIB1 and slibc.a with the member replaced, a kernel of the
same day as the last file, new files with new i-nodes in the level 0 dump, the link of scc; the dates of the dumps are moved behind the last file.
--changed: the tape of 3.3: the manual pages packed in the tree (NAME.z, src/packman.sh) take the places of the plain ones.
Without --update and with the root of 3.21 as TREE it is still the original.

The lists .contents of upkeep(M), one in each directory, are not taken from anywhere: they are made from the tables, for a dump every entry of
the directory in its order, for a package its members of the directory in the order of the tar file; what differs from that
stands in contents.csv (name *: sorted; a mode: a directory, which tar does not have).
"""
import argparse
import csv
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(1, os.path.join(HERE, '..', 'floppies'))
import mkpkg  # noqa: E402
import zeustape as Z  # noqa: E402

NETOWN = {'z/net/conf.o': 'z/net/conf1.o', 'z/net/make.net': '', 'z/net/u.o': ''}	# the modules of ZEUS in place of those of WEGA
NETTIME = 1798243200		# the files of the package net: 2026-12-26
HEADER = 40			# the header of a nonsegmented s.out file with one segment


class Files:
    def __init__(self, tree, built, new):
        self.tree, self.built, self.new, self.bad, self.used = tree, built, new, [], set()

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

    def changed(self, rows):
        """for a system after 3.21 (--changed): the rows of files with another size than in the tables, and of manual pages packed in the tree
        (NAME.z, src/packman.sh), brought to what the tree has"""
        for r in rows if self.new else ():
            p = os.path.join(self.tree, r['path'])
            if r['source'] or not r['path'] or os.path.basename(r['path']) == '.contents' or r.get('link') or int(r['mode'], 8) & Z.IFMT not in (0, Z.IFREG):
                continue
            z = '/man/' in r['path'] and not os.path.exists(p) and os.path.isfile(p + '.z')
            if z:
                p, r['path'] = p + '.z', r['path'] + '.z'
            elif not os.path.isfile(p) or 'size' not in r or os.path.getsize(p) == int(r['size']):
                continue
            size = os.path.getsize(p)
            r['slack'] = ''
            if 'addr' in r:		# the block numbers are only looked at for being there: restor gives new ones
                n = -(-size // 512)
                n = min(n, 10) + (n > 10) + (n > 138)
                r.update(size=str(size), addr=(bytes.fromhex(r['addr'])[:3] * n).ljust(40, b'\0').hex())
            if z:
                yield r


def table(name):
    with open(os.path.join(HERE, 'install', name + '.csv'), newline='') as f:
        return list(csv.DictReader(f))


def owner(r):
    return int(r['mode'], 8), int(r['uid']), int(r['gid'])


class Update:
    """update/update.csv laid over the tables of the tape"""

    def __init__(self, tree):
        with open(os.path.join(HERE, 'update', 'update.csv'), newline='') as f:
            rows = [r for r in csv.DictReader(f) if r['path']]
        for r in rows:			# a new manual page, packed in the tree
            if '/man/' in r['path'] and not os.path.exists(os.path.join(tree, r['path'])) and os.path.exists(os.path.join(tree, r['path'] + '.z')):
                r['path'] += '.z'
        path = {r['name']: r['path'] for r in rows}
        self.link = {r['path']: path[r['link']] for r in rows if r['link']}	# scc: its i-node goes, the name is a link of cc
        self.files = {r['path']: (int(r['mode'], 8), int(r['uid']), int(r['gid']), int(r['mtime'])) for r in rows}
        self.last = max(r[3] for r in self.files.values())
        self.new = {}			# file system: {path: i-node} of what 3.21 does not have
        self.gone = {}			# file system: i-nodes that are free now
        self.found, self.inos = set(), {}
        self.unlinked = []		# (file system, i-node) of a file that has lost a name
        # what INSTALL changed by "ar r": only the date, that of the new member (sys1.o, malloc.o; they are not on the tape); the kernel of the sysgen after it
        self.date = {'usr/sys/sys/LIB1': 483643564, 'lib/slibc.a': 468718218, 'zeus': self.last}
        # the dumps: moved by whole days, the first is made after the last file
        first = min(int(t['date']) for t in table('tape') if t['date'])
        self.shift = (self.last - first) // 86400 * 86400 + 86400

    def level0(self, fs, rows, allocated, prefix):
        """the new files get the lowest free i-nodes, the directories first"""
        have = {r['path'] for r in rows} | {r['path'] for r in table(fs + '1')} | set(self.link)
        mine = [p for p in self.files if p.startswith('usr/') == bool(prefix) and p not in have and p not in PACKAGE]
        dirs = sorted({os.path.dirname(p) for p in mine} - have)
        mine += [d + '/.contents' for d in dirs]
        free = (i for i in range(2, 65536) if i not in allocated)
        self.new[fs] = {p: next(free) for p in dirs + sorted(mine)}
        self.gone[fs] = {int(r['ino']) for r in table(fs + '0') if r['path'] in self.link}
        self.gone[fs] |= {int(r['ino']) for x in '01' for r in table(fs + x) if r['path'] in DROPPED}
        for p in dirs:
            rows.append(self.row(fs, p, 0o40755, 0, 0, self.last, 2))
        for p in sorted(mine):
            mode, uid, gid, mtime = self.files.get(p, (0o664, 0, 0, self.last))
            rows.append(self.row(fs, p, 0o100000 | mode, uid, gid, mtime, 1))
        # dump writes the directories first, then the rest, both by i-node except where the table has it otherwise
        k = max(i for i, r in enumerate(rows[:-len(mine)] if mine else rows) if r['mode'].startswith('4') and r['path'] not in dirs) + 1
        d = [r for r in rows if r['path'] in dirs]
        rest = [r for r in rows if r['path'] not in dirs]
        rows[:] = rest[:k] + d + rest[k:]

    def row(self, fs, path, mode, uid, gid, mtime, nlink):
        return dict(ino=self.new[fs][path], mode='%o' % mode, nlink=nlink, uid=uid, gid=gid, size=0, atime=mtime, mtime=mtime, ctime=mtime,
                    addr='00' * 40, slack='', path=path, source='')

    def change(self, rows):
        """mode, owner and date of the files that are there already; the link"""
        rows[:] = [r for r in rows if r['path'] not in self.link and r['path'] not in DROPPED]
        for r in rows:
            p = r['path']
            if r['source'] or p not in self.files and p not in self.date:
                continue
            self.found.add(p)
            if p in self.files:
                mode, r['uid'], r['gid'], mtime = self.files[p]
                r['mode'] = '%o' % (int(r['mode'], 8) & Z.IFMT | mode)
            mtime = self.date.get(p, 0) or mtime
            for x in ('atime', 'mtime', 'ctime'):
                if x in r:
                    r[x] = mtime
            r['slack'] = ''
            if 'nlink' in r and p in self.link.values():
                r['nlink'] = int(r['nlink']) + 1

    def directory(self, fs, path, cur, names, inos):
        """the new names of a directory, the name that is a link; True when it has a new directory in it"""
        sub = 0
        for p, ino in self.new[fs].items():
            b = os.path.basename(p)
            old = [i for i, n in names if n == b and i != ino]
            if os.path.dirname(p) == path and old:	# a name that was a link has a file of its own
                for o in range(0, len(cur), 16):
                    if cur[o + 2:o + 16].rstrip(b'\0') == b.encode():
                        struct.pack_into('>H', cur, o, ino)
                names[:] = [(ino if n == b else i, n) for i, n in names]
                self.unlinked.append((fs, old[0]))
            elif os.path.dirname(p) == path and (ino, b) not in names:
                cur += struct.pack('>H14s', ino, os.path.basename(p).encode())
                names.append((ino, os.path.basename(p)))
                sub += any(os.path.dirname(q) == p for q in self.new[fs])
        for p, to in self.link.items():
            if os.path.dirname(p) == path and to in inos:
                b = os.path.basename(p)
                if b not in [n for i, n in names]:	# a new name
                    cur += struct.pack('>H14s', inos[to], b.encode())
                    names.append((inos[to], b))
                for o in range(0, len(cur), 16):
                    if cur[o + 2:o + 16].rstrip(b'\0') == b.encode():
                        struct.pack_into('>H', cur, o, inos[to])
                names[:] = [(inos[to] if n == b else i, n) for i, n in names]
        for p in DROPPED:
            if os.path.dirname(p) == path:
                b = os.path.basename(p)
                for o in range(0, len(cur), 16):
                    if cur[o + 2:o + 16].rstrip(b'\0') == b.encode():
                        struct.pack_into('>H', cur, o, 0)
                names[:] = [(i, n) for i, n in names if n != b]
        return sub


PACKAGE = {'usr/bin/delta', 'usr/bin/get', 'usr/bin/prs', 'usr/bin/val'}	# in the package sccs, not in the dumps
NEWPACK = {'usr/lib/learn/lcount': ('learn', 'usr/lib/learn/tee')}	# new in a package since 3.3: the package, the file it stands behind
PACKAGE |= set(NEWPACK)
DROPPED = {'usr/lib/tmac/tmac.org', 'usr/lib/tmac/tmac.z'}	# not in 3.3 any more (issues #638, #708)


def dump(files, t, known, upd=None):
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
    rows, clri, date, ddate = table(t['name']), Z.from_ranges(t['rest']), int(t['date']), int(t['ddate'])
    if upd:
        fs = t['name'][:-1]
        allocated = clri | {int(r['ino']) for r in rows}
        upd.change(rows)
        if ddate == 0:		# level 0: allocated must know what level 1 has too
            allocated |= {int(r['ino']) for r in table(fs + '1')} | Z.from_ranges(next(x['rest'] for x in table('tape') if x['name'] == fs + '1'))
            upd.level0(fs, rows, allocated, prefix)
            upd.inos[fs] = {}
        else:
            clri |= set(upd.new[fs].values())
        upd.inos[fs].update({r['path']: int(r['ino']) for r in rows if r['path']})
        clri -= upd.gone[fs]
        for r in rows:
            if int(r['mode'], 8) & Z.IFMT == Z.IFDIR:
                p, i = r['path'], int(r['ino'])
                if i not in dirs:	# a new one
                    dirs[i] = bytearray(struct.pack('>H14sH14s', i, b'.', upd.inos[fs][os.path.dirname(p)], b'..'))
                    entries[p] = []
                r['nlink'] = int(r['nlink']) + upd.directory(fs, p, dirs[i], entries.setdefault(p, []), upd.inos[fs])
        for r in rows:
            if (fs, int(r['ino'])) in upd.unlinked and int(r['mode'], 8) & Z.IFMT == Z.IFREG:
                r['nlink'] = int(r['nlink']) - 1
        date += upd.shift
        ddate += upd.shift if ddate else 0
    packed = {int(r['ino']): os.path.basename(r['path']) for r in files.changed(rows)}
    for ino, b in dirs.items():
        for o in range(0, len(b), 16):
            i, = struct.unpack_from('>H', b, o)
            if i in packed:
                b[o + 2:o + 16] = packed[i].encode().ljust(14, b'\0')
    for l in entries.values():
        l[:] = [(i, packed.get(i, n)) for i, n in l]
    known.update({int(r['ino']): owner(r) for r in rows})
    d = Z.Dump(date, ddate, t['label'])
    inos = {int(r['ino']) for r in rows}
    d.maps(inos | clri, inos, int(t['clri']), int(t['bits']))
    for r in rows:
        ino, mode, size, data = int(r['ino']), int(r['mode'], 8), int(r['size']), b''
        if mode & Z.IFMT == Z.IFDIR:
            data = bytes(dirs[ino])
        elif os.path.basename(r['path']) == '.contents' and not r['source']:
            data = Z.contents([(n,) + known[i] for i, n in entries[os.path.dirname(r['path'])]])
        elif mode & Z.IFMT == Z.IFREG and r['path']:
            data = files.get(r['path'], r['source'])
        if upd and mode & Z.IFMT in (Z.IFDIR, Z.IFREG) and len(data) != size:
            size, r['slack'] = len(data), ''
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


def tar(files, t, upd=None):
    a, rows = Z.Tar(), table(t['name'])
    if upd:
        upd.change(rows)
        for p, (package, behind) in NEWPACK.items():
            if package == t['name'] and p in upd.files:
                mode, uid, gid, mtime = upd.files[p]
                k = next(i for i, r in enumerate(rows) if r['path'] == behind)
                rows.insert(k + 1, dict(path=p, mode='%o' % (0o100000 | mode if int(rows[k]['mode'], 8) & Z.IFMT else mode), uid=uid, gid=gid, mtime=mtime, link='', slack='', source=''))
                upd.found.add(p)
    list(files.changed(rows))
    for r in rows:
        d, name = os.path.split(r['path'])
        if name == '.contents' and not r['source']:
            data = tar_contents(rows, t['name'], d)
        else:
            data = b'' if r['link'] else files.get(r['path'], r['source'])
        a.file(r['path'], int(r['mode'], 8), int(r['uid']), int(r['gid']), int(r['mtime']), r['link'], data, bytes.fromhex(r['slack']))
    return a.end()


def net(tree):
    """the package net of 4.0 (increment 400), behind those of 3.21: the files of the floppies net1 and net2 of WEGA (host/floppies/packages.csv), in place of its own
    modules that of ZEUS; the sizes in /etc/package must do for it"""
    own, a, need, bad = NETOWN, Z.Tar(), {'root': 0, 'usr': 0, 'z': 0}, []
    with open(os.path.join(mkpkg.HERE, 'packages.csv'), newline='') as f:
        rows = [(own.get(r['name'], r['name']), own.get(r['source'], r['source'])) for r in csv.DictReader(f) if r['floppy'].startswith('net')]
    for name, source in (r for r in rows if r[0]):
        got = mkpkg.files(tree, name, source)
        bad += [] if got else [source]
        for n, p in got:
            with open(p, 'rb') as f:
                data = f.read()
            a.file(n, mkpkg.mode(p), 0, 0, NETTIME, '', data)
            need[n.split('/')[0]] += mkpkg.blocks(len(data))
            if n.startswith('z/net/etc/'):
                need['root'] += mkpkg.blocks(len(data))	# netinst copies it to /etc
    if bad:
        sys.exit('mktape: the package net, missing in %s: %s' % (tree, ' '.join(bad)))
    with open(os.path.join(tree, 'etc', 'package')) as f:
        text = f.read()
    for k, n in need.items():
        w = re.search(r'(?m)^set sz%s\s*=\s*\((.*)\)' % k, text)
        if not w or int(w[1].split()[-1]) < n:
            sys.exit('mktape: the package net needs %d blocks of %s, /etc/package has %s' % (n, k, w and w[1].split()[-1]))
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
    ap.add_argument('--update', action='store_true')
    ap.add_argument('--changed', action='store_true', help='take files of another size and packed manual pages as the tree has them (3.3)')
    ap.add_argument('--net', action='store_true', help='one more file: the package net (4.0)')
    a = ap.parse_args()
    files, out, known = Files(a.tree, a.built, a.changed), [], {'root': {}, 'usr': {}}
    upd = Update(a.tree) if a.update else None
    for t in table('tape'):
        kind, name, rec = t['kind'], t['name'], int(t['record'])
        if kind == 'dump':
            d = dump(files, t, known[name[:-1]], upd)
        elif kind == 'tar':
            d = tar(files, t, upd)
        elif kind == 'image':
            d = files.get(name, '')[HEADER:]
        else:
            d = files.top(name)
        out.append((d + b'\0' * (-len(d) % rec), rec))
    if a.net:
        d = net(a.tree)
        out.append((d + b'\0' * (-len(d) % rec), rec))
    if upd:
        lost = set(upd.files) | set(upd.date)
        lost -= upd.found | set(upd.link) | {p for x in upd.new.values() for p in x}
        if lost:
            sys.exit('mktape: the update has no place on the tape for %s' % ' '.join(sorted(lost)))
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
