"""zeusfiles.py: what the installation tape and the disks of ZEUS hold (increment 320): manifest.csv with the contents of an install tree, put into
file systems and read back.

manifest.csv: a line per name. package: root, usr (the two file systems of the installation) or the name of a package of the tape (/etc/package); path;
type f d b c; mode, uid, gid; link: the first name of its i-node, for every further one; major, minor. A manual page packed in the tree (NAME.z,
src/packman.sh) is taken packed. The lists .contents of upkeep(M) are made here: every entry of the directory, in a package those of the package."""
import csv
import datetime
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, '..', 'tools')]
import wegafs as W  # noqa: E402

SRC = os.path.join(HERE, '..', '..', 'src')
INTERLEAVE, CYLINDER = 16, 256		# as samkfs is told: (m n) 16 256
SLOTS = 318				# the free entries of lost+found, as makenewfs makes them
TYPES = {'f': W.IFREG, 'd': W.IFDIR, 'b': W.IFBLK, 'c': W.IFCHR}
SYSTEM = {'root': 6000, 'usr': 12000}	# the file systems of the installation: blocks
PACKAGES = 'acct gopt learn sccs zmenu voldump plzasm games crash'.split()	# files 9 to 17 of the tape


def release_time():
    """the date of the release (src/RELEASE_DATE) in seconds: that of every file of the tape and the disks"""
    with open(os.path.join(SRC, 'RELEASE_DATE')) as f:
        d = datetime.datetime.strptime(f.readline().strip(), '%m/%d/%y %H:%M:%S')
    return int(d.replace(tzinfo=datetime.timezone.utc).timestamp())


class Entry:
    def __init__(self, r):
        self.package, self.path, self.type, self.link = r['package'], r['path'], r['type'], r['link']
        self.mode, self.uid, self.gid = int(r['mode'], 8), int(r['uid']), int(r['gid'])
        self.dev = int(r['major']) << 8 | int(r['minor']) if r['major'] else None
        self.data = b''


def contents(entries):
    """a list .contents as upkeep -i writes it (src/common/cmd/upkeep.c): mode, uid, gid, name"""
    return b''.join(struct.pack('>HHH16s', e.mode, e.uid, e.gid, os.path.basename(e.path).encode()) for e in entries)


def load(tree):
    """package -> its entries by path, the files with their contents. A file that is missing or too many ends the program"""
    res, bad, used = {}, [], set()
    with open(os.path.join(HERE, 'manifest.csv'), newline='') as f:
        for r in csv.DictReader(f):
            e = Entry(r)
            host = tree + e.path
            if e.type == 'f' and os.path.basename(e.path) != '.contents':
                if '/man/' in e.path and not os.path.exists(host) and os.path.isfile(host + '.z'):
                    e.path, host = e.path + '.z', host + '.z'
                    e.link = e.link and e.link + '.z'
                if not os.path.isfile(host):
                    bad.append('missing in %s: %s' % (tree, e.path))
                    continue
                used.add(host)
                with open(host, 'rb') as g:
                    e.data = g.read()
            if len(os.path.basename(e.path)) > W.DIRENT - 2:
                bad.append('a name longer than 14 characters: %s' % e.path)
            res.setdefault(e.package, {})[e.path] = e
    for d, _, fs in os.walk(tree):
        bad += ['not in manifest.csv: %s' % os.path.join(d, x)[len(tree):] for x in fs if os.path.isfile(os.path.join(d, x)) and os.path.join(d, x) not in used and
                x not in ('.contents', '.wegafs-manifest.tsv') and not os.path.join(d, x).startswith((tree + '/tmp/', tree + '/usr/tmp/'))]
    for es in res.values():
        for e in es.values():
            if e.link and es[e.link].data != e.data:
                bad.append('%s is no link of %s in %s' % (e.path, e.link, tree))
            if e.type == 'f' and os.path.basename(e.path) == '.contents':
                d = os.path.dirname(e.path)
                e.data = contents(x for p, x in sorted(es.items()) if os.path.dirname(p) == d and p != d and p != '/')
    if bad:
        sys.exit('zeusfiles: %s' % '\nzeusfiles: '.join(sorted(bad)))
    return res


class Fs(W.Disk):
    """a file system that is filled"""

    def inode_put(self, num, e, nlink, t, data):
        if e.dev is None:
            addr, size = self.write_data(data), len(data)
        else:
            addr, size = [e.dev], 0
        self.write_inode(num, TYPES[e.type] | e.mode, nlink, e.uid, e.gid, size, addr, t)

    def fill(self, entries, top, t):
        """the entries of the package top (root, usr) into the new file system; i-nodes in the order of the names, each directory written once"""
        cut = len('/usr') if top == 'usr' else 0
        es = {e.path[cut:] or '/': e for e in entries.values()}
        num, links = {'/': W.ROOTINO}, {}
        for i, p in enumerate((p for p, e in sorted(es.items()) if p != '/' and not e.link), W.ROOTINO + 1):
            num[p] = i
        for p, e in es.items():
            if e.link:
                num[p] = num[e.link[cut:]]
            links[num[p]] = links.get(num[p], 0) + 1
        inside = {p: [] for p, e in es.items() if e.type == 'd'}
        for p in sorted(es):
            if p != '/':
                inside[os.path.dirname(p)].append(p)
        self.free_data(self.inode(W.ROOTINO))
        for p, e in sorted(es.items()):
            if e.link:
                continue
            if e.type != 'd':
                self.inode_put(num[p], e, links[num[p]], t, e.data)
                continue
            names = [(num[p], '.'), (num[os.path.dirname(p)], '..')] + [(num[q], os.path.basename(q)) for q in inside[p]]
            slots = SLOTS + 2 - len(names) if p == '/lost+found' else 0
            self.inode_put(num[p], e, 2 + sum(es[q].type == 'd' for q in inside[p]), t, b''.join(struct.pack('>H14s', n, x.encode()) for n, x in names) + bytes(W.DIRENT * slots))

    def raw_inode(self, num, raw):
        n, o = 2 + (num - 1) // W.INOPB, (num - 1) % W.INOPB * W.ISIZE
        b = bytearray(self.block(n))
        b[o:o + W.ISIZE] = raw
        self.put(n, b)

    def clear(self, num):
        ino = self.inode(num)
        if ino.kind() in (W.IFREG, W.IFDIR):
            self.free_data(ino)
        self.raw_inode(num, bytes(W.ISIZE))


def make_fs(path, top, entries, t):
    """a new file system of the installation in the file path: what samkfs and sarestor leave"""
    W.format_fs(path, SYSTEM[top], t, INTERLEAVE, CYLINDER)
    fs = Fs(path)
    fs.fill(entries, top, t)
    return fs


def check_fs(fs, top, entries, what):
    """the file system read back holds the entries and no others; the number of faults"""
    pre, bad, first = '/usr' if top == 'usr' else '', [], {}
    found = {pre + (p if p != '/' or not pre else ''): x for p, x in fs.walk()}
    for p, x in found.items():
        first.setdefault(x.num, []).append(p)
    for p in sorted(set(found) ^ set(entries)):
        bad.append('%s: %s' % ('too many' if p in found else 'missing', p))
    for p in sorted(set(found) & set(entries)):
        e, x = entries[p], found[p]
        same = (x.mode, x.uid, x.gid) == (TYPES[e.type] | e.mode, e.uid, e.gid)
        if e.type == 'f':
            same = same and fs.read(x) == e.data
        elif e.dev is not None:
            same = same and x.addr[0] & 0xffff == e.dev
        if e.type != 'd':
            same = same and x.nlink == len(first[x.num]) and x.num == found.get(e.link or p, x).num
        if not same:
            bad.append('differs: %s' % p)
    for b in bad:
        print('zeusfiles: %s: %s' % (what, b))
    return len(bad)
