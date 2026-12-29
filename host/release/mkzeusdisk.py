#!/usr/bin/env python3
"""mkzeusdisk.py: a hard disk with ZEUS 3.21 as a raw image, made from the installation tape on the host (increment 270).

  mkzeusdisk.py TAPE.tap DISK.img [--time SECONDS] [--package NAME ...] [--src] [--plz DIR]

The disk is the SMD disk of 128 MB of the model 31 Plus (1024 cylinders, 8 heads, 32 sectors). What the programs do that install
ZEUS there (host/mame/zeus_install.py runs them in MAME), in their order:
  sawbz      block 0: the table of the virtual disks, the root, swap and pipe devices
  samkfs     the root (6000 blocks) and /usr (12000), interleave 16, 256 blocks in a cylinder
  sarestor   files 5 and 6 into the root, 7 and 8 into /usr: the inodes keep their numbers and times
  makenewfs  the devices of other disks out of /dev, the links usr, swap, root, tmp, z; the labels; /tmp and /z with lost+found;
             its own mode 000
--package: a package of the tape (/etc/package: acct, gopt, learn ...), its tar file unpacked over the disk.
--src: the sources on /z: src and old of the repository as mkdisk.py --zgit puts them on the disk of WEGA, without src/wega but for
  its head, which old/ and lint read (the files git knows, with their changes; root, 755 and 644), for the native build: make VARIANT=zeus VDEF=-DZEUS OLDROOT=/z/oldroot PREFIX=/z/install all install in /z/src.
--plz: plz, plzsys and plzcg of DIR into /usr/bin (0751, owner 3, group 0 as on WEGA): ZEUS 3.21 has libp.a and the passes plzcg2, plzcg3 but not these
  three, and libp and plzcg are written in PLZ/SYS: the native build cannot do without them (owner 2026-12-27). plzcg must be the one of the ZEUS build, as its passes.
--time: the time of what is made here (default: the date of the last dump), so that two runs give the same image."""
import argparse
import io
import os
import struct
import sys
import tarfile
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, '..', 'tools'), os.path.join(HERE, '..', 'tapes')]
import mkzfs  # noqa: E402
import wegafs as W  # noqa: E402
import zeustape as Z  # noqa: E402

BLOCKS, CYLINDER, INTERLEAVE = 262144, 256, 16
PARTS = (('usr', 0, 12000), ('swap', 12000, 3200), ('root', 15200, 6000), ('tmp', 21200, 6000), ('z', 27200, 234944))	# smd0 to smd4
MAJOR = 8			# the block device smd
PACKAGES = 'acct gopt learn sccs zmenu voldump plzasm games crash'.split()	# files 9 to 17 of the tape
SLOTS = 318			# the files makenewfs makes and removes in lost+found


def block0():
    root = PARTS[2]
    b = bytearray(W.BSIZE)
    struct.pack_into('>II', b, 0, 0xDEADBABE, 1)
    struct.pack_into('>I', b, 0x0E, 1)		# the root is on an smd too
    struct.pack_into('>IHHHI', b, 0x14, root[1], MAJOR << 8 | 2, MAJOR << 8 | 1, MAJOR << 8 | 2, PARTS[1][2])	# root, swap, pipe
    for i, (name, off, size) in enumerate(PARTS):
        struct.pack_into('>II8s', b, 0x22 + 16 * i, off, size, name.encode())
    return bytes(b)


class Fs(W.Disk):
    def restor(self, d):
        """a dump into the file system (restor r)"""
        par, maps, inodes = Z.dump_read(d)
        for num in range(1, (self.isize - 2) * W.INOPB + 1):
            if num not in maps[Z.TS_CLRI]:
                self.clear(num)
        for num, dinode, data in inodes:
            self.clear(num)
            mode, = struct.unpack_from('>H', dinode)
            raw = bytearray(dinode)
            if mode & W.IFMT in (W.IFREG, W.IFDIR):
                raw[12:52] = b''.join(a.to_bytes(3, 'big') for a in (self.write_data(data) + [0] * 13)[:13]) + b'\0'
            self.raw_inode(num, raw)
        return par['date']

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
        body = self.read(d) + bytes(W.DIRENT * SLOTS)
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


def package(fs, root, data):
    """the members of the tar file of a package that lie on this file system (root: '/' or '/usr')"""
    with tarfile.open(fileobj=io.BytesIO(data)) as tar:
        for m in tar:
            path = '/' + m.name.lstrip('./')
            on_usr = path.startswith('/usr/')
            if on_usr != (root == '/usr'):
                continue
            if on_usr:
                path = path[4:]
            if not m.isfile():
                sys.exit('mkzeusdisk: %s: only plain files are unpacked' % m.name)
            fs.make(path, W.IFREG | m.mode & 0o7777, m.uid, m.gid, m.mtime, tar.extractfile(m).read())


def sources(fs, t):
    """src and old into /z"""
    made = {''}
    for p, (ex, data) in sorted(mkzfs.build_only(mkzfs.sources(True)).items()):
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
    ap.add_argument('tape')
    ap.add_argument('disk')
    ap.add_argument('--time', type=int)
    ap.add_argument('--package', action='append', default=[], choices=PACKAGES)
    ap.add_argument('--src', action='store_true')
    ap.add_argument('--plz')
    a = ap.parse_args()
    tape = [b''.join(r) for r in Z.tap_read(a.tape)]
    t = a.time or Z.dump_read(tape[8])[0]['date']
    with tempfile.TemporaryDirectory() as tmp, open(a.disk, 'wb') as out:
        out.truncate(BLOCKS * W.BSIZE)
        for name, off, size in PARTS:
            if name == 'swap':
                continue
            p = os.path.join(tmp, name)
            W.format_fs(p, size, t, INTERLEAVE, CYLINDER)
            fs = Fs(p)
            for n in {'root': (5, 6), 'usr': (7, 8)}.get(name, ()):
                fs.restor(tape[n])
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
            if name in ('root', 'usr'):
                for x in a.package:
                    package(fs, '/usr' if name == 'usr' else '/', tape[9 + PACKAGES.index(x)])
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
    print('mkzeusdisk: %s, %d blocks' % (a.disk, BLOCKS))


if __name__ == '__main__':
    main()
