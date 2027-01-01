#!/usr/bin/env python3
"""mkzeusdisk.py: a hard disk with ZEUS as a raw image, from the install tree of the ZEUS build and host/tapes/manifest.csv (increment 320).

  mkzeusdisk.py --tree TREE --out DISK.img [--package NAME ...] [--src] [--plz DIR]

The disk is the SMD disk of 128 MB of the model 31 Plus (1024 cylinders, 8 heads, 32 sectors), as the programs of the installation tape leave
it (host/mame/zeus_install.py runs them in MAME; zeusdiskcmp.py compares the two disks):
  sawbz      block 0: the table of the virtual disks, the root, swap and pipe devices
  samkfs     the root (8000 blocks) and /usr (12000), interleave 16, 256 blocks in a cylinder
  sarestor   the files of the system
  makenewfs  the devices of other disks out of /dev, the links usr, swap, root, tmp, z; the labels; /tmp and /z with lost+found;
             its own mode 000
Every time is that of src/RELEASE_DATE: two runs give the same image.
--package: a package of the tape (/etc/package: acct, gopt, learn ...) installed.
--src: the sources on /z: src of the repository as mkdisk.py --zgit puts them on the disk of WEGA, without src/wega but for
  its head, which lint reads (the files git knows, with their changes; root, 755 and 644), for the native build: make VARIANT=zeus VDEF=-DZEUS PREFIX=/z/install all install in /z/src.
--plz: plz, plzsys and plzcg of DIR into /usr/bin (0751, owner 3, group 0 as on WEGA): ZEUS has libp.a and the passes plzcg2, plzcg3 but not these
  three, and libp and plzcg are written in PLZ/SYS: the native build cannot do without them (owner 2026-12-27). plzcg must be the one of the ZEUS build, as its passes."""
import argparse
import os
import struct
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, '..', 'tools'), os.path.join(HERE, '..', 'tapes')]
import mkzfs  # noqa: E402
import wegafs as W  # noqa: E402
import zeusfiles as F  # noqa: E402
import reldate  # noqa: E402  (host/tools)

BLOCKS = 262144
PARTS = (('usr', 0, 12000), ('swap', 12000, 3200), ('root', 15200, 8000), ('tmp', 23200, 4000), ('z', 27200, 234944))	# smd0 to smd4
MAJOR = 8			# the block device smd


def block0():
    root = PARTS[2]
    b = bytearray(W.BSIZE)
    struct.pack_into('>II', b, 0, 0xDEADBABE, 1)
    struct.pack_into('>I', b, 0x0E, 1)		# the root is on an smd too
    struct.pack_into('>IHHHI', b, 0x14, root[1], MAJOR << 8 | 2, MAJOR << 8 | 1, MAJOR << 8 | 2, PARTS[1][2])	# root, swap, pipe
    for i, (name, off, size) in enumerate(PARTS):
        struct.pack_into('>II8s', b, 0x22 + 16 * i, off, size, name.encode())
    return bytes(b)


class Fs(F.Fs):
    def change(self, path, **new):
        ino = self.lookup(path)
        for k, v in new.items():
            setattr(ino, k, v)
        n, o = 2 + (ino.num - 1) // W.INOPB, (ino.num - 1) % W.INOPB * W.ISIZE
        b = bytearray(self.block(n))
        b[o:o + 4] = struct.pack('>Hh', ino.mode, ino.nlink)
        self.put(n, b)

    def link(self, old, new):
        d, name = new.rsplit('/', 1)
        ino = self.lookup(old)
        self.change(old, nlink=ino.nlink + 1)
        self.add_entry(self.lookup(d), ino.num, name)

    def unlink(self, path):
        d, name = path.rsplit('/', 1)
        dino, ino = self.lookup(d), self.lookup(path)
        blks, data = self.blocks(dino), bytearray(self.read(dino))
        for o in range(0, len(data), W.DIRENT):
            if W.be(data, o, 2) and data[o + 2:o + W.DIRENT].split(b'\0')[0].decode() == name:
                data[o:o + 2] = b'\0\0'
        for k, b in enumerate(blks):
            self.put(b, data[k * W.BSIZE:(k + 1) * W.BSIZE])
        if ino.nlink > 1:
            self.change(path_of(self, ino), nlink=ino.nlink - 1)
        else:
            self.clear(ino.num)

    def lost_found(self, t):
        self.make('/lost+found', W.IFDIR | 0o750, 0, 0, t)
        d = self.lookup('/lost+found')
        body = self.read(d) + bytes(W.DIRENT * F.SLOTS)
        self.free_data(d)
        self.write_inode(d.num, d.mode, d.nlink, d.uid, d.gid, len(body), self.write_data(body), t)

    def finish(self, label, blocks, t):
        """the super block: no free inodes at hand (the kernel looks for them), the counts, the time, the label"""
        sb = self.sb
        sb[208:410] = bytes(202)
        free = sum(self.inode(i).mode == 0 for i in range(1, (self.isize - 2) * W.INOPB + 1))
        W.put_be(sb, W.SB_TINODE, 2, free)
        W.put_be(sb, W.SB_TFREE, 4, self.count_free())
        W.put_be(sb, W.SB_TIME, 4, t)
        sb[W.SB_N + 2:W.SB_N + 14] = label.encode().ljust(6, b'\0') + b'1'.ljust(6, b'\0')
        self.save()
        os.truncate(self.path, blocks * W.BSIZE)

    def count_free(self):
        nf, lst, n = W.be(self.sb, 6, 2), self.sb[8:208], 0
        while nf:
            b = W.be(lst, 0, 4)
            n += nf - (not b)
            if not b:
                break
            fb = self.block(b)
            nf, lst = W.be(fb, 0, 2), fb[2:202]
        return n


def package(fs, root, entries, t):
    """the files of a package that lie on this file system (root: '', '/usr' or '/z'), with the directories tar makes"""
    for p, e in sorted(entries.items()):
        if ('/' + p.split('/')[1] if p.startswith(('/usr/', '/z/')) else '') != root:
            continue
        if e.type != 'f' or e.link:
            sys.exit('mkzeusdisk: %s: only plain files are unpacked' % p)
        p = p[len(root):]
        for i in range(2, p.count('/') + 1):
            d = '/'.join(p.split('/')[:i])
            try:
                fs.lookup(d)
            except KeyError:
                fs.make(d, W.IFDIR | 0o755, 0, 0, t)
        fs.make(p, W.IFREG | e.mode, e.uid, e.gid, t, e.data)


def sources(fs, t):
    """src into /z"""
    made = {''}
    for p, (ex, data) in sorted(mkzfs.sources(True).items()):
        if p.startswith('src/wega/') and not p.startswith('src/wega/head/'):
            continue
        parts = p.split('/')
        if max(map(len, parts)) > W.DIRENT - 2:
            sys.exit('mkzeusdisk: %s: a name longer than 14 characters' % p)
        for i in range(1, len(parts)):
            d = '/' + '/'.join(parts[:i])
            if d not in made:
                made.add(d)
                fs.make(d, W.IFDIR | 0o755, 0, 0, t)
        fs.make('/' + p, W.IFREG | (0o755 if ex else 0o644), 0, 0, t, data)


def path_of(fs, ino):
    return next(p for p, x in fs.walk() if x.num == ino.num)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--tree', required=True)
    ap.add_argument('--out', required=True)
    ap.add_argument('--package', action='append', default=[], choices=F.PACKAGES)
    ap.add_argument('--src', action='store_true')
    ap.add_argument('--plz')
    a = ap.parse_args()
    files, t = F.load(os.path.normpath(a.tree)), reldate.seconds()
    with tempfile.TemporaryDirectory() as tmp, open(a.out, 'wb') as out:
        out.truncate(BLOCKS * W.BSIZE)
        for name, off, size in PARTS:
            if name == 'swap':
                continue
            p = os.path.join(tmp, name)
            W.format_fs(p, size, t, F.INTERLEAVE, F.CYLINDER)
            fs = Fs(p)
            if name in files:
                fs.fill(files[name], name, t)
                if F.check_fs(fs, name, files[name], name):
                    sys.exit(1)
            if name == 'root':
                for x in [x for _, x in fs.directory(fs.lookup('/dev')) if x.lstrip('r')[:-1] in ('md', 'zd')]:
                    fs.unlink('/dev/' + x)
                for i, (x, _, _) in enumerate(PARTS):
                    fs.link('/dev/smd%d' % i, '/dev/' + x)
                    if x != 'swap':
                        fs.link('/dev/rsmd%d' % i, '/dev/r' + x)
                fs.change('/etc/makenewfs', mode=W.IFREG)
            elif name != 'usr':
                fs.lost_found(t)
            if name == 'z' and a.src:
                # a day before: the first boot offers the date of the super block, in the time zone some hours before t, and make
                # takes what it builds then for older than the sources (measured by the owner's build, 2026-12-27)
                sources(fs, t - 86400)
            if name in ('root', 'usr', 'z'):
                for x in a.package:
                    package(fs, '' if name == 'root' else '/' + name, files[x], t)
            if name == 'usr' and a.plz:
                for x in ('plz', 'plzcg', 'plzsys'):
                    with open(os.path.join(a.plz, x), 'rb') as f:
                        fs.make('/bin/' + x, W.IFREG | 0o751, 3, 0, t, f.read())
            fs.finish('root' if name == 'root' else '/' + name, size, t)
            if name == 'usr':
                fs.put(0, block0())
                fs.save()
            with open(p, 'rb') as f:
                out.seek(off * W.BSIZE)
                out.write(f.read())
    print('mkzeusdisk: %s, %d blocks' % (a.out, BLOCKS))


if __name__ == '__main__':
    main()
