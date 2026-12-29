#!/usr/bin/env python3
"""zeus_update.py [-w DIR] DISK321.chd UPDATE.tap: install the tape "ZEUS 3.21 UPDATE" on a disk with ZEUS 3.21 on the System 8000 of MAME (increment 292),
as its INSTALL says (tar, csh INSTALL as root), halt the system, then compare the disk with the root of originals.
DISK321.chd: 3.21 without the update, for instance mkzeusdisk.py --package plzasm from the original installation tape, and chdman createhd.
The comparison: every file of ZEUS_ROOT that is on the disk, or that the update brings, has the same content; those of the update have the mode of the
tape and belong to root (tar of 3.21 does not restore the owner; scc is a copy of cc, as mv leaves it from another file system); what else differs is named. Exit status 1: a step was not seen, or a file differs. Leaves DIR/disk.chd, DIR/console.log.
Needs MAME_ZEUS (host/tools/paths.sh): the MAME with the cartridge tape controller."""
import argparse
import os
import shutil
import signal
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, '..', x) for x in ('tools', 'release', 'tapes')]
import mktape  # noqa: E402
import paths  # noqa: E402
import war  # noqa: E402
import wegafs as W  # noqa: E402
import zeus_boot  # noqa: E402
import zeusdiskcmp  # noqa: E402
from mkzeusdisk import PARTS  # noqa: E402

TAPE = '/dev/rct0'
LIVE = ('etc/utmp', 'etc/mnttab', 'etc/makenewfs', 'usr/adm/wtmp', 'usr/lib/cronlog', 'usr/lib/ocronlog', 'usr/spool/')	# written by the running system
AR = ('usr/sys/sys/LIB1', 'lib/slibc.a')		# "ar r" of INSTALL: the header of the member has the date and owner of the file mv made


def same(p, a, b):
    if a == b or p not in AR:
        return a == b
    x, y = war.members(a), war.members(b)
    return [(m['name'], m['mode'], a[m['off']:m['off'] + m['size']]) for m in x] == [(m['name'], m['mode'], b[m['off']:m['off'] + m['size']]) for m in y]


def compare(chd):
    upd, bad, n, ino = mktape.Update().files, 0, 0, set()
    with tempfile.TemporaryDirectory() as tmp, tempfile.TemporaryDirectory() as fs:
        raw = zeusdiskcmp.raw(chd, tmp)
        for name, off, size in PARTS:
            if name not in ('root', 'usr'):
                continue
            im = zeusdiskcmp.load(raw, off, size, fs)
            bad += zeusdiskcmp.check(im, name)
            for p, x in im.walk():
                p = ('usr' if name == 'usr' else '') + p
                p = p.lstrip('/')
                if x.kind() != W.IFREG or p.endswith('.contents'):	# .contents: of the packages that are installed
                    continue
                ino.add(p)
                n += 1
                f, why = os.path.join(paths.ZEUS_ROOT, p), []
                if not os.path.isfile(f):
                    why.append('not in the root')
                elif not same(p, im.read(x), open(f, 'rb').read()):
                    why.append('content')
                if p in upd and (x.mode & 0o7777, x.uid, x.gid) != (upd[p][0], 0, 0):
                    why.append('%o %d/%d, on the tape %o' % (x.mode & 0o7777, x.uid, x.gid, upd[p][0]))
                if why:
                    live = p.startswith(LIVE)
                    bad += not live
                    print('zeus_update: %s: %s%s' % (p, ', '.join(why), ' (written by the running system)' if live else ''))
    for p in sorted(set(upd) - ino):
        bad += 1
        print('zeus_update: %s: not on the disk' % p)
    print('zeus_update: %d files compared, %d of the update, %d errors' % (n, len(upd), bad))
    return bad


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('-w', dest='work')
    ap.add_argument('disk')
    ap.add_argument('tape')
    a = ap.parse_args()
    work = os.path.abspath(a.work or tempfile.mkdtemp(prefix='zeus_update.', dir=paths.WORK))
    os.makedirs(work, exist_ok=True)
    shutil.copyfile(a.tape, os.path.join(work, 'tape.tap'))
    signal.signal(signal.SIGTERM, lambda *x: sys.exit('zeus_update: stopped'))	# close() then ends MAME too
    z = zeus_boot.Zeus(work, a.disk, paths.MAME_ZEUS, os.path.join(os.path.dirname(paths.MAME_ZEUS), 'roms'),
                       ('-slot_tape', 'tcc', '-tape1', 'tape.tap'), 30000)
    try:
        z.boot()
        z.quiet = 300
        # /z: the root has no room for the files of the tape
        for c in ('cd /z', 'tar xvf %s' % TAPE, 'csh INSTALL', 'ls -l /bin/cc /bin/scc /lib/malloc.o', 'cd /', 'sync'):
            print(z.command(c), end='', flush=True)
        z.halt()
    except TimeoutError as e:
        sys.exit('zeus_update: %s' % e)
    finally:
        z.close()
    sys.exit(compare(os.path.join(work, 'disk.chd')) != 0)


if __name__ == '__main__':
    main()
