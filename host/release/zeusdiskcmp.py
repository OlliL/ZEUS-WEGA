#!/usr/bin/env python3
"""zeusdiskcmp.py DISK [DISK2]: the file systems of a disk of mkzeusdisk.py (raw, or .chd): every block used once or free, the counts of
the super block, the link counts; with DISK2 (the disk installed in MAME by host/mame/zeus_install.py) the two trees as well: inode
numbers, modes, owners, sizes, times, contents, devices. What the running system writes (LIVE) is named and no error."""
import collections
import os
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, '..', 'tools')]
import paths  # noqa: E402
import wegafs as W  # noqa: E402
from mkzeusdisk import PARTS  # noqa: E402

LIVE = {'root': ('/', '/dev', '/etc', '/etc/mnttab', '/etc/utmp', '/etc/makenewfs', '/dev/console', '/dev/tty'), 'usr': ('/adm/wtmp',),
        'tmp': ('/', '/lost+found'), 'z': ('/', '/lost+found')}		# their times and what mount and init write


def raw(path, tmp):
    if not path.endswith('.chd'):
        return path
    out = os.path.join(tmp, os.path.basename(path) + '.%d.img' % len(os.listdir(tmp)))
    subprocess.run([paths.CHDMAN, 'extractraw', '-i', path, '-o', out], check=True, stdout=subprocess.DEVNULL)
    return out


def load(path, off, size, tmp):
    p = os.path.join(tmp, 'fs')
    with open(path, 'rb') as f, open(p, 'wb') as g:
        f.seek(off * W.BSIZE)
        g.write(f.read(size * W.BSIZE))
    return W.Image(p)


def check(fs, what):
    """the errors of fsck: blocks used twice, lost or outside, wrong counts, wrong link counts"""
    use, links, free, noino = collections.Counter(), collections.Counter(), 0, 0
    for i in range(1, (fs.isize - 2) * W.INOPB + 1):
        x = fs.inode(i)
        noino += x.mode == 0
        if x.kind() in (W.IFREG, W.IFDIR):
            use.update(b for b in fs.blocks(x) + x.addr[10:13] if b)
            if x.addr[11]:
                use.update(v for v in (W.be(fs.block(x.addr[11]), 4 * k, 4) for k in range(W.NINDIR)) if v)
        if x.kind() == W.IFDIR:
            links.update(n for n, _ in fs.directory(x))
    sb = fs.block(1)
    nf, lst = W.be(sb, 6, 2), sb[8:208]
    while nf:
        bs = [W.be(lst, 4 * k, 4) for k in range(nf)]
        use.update(b for b in bs if b)
        free += sum(b != 0 for b in bs)
        if not bs[0]:
            break
        fb = fs.block(bs[0])
        nf, lst = W.be(fb, 0, 2), fb[2:202]
    s, out = fs.superblock(), []
    if [b for b, c in use.items() if c > 1 or not fs.isize <= b < fs.fsize]:
        out.append('blocks used twice or outside')
    if len(use) != fs.fsize - fs.isize:
        out.append('%d blocks lost' % (fs.fsize - fs.isize - len(use)))
    if (free, noino) != (s['tfree'], s['tinode']):
        out.append('free %d, %d inodes, the super block has %d, %d' % (free, noino, s['tfree'], s['tinode']))
    out += ['inode %d: %d links, counted %d' % (i, fs.inode(i).nlink, links[i]) for i in range(2, (fs.isize - 2) * W.INOPB + 1)
            if fs.inode(i).mode and fs.inode(i).nlink != links[i]]
    for x in out:
        print('zeusdiskcmp: %s: %s' % (what, x))
    return len(out)


def compare(a, b, name):
    ta, tb, bad, n = dict(a.walk()), dict(b.walk()), 0, 0
    for k in sorted(set(ta) | set(tb)):
        if k not in ta or k not in tb:
            d = ['only on the %s disk' % ('first' if k in ta else 'second')]
        else:
            p, q = ta[k], tb[k]
            d = ['%s %d/%d' % (f, getattr(p, f), getattr(q, f)) for f in ('num', 'mode', 'nlink', 'uid', 'gid', 'size', 'mtime') if getattr(p, f) != getattr(q, f)]
            if p.kind() == W.IFREG and a.read(p) != b.read(q):
                d.append('content')
            if p.kind() in (W.IFCHR, W.IFBLK) and p.addr[0] != q.addr[0]:
                d.append('device')
        n += 1
        if d:
            live = k in LIVE[name] or k in ta and ta[k].kind() in (W.IFCHR, W.IFBLK) and len(d) == 1 and d[0].startswith('mtime')	# a device was used
            bad += not live
            print('zeusdiskcmp: %s %s: %s%s' % (name, k, ', '.join(d), ' (written by the running system)' if live else ''))
    sa, sb = a.superblock(), b.superblock()
    for f in ('isize', 'fsize', 'm', 'n', 'fname', 'fpack'):
        if sa[f] != sb[f]:
            # labelit of makenewfs writes the label of the mounted root; the next sync writes the super block of the kernel over it
            live = name == 'root' and f in ('fname', 'fpack') and not sb[f].strip('\0')
            bad += not live
            print('zeusdiskcmp: %s: %s of the super block %r/%r%s' % (name, f, sa[f], sb[f], ' (written by the running system)' if live else ''))
    return bad, n


def main():
    if len(sys.argv) not in (2, 3):
        sys.exit(__doc__)
    bad = n = 0
    with tempfile.TemporaryDirectory() as tmp, tempfile.TemporaryDirectory() as fs:
        disks = [raw(p, tmp) for p in sys.argv[1:]]
        b0 = [open(p, 'rb').read(W.BSIZE) for p in disks]
        if b0[0] != b0[-1]:
            bad += 1
            print('zeusdiskcmp: block 0 differs at %s' % [i for i in range(W.BSIZE) if b0[0][i] != b0[1][i]][:20])
        for name, off, size in PARTS:
            if name == 'swap':
                continue
            im = [load(p, off, size, fs) for p in disks]
            bad += sum(check(x, '%s %s' % (p, name)) for x, p in zip(im, sys.argv[1:]))
            if len(im) == 2:
                k, m = compare(im[0], im[1], name)
                bad, n = bad + k, n + m
    print('zeusdiskcmp: %d errors%s' % (bad, ', %d paths compared' % n if n else ''))
    sys.exit(bad != 0)


if __name__ == '__main__':
    main()
