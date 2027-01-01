#!/usr/bin/env python3
"""The expected lists of the release: expected-wega.csv, expected-zeus.csv.

  mkexpected.py write TREE     writes the list of WEGA once from an install tree a checkall has passed and
                               host/floppies/manifest.csv, packages.csv; a later release writes it again on purpose, never by the way
  mkexpected.py check TREE     compares an install tree (make install PREFIX=TREE) with the list: a file missing, one
                               too many, another size or checksum; exit status 1 then
  mkexpected.py names TREE     only the names: no file or directory missing, no file too many (checkall)
  mkexpected.py --zeus write|check|names TREE      the same for ZEUS (make install VARIANT=zeus PREFIX=TREE), with host/tapes/manifest.csv

Columns: path, type (f d b c), mode (octal, with the set-user-id bits), uid, gid, links, major, minor, size, sha256.
WEGA: contents (size, checksum) from TREE; mode, owner, devices and links from the manifest (the CONTENTS of the floppies; for what ZEUS
has too those of its tape, owner 2026-12-23), what lies in the packages for /z as their INSTALL leaves it. A man page lies packed on the
floppy and on the disk (NAME.z; mkdisk.py) and unpacked in TREE and in the list. Directories have no links (the file system counts them), directories and devices no size and no checksum; a hard link names the first name of its
i-node in the column links as `=PATH` on every further name.
ZEUS: everything of the installation tape, mode, owner, devices and links from the manifest; the manual pages plain, as in TREE. check leaves out the
devices and the lists .contents, which make install does not make, and lost+found."""
import csv
import hashlib
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tools'))
import paths  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
LIST = os.path.join(HERE, 'expected-wega.csv')
LISTZ = os.path.join(HERE, 'expected-zeus.csv')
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
    # the packages for /z (packages.csv): as their INSTALL leaves them
    sys.path.insert(0, os.path.dirname(MANIFEST))
    import mkpkg
    for r in csv.DictReader(open(os.path.join(os.path.dirname(MANIFEST), 'packages.csv'))):
        for _, f in mkpkg.files(root, r['name'], r['source']):
            p = '/' + os.path.relpath(f, root)
            rows[p] = dict(path=p, type='f', mode='%04o' % mkpkg.mode(f), uid='0', gid='0', links='1', major='', minor='',
                           size=str(os.path.getsize(f)), sha256=sha(f))
    for p in dirs - set(rows):
        if p.startswith('/z/') or any(q.startswith(p + '/') for q in list(rows)):
            rows[p] = dict(path=p, type='d', mode='0777' if p == '/z/learn/play' else '0755', uid='0', gid='0', links='', major='', minor='', size='', sha256='')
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


def write_zeus(root):
    sys.path[:0] = [os.path.join(HERE, '..', 'tapes')]
    import zeusfiles
    rows = {}
    for es in zeusfiles.load(os.path.normpath(root)).values():	# a package over the dumps, as it is installed
        for p, e in sorted(es.items()):
            r = rows[p] = dict(path=p, type=e.type, mode='%04o' % e.mode, uid=str(e.uid), gid=str(e.gid), links='' if e.type == 'd' else '1', major='', minor='', size='', sha256='')
            if e.type == 'f':
                r.update(size=str(len(e.data)), sha256=hashlib.sha256(e.data).hexdigest())
            if e.dev is not None:
                r.update(major=str(e.dev >> 8), minor=str(e.dev & 255))
            if e.link:
                r['links'] = '=' + e.link
                rows[e.link]['links'] = str(int(rows[e.link]['links']) + 1)
    del rows['/']
    for p in [p for p, r in rows.items() if r['type'] == 'f']:	# the directories tar makes when a package is installed: no mode, no owner
        d = os.path.dirname(p)
        while d != '/' and d not in rows:
            rows[d] = dict.fromkeys(COLS, '')
            rows[d].update(path=d, type='d')
            d = os.path.dirname(d)
    return save(LISTZ, rows, [])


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
        if a[1:2] == ['write'] and len(a) == 3:
            return write_zeus(a[2])
        if a[1:2] == ['check'] and len(a) == 3:
            return check(a[2], LISTZ)
        if a[1:2] == ['names'] and len(a) == 3:
            return names(a[2], LISTZ)
    if a[:1] == ['write'] and len(a) == 2:
        return write(a[1])
    if a[:1] == ['names'] and len(a) == 2:
        return names(a[1])
    if a[:1] == ['check'] and len(a) == 2:
        return check(a[1])
    sys.exit(__doc__.split('\n\n')[1])


if __name__ == '__main__':
    sys.exit(main())
