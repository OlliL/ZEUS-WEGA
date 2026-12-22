#!/usr/bin/env python3
"""The expected list of the release WEGA 3.1 (increment 180): host/release/expected-wega31.csv.

  mkexpected.py write [ROOT]   writes the list once from the original root (default: WEGA_ROOT of paths.py) and
                               host/floppies/manifest.csv; a later release writes it again on purpose, never by the way
  mkexpected.py check TREE     compares an install tree (make install PREFIX=TREE) with the list: a file missing, one
                               too many, another size or checksum; exit status 1 then

Columns: path, type (f d b c), mode (octal, with the set-user-id bits), uid, gid, links, major, minor, size, sha256.
Contents (size, checksum) come from the root, without /tmp (what a running system left there) and without the file of our
extractor; mode, owner, devices and links from the manifest (the CONTENTS of the original floppies: the host copy of the
root has no owner and no device). A man page lies packed on the floppy (NAME.z) and unpacked in the root: the root's
form is the release's. Directories have no links (the file system counts them), directories and devices no size and no checksum; a hard link names the first name of its
i-node in the column links as `=PATH` on every further name."""
import csv
import hashlib
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tools'))
import paths  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
LIST = os.path.join(HERE, 'expected-wega31.csv')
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


def manifest():
    """path on the disk -> entry; links -> path of the first name of its i-node"""
    ent, link, prev = {}, {}, None
    for r in csv.DictReader(open(MANIFEST)):
        pre = '/usr' if r['floppy'].startswith('usr') else ''
        p = os.path.normpath(pre + '/' + os.path.join(r['dir'].lstrip('/'), r['diskname'] or r['name']))
        if p.endswith('.z') and r['name'].endswith('.z') and not r['diskname']:
            p = p[:-2]                  # packed on the floppy, unpacked in the release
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
    ent, link = manifest()
    files, dirs = tree(root)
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
            hm = os.stat(f).st_mode & 0o777
            if hm != int(row['mode'], 8) & 0o777 and int(row['mode'], 8) & 0o400:   # unreadable ones were made readable
                bad.append('%s: mode %s in the manifest, %04o in the root (the manifest counts)' % (p, row['mode'], hm))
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
    for p in sorted(set(files) - set(rows)):
        bad.append('file %s of the root is not in the manifest' % p)
    for p in sorted(dirs - set(rows)):
        bad.append('directory %s of the root is not in the manifest' % p)
    with open(LIST, 'w', newline='') as o:
        w = csv.DictWriter(o, COLS, lineterminator='\n')
        w.writeheader()
        for p in sorted(rows):
            w.writerow(rows[p])
    for b in bad:
        print(b)
    kinds = {}
    for r in rows.values():
        kinds[r['type']] = kinds.get(r['type'], 0) + 1
    print('%s: %d entries (%s); %d remarks' % (os.path.relpath(LIST, paths.REPO), len(rows),
          ', '.join('%s %d' % kv for kv in sorted(kinds.items())), len(bad)))
    return 1 if bad else 0


def check(top):
    exp = {r['path']: r for r in csv.DictReader(open(LIST))}
    files, dirs = tree(top)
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


def main():
    a = sys.argv[1:]
    if a[:1] == ['write'] and len(a) <= 2:
        return write(a[1] if len(a) == 2 else paths.WEGA_ROOT)
    if a[:1] == ['check'] and len(a) == 2:
        return check(a[1])
    sys.exit(__doc__.split('\n\n')[1])


if __name__ == '__main__':
    sys.exit(main())
