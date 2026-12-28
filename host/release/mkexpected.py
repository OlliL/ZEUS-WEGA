#!/usr/bin/env python3
"""The expected lists of the releases: expected-wega321.csv (WEGA 3.21; that of 3.1: the tag v3.1-wega), expected-zeus321.csv (ZEUS 3.21, increment 270).

  mkexpected.py write TREE     writes the list of WEGA once from an install tree a checkall has passed and
                               host/floppies/manifest.csv, packages.csv; a later release writes it again on purpose, never by the way
  mkexpected.py check TREE     compares an install tree (make install PREFIX=TREE) with the list: a file missing, one
                               too many, another size or checksum; exit status 1 then
  mkexpected.py names TREE     only the names: no file or directory missing, no file too many (checkall)
  mkexpected.py --zeus write TAPE ROOT       the same for ZEUS 3.21 with its update: from the installation tape mktape.py --update made
  mkexpected.py --zeus check|names TREE      (make install VARIANT=zeus PREFIX=TREE)
  mkexpected.py --zeus holds TAPE TREE       the tape, restored, has the files of TREE and no other (TREE with the manual pages packed: that of zeus-images.sh)
  mkexpected.py --zeus tape TAPE             a tape against its checksum (images-zeus321.sha256, by the name of the file)

Columns: path, type (f d b c), mode (octal, with the set-user-id bits), uid, gid, links, major, minor, size, sha256.
WEGA: contents (size, checksum) from TREE; mode, owner, devices and links from the manifest (the CONTENTS of the floppies; for what ZEUS
has too those of its tape, owner 2026-12-23), what lies in the packages for /z as their INSTALL leaves it. A man page lies packed on the
floppy and on the disk (NAME.z; mkdisk.py) and unpacked in TREE and in the list. Directories have no links (the file system counts them), directories and devices no size and no checksum; a hard link names the first name of its
i-node in the column links as `=PATH` on every further name.
ZEUS: the manual pages are packed on the tape, the list has them plain, as TREE: it is written from a tape that mktape.py makes of the plain tree.
Everything comes from the tape: the four dumps restored one over the other, then the nine packages; every file is held against ROOT
(the install tree the tape was made from) as well. check leaves out the devices and the lists .contents, which make install does not make, and lost+found. A directory without mode and owner: only a package needs it, tar makes it."""
import csv
import hashlib
import io
import os
import struct
import sys
import tarfile
import tempfile

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tools'))
import paths  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
LIST = os.path.join(HERE, 'expected-wega321.csv')
LISTZ = os.path.join(HERE, 'expected-zeus321.csv')
MANIFEST = os.path.join(paths.REPO, 'host', 'floppies', 'manifest.csv')
COLS = ['path', 'type', 'mode', 'uid', 'gid', 'links', 'major', 'minor', 'size', 'sha256']
SKIP = ('/.wegafs-manifest.tsv',)


def octmode(m):
    """CONTENTS notation (type, flags u g t, three octal digits) -> octal string with the set-user-id bits"""
    bits = int(m[4:], 8)
    for c, b in (('u', 0o4000), ('g', 0o2000), ('t', 0o1000)):
        if c in m[1:4]:
            bits |= b
    return '%04o' % bits


def manifest(files):
    """path on the disk -> entry; links -> path of the first name of its i-node"""
    ent, link, prev = {}, {}, None
    for r in csv.DictReader(open(MANIFEST)):
        pre = '/usr' if r['floppy'].startswith('usr') else ''
        p = os.path.normpath(pre + '/' + os.path.join(r['dir'].lstrip('/'), r['diskname'] or r['name']))
        if p.endswith('.z') and r['name'].endswith('.z') and not r['diskname'] and p not in files:
            p = p[:-2]                  # packed on the floppy and the disk, unpacked in the tree
        if r['mode'] == 'l':
            link[p] = link.get(prev, prev)
            continue
        if p in ent:
            sys.exit('mkexpected: %s twice in the manifest' % p)
        ent[p] = r
        prev = p
    return ent, link


def sha(f):
    return hashlib.sha256(open(f, 'rb').read()).hexdigest()


def tree(root):
    """path -> host file of every file below root (without /tmp and SKIP); the directories"""
    files, dirs = {}, set()
    for d, ds, fs in os.walk(root):
        rel = os.path.relpath(d, root)
        rel = '' if rel == '.' else rel
        if rel.split('/')[0] == 'tmp':
            ds[:] = []
            continue
        if rel:
            dirs.add('/' + rel)
        for n in fs:
            p = '/' + os.path.join(rel, n)
            if p not in SKIP:
                files[p] = os.path.join(d, n)
    return files, dirs


def packages(root, rows, dirs, only='', own={}):
    """the packages of host/floppies/packages.csv, as their INSTALL leaves them (ZEUS: the package net alone, with the modules own of its kernel), and their directories"""
    sys.path.insert(0, os.path.dirname(MANIFEST))
    import mkpkg
    for r in csv.DictReader(open(os.path.join(os.path.dirname(MANIFEST), 'packages.csv'))):
        if not r['floppy'].startswith(only) or not own.get(r['name'], r['name']):
            continue
        for _, f in mkpkg.files(root, own.get(r['name'], r['name']), own.get(r['source'], r['source'])):
            p = '/' + os.path.relpath(f, root)
            rows[p] = dict(path=p, type='f', mode='%04o' % mkpkg.mode(f), uid='0', gid='0', links='1', major='', minor='',
                           size=str(os.path.getsize(f)), sha256=sha(f))
    for p in dirs - set(rows):
        if p.startswith('/z/') and not only or any(q.startswith(p + '/') for q in list(rows)):
            rows[p] = dict(path=p, type='d', mode='0777' if p == '/z/learn/play' else '0755', uid='0', gid='0', links='', major='', minor='', size='', sha256='')


def write(root):
    files, dirs = tree(root)
    ent, link = manifest(files)
    bad = []
    rows = {}
    for p, r in ent.items():
        t = r['mode'][0]
        row = dict(path=p, uid=r['uid'], gid=r['gid'], mode=octmode(r['mode']), links='1', major='', minor='',
                   size='', sha256='')
        if t == 'd':
            row.update(type='d', links='')
            if p not in dirs and p not in ('/tmp', '/tmp/man'):
                bad.append('directory %s of the manifest is not in the root' % p)
        elif t in 'bc':
            row.update(type=t, major=r['major'], minor=r['minor'])
        else:
            row['type'] = 'f'
            if p not in files:
                bad.append('file %s of the manifest is not in the root' % p)
                continue
            f = files[p]
            row.update(size=str(os.path.getsize(f)), sha256=sha(f))
            if t == 'n' and row['size'] != '0':
                bad.append('%s: an empty file in the manifest, %s bytes in the root' % (p, row['size']))
        rows[p] = row
    for p, first in link.items():
        if first not in rows:
            bad.append('link %s: its first name %s is not in the list' % (p, first))
            continue
        row = dict(rows[first], path=p, links='=' + first)
        if row['type'] == 'f':
            if p not in files:
                bad.append('link %s is not in the root' % p)
                continue
            if sha(files[p]) != row['sha256']:
                bad.append('link %s differs from %s in the root' % (p, first))
        rows[p] = row
    n = {}
    for p, first in link.items():
        n[first] = n.get(first, 1) + 1
    for first, k in n.items():
        if first in rows:
            rows[first]['links'] = str(k)
    packages(root, rows, dirs)
    for p in sorted(set(files) - set(rows)):
        bad.append('file %s of the root is not in the manifest' % p)
    for p in sorted(dirs - set(rows)):
        bad.append('directory %s of the root is not in the manifest' % p)
    return save(LIST, rows, bad)


def save(name, rows, bad):
    with open(name, 'w', newline='') as o:
        w = csv.DictWriter(o, COLS, lineterminator='\n')
        w.writeheader()
        for p in sorted(rows):
            w.writerow(rows[p])
    for b in bad:
        print(b)
    kinds = {}
    for r in rows.values():
        kinds[r['type']] = kinds.get(r['type'], 0) + 1
    print('%s: %d entries (%s); %d remarks' % (os.path.relpath(name, paths.REPO), len(rows),
          ', '.join('%s %d' % kv for kv in sorted(kinds.items())), len(bad)))
    return 1 if bad else 0


def write_zeus(tapefile, root, out=True):
    """the list from the tape, held against root; without out only that"""
    sys.path[:0] = [HERE, os.path.join(HERE, '..', 'tapes')]
    import mkzeusdisk as M
    import wegafs as W
    import zeustape as Z
    tape = [b''.join(r) for r in Z.tap_read(tapefile)]
    rows, bad, lists = {}, [], {}
    kind = {W.IFREG: 'f', W.IFDIR: 'd', W.IFBLK: 'b', W.IFCHR: 'c'}

    def add(p, mode, uid, gid, t, data=None, dev=None):
        rows[p] = dict(path=p, type=t, mode='%04o' % (mode & 0o7777), uid=str(uid), gid=str(gid), links='' if t == 'd' else '1', major='', minor='', size='', sha256='')
        if t == 'f':
            rows[p].update(size=str(len(data)), sha256=hashlib.sha256(data).hexdigest())
            if p.endswith('/.contents'):
                lists[p[:-10]] = data
        if t in 'bc':
            rows[p].update(major=str(dev >> 8), minor=str(dev & 255))
    with tempfile.TemporaryDirectory() as tmp:
        for name, size, dumps in (('root', 8000, (5, 6)), ('usr', 12000, (7, 8))):
            f = os.path.join(tmp, name)
            W.format_fs(f, size, 0, M.INTERLEAVE, M.CYLINDER)
            fs = M.Fs(f)
            for n in dumps:
                fs.restor(tape[n])
            pre = '/usr' if name == 'usr' else ''
            names = {}
            for p, ino in fs.walk():
                p = pre + ('' if p == '/' else p)
                if p:
                    names.setdefault(ino.num, (ino, []))[1].append(p)
            for ino, ps in names.values():
                t = kind[ino.kind()]
                ps = sorted(ps)
                for p in ps:
                    add(p, ino.mode, ino.uid, ino.gid, t, fs.read(ino) if t == 'f' else None, ino.addr[0] & 0xffff if t in 'bc' else None)
                    if t != 'd':
                        rows[p]['links'] = str(len(ps)) if p == ps[0] else '=' + ps[0]
                if t != 'd' and ino.nlink != len(ps):
                    bad.append('%s: %d links in the i-node, %d names' % (ps[0], ino.nlink, len(ps)))
    for k, x in enumerate(M.PACKAGES):
        with tarfile.open(fileobj=io.BytesIO(tape[9 + k])) as tar:
            for m in tar:
                p = '/' + m.name.lstrip('./').rstrip('/')
                if m.islnk():
                    a = '/' + m.linkname.lstrip('./')
                    rows[p] = dict(rows[a], path=p, links='=' + a)
                    rows[a]['links'] = str(int(rows[a]['links']) + 1)
                    continue
                old = rows.get(p, {}).get('sha256')
                add(p, m.mode, m.uid, m.gid, 'd' if m.isdir() else 'f', None if m.isdir() else tar.extractfile(m).read())
                if old and old != rows[p]['sha256'] and not p.endswith('/.contents'):
                    bad.append('%s: another file in the package %s than in the dumps' % (p, x))
    # the directories of a package are not in its tar file: mode and owner from the list .contents of the directory above
    files, dirs = tree(root)
    for p in sorted(dirs - set(rows)):
        up, name = p.rsplit('/', 1)
        for k in range(0, len(lists.get(up, b'')), 22):
            mode, uid, gid, n = struct.unpack_from('>HHH16s', lists[up], k)
            if n.split(b'\0')[0].decode() == name:
                add(p, mode, uid, gid, 'd')
        if p not in rows and any(q.startswith(p + '/') for q in rows):	# in no list: tar makes it when the package is installed (a directory only make install makes: not in the list)
            rows[p] = dict.fromkeys(COLS, '')
            rows[p].update(path=p, type='d')
    import mktape
    packages(root, rows, dirs, 'net', mktape.NETOWN)	# the network (4.0)
    for p in sorted(set(files) | {p for p, r in rows.items() if r['type'] == 'f'}):
        if os.path.basename(p) == '.contents':	# made by mktape.py; INSTALL of the update leaves the old ones
            continue
        if os.path.exists(files.get(p, '')) and not os.path.isfile(files[p]):
            if p not in rows or rows[p]['type'] not in 'bc':
                bad.append('device %s of the root is not on the tape' % p)
            elif (os.major(os.stat(files[p]).st_rdev), os.minor(os.stat(files[p]).st_rdev)) != (int(rows[p]['major']), int(rows[p]['minor'])):
                bad.append('device %s: other numbers in the root' % p)
        elif p not in files:
            if p in ('/tmp/.contents', '/z/.contents'):	# not kept in ROOT
                continue
            bad.append('file %s of the tape is not in the root' % p)
        elif p not in rows:
            bad.append('file %s of the root is not on the tape' % p)
        elif sha(files[p]) != rows[p]['sha256']:
            bad.append('%s: another content in the root' % p)
    if out:
        return save(LISTZ, rows, bad)
    for b in bad:
        print(b)
    print('%s: %d files, %d not as expected in %s' % (os.path.basename(tapefile), sum(r['type'] == 'f' for r in rows.values()), len(bad), root))
    return 1 if bad else 0


def check(top, name=LIST):
    exp = {r['path']: r for r in csv.DictReader(open(name))}
    files, dirs = tree(top)
    if name == LISTZ:	# not made by make install
        exp = {p: r for p, r in exp.items() if os.path.basename(p) not in ('.contents', 'lost+found')}
        files = {p: f for p, f in files.items() if os.path.basename(p) != '.contents'}
    bad = []
    for p, r in sorted(exp.items()):
        if r['type'] == 'f':
            if p not in files:
                bad.append('missing   %s' % p)
            elif str(os.path.getsize(files[p])) != r['size'] or sha(files[p]) != r['sha256']:
                bad.append('differs   %s' % p)
        elif r['type'] == 'd' and p not in dirs and p not in ('/tmp', '/tmp/man'):
            bad.append('missing   %s/' % p)
    for p in sorted(set(files) - set(exp)):
        bad.append('too many  %s' % p)
    for b in bad:
        print(b)
    nf = sum(1 for r in exp.values() if r['type'] == 'f')
    print('%s: %d of %d files as expected' % (top, nf - sum(1 for b in bad if not b.startswith('too many')), nf)
          + ('; %d remarks' % len(bad) if bad else ''))
    return 1 if bad else 0


def names(top, name=LIST):
    """only the names: every file and directory of the list is there, and no other file (checkall, CHECK-1)"""
    exp = {r['path']: r['type'] for r in csv.DictReader(open(name)) if os.path.basename(r['path']) not in ('.contents', 'lost+found')}
    files, dirs = tree(top)
    files = {p for p in files if os.path.basename(p) != '.contents'}
    bad = ['missing: %s' % p for p, t in sorted(exp.items()) if t == 'f' and p not in files or t == 'd' and p not in dirs and p not in ('/tmp', '/tmp/man')]
    bad += ['not in %s: %s' % (os.path.basename(name), p) for p in sorted(files - set(exp))]
    for b in bad:
        print(b)
    print('names: %d files, %d not as in %s' % (len(files), len(bad), os.path.basename(name)))
    return 1 if bad else 0


def main():
    a = sys.argv[1:]
    if a[:1] == ['--zeus']:
        if a[1:2] == ['write'] and len(a) == 4:
            return write_zeus(a[2], a[3])
        if a[1:2] == ['check'] and len(a) == 3:
            return check(a[2], LISTZ)
        if a[1:2] == ['names'] and len(a) == 3:
            return names(a[2], LISTZ)
        if a[1:2] == ['holds'] and len(a) == 4:
            return write_zeus(a[2], a[3], False)
        if a[1:2] == ['tape'] and len(a) == 3:
            sums = {n: s for s, n in (l.split() for l in open(os.path.join(HERE, 'images-zeus321.sha256')))}
            ok = sha(a[2]) == sums.get(os.path.basename(a[2]))
            print('%s: %s' % (os.path.basename(a[2]), 'the checksum as expected' if ok else 'NOT the checksum of images-zeus321.sha256'))
            return 0 if ok else 1
    if a[:1] == ['write'] and len(a) == 2:
        return write(a[1])
    if a[:1] == ['names'] and len(a) == 2:
        return names(a[1])
    if a[:1] == ['check'] and len(a) == 2:
        return check(a[1])
    sys.exit(__doc__.split('\n\n')[1])


if __name__ == '__main__':
    sys.exit(main())
