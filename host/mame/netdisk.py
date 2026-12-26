#!/usr/bin/env python3
"""netdisk.py zeus|wega BASE.chd KERNEL INSTALL OUT.chd [-s NAME=VALUE ...] [-f PATH=FILE ...] [-e PATH ...]: a disk with the network of 4.0 (increment 400) for MAME.

BASE is a disk of the release (only read); KERNEL a kernel linked with the network; INSTALL the tree of make install. The kernel becomes
/zeus or /wega, of INSTALL come the programs of the network (/z/bin), its files in /etc, /.cshrc and /bin/su (PATH).
-s sets a line of /etc/netstart (LINE=tty2: that line also loses its getty in /etc/inittab); -f puts one more file on the disk,
-e empties one to make room (/lib/slibc.a, /bin/as); -a takes all of INSTALL below /usr and /z and /etc/sysgen, what sysgen needs for a kernel with the network too."""
import argparse
import os
import re
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'tools'))
import paths  # noqa: E402
import wegafs as W  # noqa: E402

# WEGA: block of /usr, of the root and of /z on the disk with their sizes (md_sizes of the kernel, behind the first track); ZEUS has them in block 0
WEGA = (1, (0, 13000), (16000, 7000), (27000, 60732))
GEO = {262144: (1024, 8, 32), 92160: (1024, 5, 18), 294912: (1024, 16, 18)}
ETC = 'ftpusers hosts inetd.conf netstart networks protocols rc_csh services'.split()


def parts(raw):
    """block and size of /usr, of the root and of /z, from the table of the virtual disks in block 0 of a disk of ZEUS (sys/block0.h)"""
    with open(raw, 'rb') as f:
        b = f.read(W.BSIZE)
    if W.be(b, 0, 4) != 0xDEADBABE:
        sys.exit('netdisk: no block 0 of ZEUS')
    t = {b[o + 8:o + 16].rstrip(b'\0'): (W.be(b, o, 4), W.be(b, o + 4, 4)) for o in range(0x22, 0x22 + 16 * 5, 16)}
    return t[b'usr'], t[b'root'], t[b'z']


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    for x in ('system', 'base', 'kernel', 'install', 'out'):
        ap.add_argument(x)
    ap.add_argument('-s', dest='set', action='append', default=[])
    ap.add_argument('-f', dest='file', action='append', default=[])
    ap.add_argument('-e', dest='empty', action='append', default=[])
    ap.add_argument('-a', dest='all', action='store_true')
    a = ap.parse_args()
    kern = a.system
    rd = lambda p: open(p, 'rb').read()  # noqa: E731
    with tempfile.TemporaryDirectory(dir=os.path.dirname(os.path.abspath(a.out))) as tmp:
        raw = os.path.join(tmp, 'raw')
        subprocess.run([paths.CHDMAN, 'extracthd', '-i', a.base, '-o', raw], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        track, *place = WEGA if kern == 'wega' else (0, *parts(raw))
        geo = GEO[os.path.getsize(raw) // W.BSIZE]
        place = dict(zip(('usr', 'root', 'z'), ((o + track * geo[1] * geo[2], n) for o, n in place)))
        fs = {}
        with open(raw, 'rb') as f:
            for name, (off, size) in place.items():
                f.seek(off * W.BSIZE)
                p = os.path.join(tmp, name)
                with open(p, 'wb') as o:
                    o.write(f.read(size * W.BSIZE))
                fs[name] = W.Disk(p)
        t = W.be(fs['root'].sb, W.SB_TIME, 4)

        def put(path, data, mode):
            top = path.split('/')[1]
            d, p = (fs[top], path[len(top) + 1:]) if top in ('usr', 'z') and '/' in path[1:] else (fs['root'], path)
            try:
                d.lookup(os.path.dirname(p))
            except KeyError:
                d.make(os.path.dirname(p), W.IFDIR | 0o755, 0, 0, t)
            d.make(p, W.IFREG | mode, 0, 0, t, data)
        for x in a.empty:
            put(x, b'', 0o644)
        put('/' + kern, rd(a.kernel), 0o644)
        for n in ETC:
            p = os.path.join(a.install, 'etc', n)
            data = rd(p)
            if n == 'netstart':
                for s in a.set:
                    k, v = s.split('=', 1)
                    data, c = re.subn(rb'(?m)^%s=.*$' % k.encode(), s.encode(), data)
                    if c != 1:
                        sys.exit('netdisk: netstart has no %s' % k)
                    if k == 'LINE' and v:
                        it = fs['root'].read(fs['root'].lookup('/etc/inittab'))
                        put('/etc/inittab', re.sub(rb'(?m)^(2:[^:]*):c:(.*GETTY %s .*)$' % v.encode(), rb'\1:ko:\2', it), 0o644)
            put('/etc/' + n, data, os.stat(p).st_mode & 0o7777)
        for n in ('.cshrc', 'bin/su'):
            p = os.path.join(a.install, n)
            put('/' + n, rd(p), os.stat(p).st_mode & 0o7777)
        p = '/etc/inittab'
        put(p, re.sub(rb'(?m)(PATH=[^ \n]*/usr/bin)(?= )', rb'\1:/z/bin', fs['root'].read(fs['root'].lookup(p))), 0o644)
        for d in ('z/bin',):
            for n in sorted(os.listdir(os.path.join(a.install, d))):
                p = os.path.join(a.install, d, n)
                put('/%s/%s' % (d, n), rd(p), os.stat(p).st_mode & 0o7777)
        if a.all:
            for d, _, names in sorted(x for y in ('usr', 'z') for x in os.walk(os.path.join(a.install, y))):
                for n in sorted(names):
                    p = os.path.join(d, n)
                    put('/' + os.path.relpath(p, a.install), rd(p), os.stat(p).st_mode & 0o7777)
            p = os.path.join(a.install, 'etc', 'sysgen')
            put('/etc/sysgen', rd(p), os.stat(p).st_mode & 0o7777)
        for s in a.file:
            k, p = s.split('=', 1)
            put(k, rd(p), os.stat(p).st_mode & 0o7777)
        with open(raw, 'r+b') as f:
            for name, (off, size) in place.items():
                fs[name].save()
                f.seek(off * W.BSIZE)
                f.write(rd(os.path.join(tmp, name))[:size * W.BSIZE])
        subprocess.run([paths.CHDMAN, 'createhd', '-f', '-i', raw, '-o', a.out, '-chs', '%d,%d,%d' % geo, '-ss', '512', '-c', 'none'], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    print('netdisk: %s, free blocks: / %d, /usr %d' % (a.out, *(W.be(fs[x].sb, W.SB_TFREE, 4) for x in ('root', 'usr'))))


if __name__ == '__main__':
    main()
