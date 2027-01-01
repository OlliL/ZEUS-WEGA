#!/usr/bin/env python3
"""mkdisk.py - a whole WEGA hard disk as a raw image (increment 180, step 2): what sa.format, sa.mkfs and sa.install leave on it.

  mkdisk.py --tree PREFIX --pack PACK --out IMAGE [--drive K5504|MAME151] [--kernel FILE] [--z DIR] [--zgit] [--time SECONDS]

  --tree    the install tree (make install PREFIX=...): every entry of host/release/expected-wega.csv is taken from it
            (mode, owner, devices and links from the list; a file must have the size and checksum of the list)
  --pack    the host pack (host/pack/pack): the manual pages the floppies hold packed (NAME.z in host/floppies/manifest.csv) are packed on the disk too
  --kernel  the kernel of the disk, /wega (default: PREFIX/wega). Its table md_sizes gives the partitions of the drive 0:
            the file systems are made as large as the kernel will use them, so a kernel with another Z needs its own disk
  --drive   the drive type of sector 0 (sa.format.c, typ[]): K5504 ROB K5504.50, 1024 cylinders, 5 heads, 18 sectors
            (disk 1); MAME151 1024/16/18 (disk 2: the disk of the owner in MAME, "MAME 151MB")
  --z DIR   the files of DIR into the file system /z (owner root, modes 755 for a program, 644 else; default: empty)
  --zgit    src of the repository into /z, the files git knows with their changes (host/tools/mkzfs.py; the native build: make PREFIX=/z/install all install in /z/src)
  --time    the time of everything (default: that of the release, host/tools/reldate.py): two runs give the same image

The disk (measured on an installed disk of the owner in MAME, 2026-12-21, and p8k_wdc.cpp of MAME):
- Sector 0: the table of the controller (WDC_4.2, PAR at 8: drive type, cylinders, heads, sectors, precompensation, ramp,
  the constants of the WDC; the bad track table BTT at 0x88: empty). The rest of the first cylinder is zero; the kernel's
  block 0 is the first sector of the second cylinder.
- The partitions of md_sizes, in the order of the kernel: md0 /usr, md1 swap, md2 /, md3 /tmp, md4 /z (sa.install puts the
  primary boot loader /pb.image into block 0 of md0: the monitor boots it by O D).
- A file system as /etc/mkfs makes it (wegafs.format_fs), with lost+found (160 slots as /etc/mlf); names /usr, /tmp, /z with
  pack 1, the root none. The tree: /usr/... in md0, the rest in md2 (/usr, /tmp, /z are its mount points; /tmp/man lies in
  md2 below the mount point, as on the installed disk). md3 and md4 hold lost+found only (without --z).
The image is read back and checked against the list."""
import argparse
import csv
import hashlib
import os
import struct
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'tools'))
import wegafs as W  # noqa: E402
import mkzfs  # noqa: E402
import reldate  # noqa: E402
sys.path.insert(0, os.path.join(HERE, '..', 'floppies'))
import mkfloppies  # noqa: E402

LIST = os.path.join(HERE, 'expected-wega.csv')
BS = W.BSIZE
# drive types: name (12), cylinders, heads, sectors, precompensation, ramp, z0 z1 n0 x0 n1 x1 (sa.format.c typ[]; MAME151 as
# measured in sector 0 of the owner's formatted disk)
DRIVES = {'K5504': ('ROB K5504.50', 1024, 5, 18, 1024, 1, 203, 209, 251, 253, 241, 243),
          'MAME151': ('MAME 151MB  ', 1024, 16, 18, 100, 1, 203, 209, 251, 253, 241, 243)}
# sector 0 beside PAR: the bytes of a disk formatted by sa.format in MAME (the RAM of the controller as MAME models it:
# 0x81, the fields its set_disk_valid writes; a guess for the real controller, whose firmware writes its own RAM there)
FILL = 0x81
FIXED = {48: 0x00, 49: 0x01, 69: 0x83, 70: 0x59, 71: 0x01, 72: 0x00, 73: 0x6c, 74: 0, 75: 0, 80: 0, 82: 0, 83: 0x80, 84: 0xfe,
         85: 0, 86: 0, 87: 0, 88: 0x01, 91: 0x33, 92: 0, 93: 0x12, 95: 0, 96: 0, 97: 0x02, 98: 0, 99: 0, 103: 0, 104: 0x41,
         105: 0xd7, 106: 0x28}
BTT = 0x88
NAMES = {0: ('/usr', '1'), 2: ('', ''), 3: ('/tmp', '1'), 4: ('/z', '1')}   # md -> s_fname, s_fpack
MOUNT = {0: '/usr', 3: '/tmp', 4: '/z'}


def die(s):
    sys.exit('mkdisk: ' + s)


def sector0(drive):
    name, cyl, heads, sec, prk, rmp, *k = DRIVES[drive]
    s = bytearray([FILL] * BS)
    s[0:7] = b'WDC_4.2'
    s[8:20] = name.encode('latin-1')
    s[20:23] = bytes(3)
    s[23:30] = bytes([cyl & 0xff, cyl >> 8, heads, sec, prk & 0xff, prk >> 8, rmp])
    s[30:36] = bytes(6)
    s[36:42] = bytes(k)
    useful = cyl * heads * sec - heads * sec    # set_disk_valid of p8k_wdc.cpp
    s[42:46] = struct.pack('<HH', (useful % 65536 - 1) & 0xffff, useful // 65536)
    s[46:48] = b'\x01\x09'
    for o, v in FIXED.items():
        s[o] = v
    s[BTT:BTT + 125] = bytes(125)
    s[BTT + 2:BTT + 5] = b'\xff\xff\xff'
    return bytes(s)


def md_sizes(kernel):
    """the partitions of drive 0 (offset, size) from the table md_sizes of the kernel: 20 entries of short drive, long
    offset, long size (wpar.c: 10 of drive 0, 10 of drive 1; the first five follow each other)"""
    d = open(kernel, 'rb').read()
    hits = []
    for i in range(0, len(d) - 200, 2):
        e = [struct.unpack_from('>hll', d, i + 10 * k) for k in range(20)]
        if all(x[0] == 0 for x in e[:10]) and all(x[0] == 1 for x in e[10:]) and e[0][1] == 0 and e[0][2] > 0 \
                and all(e[k + 1][1] == e[k][1] + e[k][2] for k in range(4)):
            hits.append([(x[1], x[2]) for x in e[:10]])
    if len(hits) != 1:
        die('%s: the table md_sizes found %d times' % (kernel, len(hits)))
    return hits[0]


class Fs:
    """a file system: the tree in nodes (dict: kind, mode, uid, gid, dev, data, kids), written once"""
    def __init__(self, blocks, t, md):
        self.blocks, self.t, self.md = blocks, t, md
        self.root = dict(kind='d', mode=0o777, uid=0, gid=0, kids={})
        self.root['kids']['lost+found'] = dict(kind='d', mode=0o750, uid=0, gid=0, kids={}, slots=158)

    def node(self, path, make=False):
        n = self.root
        for p in [p for p in path.split('/') if p]:
            if len(p.encode('latin-1')) > W.DIRENT - 2:
                die('%s: a name of more than 14 characters' % path)
            if p not in n['kids']:
                if not make:
                    raise KeyError(path)
                n['kids'][p] = dict(kind='d', mode=0o755, uid=0, gid=0, kids={})
            n = n['kids'][p]
        return n

    def add(self, path, node):
        d, name = os.path.split(path)
        par = self.node(d)
        if name in par['kids'] and par['kids'][name]['kind'] == 'd' and node['kind'] == 'd':
            node['kids'] = par['kids'][name]['kids']
        par['kids'][name] = node

    def write(self, path, name, pack, boot=b''):
        W.format_fs(path, self.blocks, self.t)
        self.d = W.Disk(path)
        self.next, self.last = 3, (self.d.isize - 2) * W.INOPB
        self.d.put(0, boot)
        self.number(self.root, W.ROOTINO)
        self.links = {}
        self.count(self.root)
        self.dir(self.root, W.ROOTINO)
        sb = self.d.sb
        W.put_be(sb, 208, 2, 0)            # no free i-nodes at hand: the kernel looks for them (as mkzfs.py)
        sb[210:410] = bytes(200)
        W.put_be(sb, W.SB_TINODE, 2, self.last - (self.next - 1))
        W.put_be(sb, W.SB_TFREE, 4, self.free())
        o = W.SB_N + 2
        sb[o:o + 12] = name.encode('latin-1').ljust(6, b'\0') + pack.encode('latin-1').ljust(6, b'\0')
        self.d.save()
        if os.path.getsize(path) > self.blocks * BS:
            die('md%d: more than %d blocks' % (self.md, self.blocks))
        os.truncate(path, self.blocks * BS)

    def number(self, n, num):
        n['ino'] = num
        for k, x in sorted(n.get('kids', {}).items()):
            if 'ino' not in x:
                if self.next > self.last:
                    die('md%d: out of i-nodes' % self.md)
                self.next += 1
                self.number(x, self.next - 1)

    def count(self, n):
        for x in n.get('kids', {}).values():
            self.links[x['ino']] = self.links.get(x['ino'], 0) + 1
            if x['kind'] == 'd':
                self.count(x)

    def dir(self, n, num):
        ent = [(num, '.'), (n.get('up', num), '..')]
        subs = 0
        for name, x in sorted(n['kids'].items()):
            ent.append((x['ino'], name))
            if x.get('done'):
                continue
            x['done'] = True
            if x['kind'] == 'd':
                subs += 1
                x['up'] = num
                self.dir(x, x['ino'])
            elif x['kind'] in 'bc':
                mode = (W.IFBLK if x['kind'] == 'b' else W.IFCHR) | x['mode']
                self.d.write_inode(x['ino'], mode, self.links[x['ino']], x['uid'], x['gid'], 0, [x['dev']], self.t)
            else:
                self.d.write_inode(x['ino'], W.IFREG | x['mode'], self.links[x['ino']], x['uid'], x['gid'], len(x['data']),
                                   self.d.write_data(x['data']), x.get('t', self.t))
        body = b''.join(k.to_bytes(2, 'big') + s.encode('latin-1').ljust(14, b'\0') for k, s in ent) + bytes(16 * n.get('slots', 0))
        if num == W.ROOTINO:
            self.d.free_data(self.d.inode(num))
        self.d.write_inode(num, W.IFDIR | n['mode'], 2 + subs, n['uid'], n['gid'], len(body), self.d.write_data(body), self.t)

    def free(self):
        nf, lst, n = W.be(self.d.sb, 6, 2), self.d.sb[8:208], 0
        while nf:
            b = W.be(lst, 0, 4)
            n += nf - (not b)
            if not b:
                break
            fb = self.d.block(b)
            nf, lst = W.be(fb, 0, 2), fb[2:202]
        return n


def place(p):
    """the partition of a path of the list, and the path there"""
    return (0, p[4:]) if p.startswith('/usr/') else (4, p[2:]) if p.startswith('/z/') else (2, p)


def sha(b):
    return hashlib.sha256(b).hexdigest()


def packed(rows, tree, pack):
    """the rows of the list as the disk has them: a manual page that is packed on the floppies is NAME.z; the packed data by path"""
    names = {'/usr' + os.path.normpath('/' + os.path.join(r['dir'].lstrip('/'), r['name'][:-2]))
             for r in csv.DictReader(open(os.path.join(HERE, '..', 'floppies', 'manifest.csv'))) if r['dir'].startswith('/man/') and r['name'].endswith('.z')}
    out, data = [], {}
    for r in rows:
        r = dict(r)
        first = r['links'][1:] if r['links'].startswith('=') else ''
        if first in names:
            r['links'] = '=' + first + '.z'
        if r['path'] in names:
            f = os.path.join(tree, r['path'].lstrip('/'))
            r['path'] += '.z'
            data[r['path']], why = mkfloppies.pack_file(pack, f)
            if data[r['path']] is None:
                die('pack %s: %s' % (f, why))
        out.append(r)
    if len(data) != len(names):
        die('%d packed pages in the manifest, %d in the list' % (len(names), len(data)))
    return out, data


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--tree', required=True)
    ap.add_argument('--pack', required=True)
    ap.add_argument('--out', required=True)
    ap.add_argument('--drive', default='K5504', choices=sorted(DRIVES))
    ap.add_argument('--kernel')
    ap.add_argument('--z')
    ap.add_argument('--zgit', action='store_true')
    ap.add_argument('--time', type=int, default=reldate.seconds())
    a = ap.parse_args()
    kernel = a.kernel or os.path.join(a.tree, 'wega')
    _, cyl, heads, sec = DRIVES[a.drive][:4]
    first = heads * sec
    usable = (cyl - 1) * heads * sec
    parts = md_sizes(kernel)
    for k, (o, n) in enumerate(parts[:5]):
        if n and o + n > usable:
            die('md%d (%d blocks from %d) does not fit the %d blocks of the drive %s: a kernel for another disk?' % (k, n, o, usable, a.drive))
    fs = {k: Fs(parts[k][1], a.time, k) for k in (0, 2, 3, 4)}
    rows, pages = packed(csv.DictReader(open(LIST)), a.tree, a.pack)
    byname, bad = {}, []
    for r in rows:
        p = r['path']
        k, rel = place(p)
        if r['links'].startswith('='):
            continue
        node = dict(kind=r['type'], mode=int(r['mode'], 8), uid=int(r['uid']), gid=int(r['gid']), kids={})
        if r['type'] in 'bc':
            node['dev'] = int(r['major']) << 8 | int(r['minor'])
        elif r['type'] == 'f':
            f = kernel if p == '/wega' else os.path.join(a.tree, (p[:-2] if p in pages else p).lstrip('/'))
            if not os.path.isfile(f):
                bad.append('missing %s' % p)
                continue
            node['data'] = open(f, 'rb').read()
            if p != '/wega' and (len(node['data']) != int(r['size']) or sha(node['data']) != r['sha256']):
                bad.append('differs %s' % p)
            node['data'] = pages.get(p, node['data'])
        byname[p] = node
        if r['type'] == 'd' and p in MOUNT.values():
            fs[2].node(p, True).update(mode=node['mode'], uid=node['uid'], gid=node['gid'])
            continue
        fs[k].node(os.path.dirname(rel), True)
        fs[k].add(rel, node)
    for r in rows:
        if r['links'].startswith('='):
            p, first_name = r['path'], r['links'][1:]
            k, rel = place(p)
            if place(first_name)[0] != k:
                bad.append('link %s to %s: another file system' % (p, first_name))
                continue
            if first_name in byname:
                fs[k].add(rel, byname[first_name])
    if a.z:
        for d, ds, fl in os.walk(a.z):
            ds.sort()
            rel = os.path.relpath(d, a.z)
            for n in sorted(fl):
                q = os.path.join(d, n)
                fs[4].node('' if rel == '.' else rel, True)
                fs[4].add(os.path.normpath(os.path.join('/', rel, n)),
                          dict(kind='f', mode=0o755 if os.access(q, os.X_OK) else 0o644, uid=0, gid=0, data=open(q, 'rb').read()))
    if a.zgit:
        for p, (ex, data) in sorted(mkzfs.sources(True).items()):
            fs[4].node(os.path.dirname(p), True)
            # a day before, as on the disk of ZEUS (mkzeusdisk.py): what make builds must be newer than the sources
            fs[4].add('/' + p, dict(kind='f', mode=0o755 if ex else 0o644, uid=0, gid=0, data=data, t=a.time - 86400))
    if bad:
        print('\n'.join(bad))
        die('%d entries of the list are missing in the tree or differ' % len(bad))
    pb = byname['/pb.image']['data']
    img = bytearray(cyl * heads * sec * BS)
    img[0:BS] = sector0(a.drive)
    with tempfile.TemporaryDirectory() as t:
        for k, f in fs.items():
            p = os.path.join(t, 'md%d' % k)
            f.write(p, *NAMES[k], boot=pb if k == 0 else b'')
            o = (first + parts[k][0]) * BS
            img[o:o + f.blocks * BS] = open(p, 'rb').read()
    with open(a.out, 'wb') as h:
        h.write(img)
    check(a.out, rows, parts, first, kernel, fs, a.tree, pages)
    print('%s: drive %s, %d blocks; md0 /usr %d, md1 swap %d, md2 / %d, md3 /tmp %d, md4 /z %d blocks' %
          (a.out, a.drive, cyl * heads * sec, *[parts[k][1] for k in range(5)]))


def check(out, rows, parts, first, kernel, fs, tree, pages):
    """read the image back: every entry of the list with its type, mode, owner, links, device, its data as in the install tree (pages: the packed ones)"""
    img = open(out, 'rb').read()
    with tempfile.TemporaryDirectory() as t:
        im = {}
        for k in fs:
            p = os.path.join(t, 'md%d' % k)
            o = (first + parts[k][0]) * BS
            open(p, 'wb').write(img[o:o + parts[k][1] * BS])
            im[k] = W.Image(p)
        bad = []
        nlink = {}
        for r in rows:
            p = r['path']
            k, rel = place(p)
            try:
                ino = im[k].lookup(rel)
            except KeyError:
                bad.append('not on the disk: %s' % p)
                continue
            kind = {W.IFDIR: 'd', W.IFREG: 'f', W.IFBLK: 'b', W.IFCHR: 'c'}.get(ino.kind())
            if kind != r['type'] or ino.mode & 0o7777 != int(r['mode'], 8) or (ino.uid, ino.gid) != (int(r['uid']), int(r['gid'])):
                bad.append('%s: type, mode or owner' % p)
            if kind in 'bc' and ino.addr[0] != int(r['major']) << 8 | int(r['minor']):
                bad.append('%s: device' % p)
            if kind == 'f':
                want = sha(pages[p] if p in pages else open(kernel if p == '/wega' else os.path.join(tree, p.lstrip('/')), 'rb').read())
                if sha(im[k].read(ino)) != want:
                    bad.append('%s: data' % p)
                first_name = r['links'][1:] if r['links'].startswith('=') else p
                nlink.setdefault((k, ino.num), set()).add(first_name)
                if not r['links'].startswith('=') and ino.nlink != int(r['links']):
                    bad.append('%s: %d links, the list %s' % (p, ino.nlink, r['links']))
        bad += ['%s: names of different i-nodes in one' % v for v in nlink.values() if len(v) > 1]
    if bad:
        print('\n'.join(bad[:50]))
        die('the image does not hold the list (%d differences)' % len(bad))
    print('check: the %d entries of the list are on the disk' % len(rows))


if __name__ == '__main__':
    main()
