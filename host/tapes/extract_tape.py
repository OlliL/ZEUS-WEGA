#!/usr/bin/env python3
"""extract_tape.py - one time (increment 270): read the original installation tape of ZEUS 3.21 (a SIMH .tap) and write

  install/tape.csv    the files of the tape in their order (kept by hand afterwards)
  install/NAME.csv    a dump: a line per inode in the order of the tape; a tar file: a line per member
  install/NAME.dir    a dump: the entries of its directories, deleted ones too (inode 0)
  missing/            the data of what the install tree of the ZEUS build does not give (yet), 1:1: the column "source" names
                      the file here; empty: the file of the same path in the install tree

The original is read here only, mktape.py builds the tape without it.

Usage: extract_tape.py --tree INSTALL.zeus [TAP]      (TAP: default tapes/images/zeus-3.21-install.tap of MAME_S8000)
"""
import argparse
import csv
import os
import shutil
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'tools'))
import paths  # noqa: E402
import zeustape as Z  # noqa: E402

BOOT = {0: 'boot0', 2: 'sawbz', 3: 'samkfs', 4: 'sarestor'}
DUMPS = {5: ('root0', ''), 6: ('root1', ''), 7: ('usr0', 'usr/'), 8: ('usr1', 'usr/')}
TARS = ('acct', 'gopt', 'learn', 'sccs', 'zmenu', 'voldump', 'plzasm', 'games', 'crash')		# the order of /etc/package
INODE = 'ino,mode,nlink,uid,gid,size,atime,mtime,ctime,addr,slack,path,source'.split(',')
MEMBER = 'path,mode,uid,gid,mtime,link,slack,source'.split(',')


def write_csv(name, cols, rows):
    with open(os.path.join(HERE, 'install', name), 'w', newline='') as f:
        w = csv.writer(f, lineterminator='\n')
        w.writerow(cols)
        w.writerows(rows)


class Source:
    def __init__(self, tree):
        self.tree, self.n = tree, 0

    def store(self, name, data):
        p = os.path.join(HERE, 'missing', name)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'wb') as f:
            f.write(data)
        self.n += 1
        return name

    def find(self, part, path, data):
        """'' when the install tree has the file, else its name in missing/"""
        p = os.path.join(self.tree, path)
        if os.path.isfile(p):
            with open(p, 'rb') as f:
                if f.read() == data:
                    return ''
        return self.store(part + '/' + path, data)


def slack(size, whole):
    s = whole[size:]
    return s.hex() if any(s) else ''


def dump(src, name, prefix, d):
    n, i, order, maps, ino = len(d) // Z.TBLOCK, 0, [], {}, {}
    par = {}
    while i < n:
        h = d[i * Z.TBLOCK:(i + 1) * Z.TBLOCK]
        typ, date, ddate, vol, tapea, num, magic = struct.unpack_from('>hiihiHH', h)
        count, = struct.unpack_from('>h', h, 86)
        if magic != Z.MAGIC or tapea != i:
            sys.exit('extract_tape: %s: no header in block %d' % (name, i))
        i += 1
        if typ == Z.TS_TAPE:
            par['date'], par['ddate'] = date, ddate
            par['label'] = h[Z.LABEL:].split(b'\0')[0].decode()
        elif typ in (Z.TS_CLRI, Z.TS_BITS):
            maps[typ] = Z.map_inodes(d[i * Z.TBLOCK:(i + count) * Z.TBLOCK])
            par['clri' if typ == Z.TS_CLRI else 'bits'] = num
            i += count
        elif typ in (Z.TS_INODE, Z.TS_ADDR):
            if typ == Z.TS_INODE:
                order.append(num)
                ino[num] = [h[22:86], b'']
            k = sum(h[88:88 + count])
            ino[num][1] += d[i * Z.TBLOCK:(i + k) * Z.TBLOCK]
            i += k
    names, ents, todo, seen = {2: ''}, [], [2], set()
    for k in order:
        if struct.unpack_from('>H', ino[k][0])[0] & Z.IFMT != Z.IFDIR:
            continue
        for o in range(0, struct.unpack_from('>i', ino[k][0], 8)[0], 16):
            e = ino[k][1][o:o + 16]
            nm = e[2:].rstrip(b'\0').decode('ascii')
            if '\0' in nm:
                sys.exit('extract_tape: %s: a name with rest: %r' % (name, e))
            ents.append((k, struct.unpack_from('>H', e)[0], nm))
    while todo:
        k = todo.pop(0)
        seen.add(k)
        for dd, num, nm in ents:
            if dd == k and num and nm not in ('.', '..') and num not in names:
                names[num] = (names[k] + '/' if names[k] else '') + nm
                if any(x[0] == num for x in ents):
                    todo.append(num)
    rows = []
    for k in order:
        di, data = ino[k]
        mode, nlink, uid, gid, size = struct.unpack_from('>HHHHi', di)
        kind, s, sl = mode & Z.IFMT, '', ''
        if k not in names:		# inode 1, of mkfs: no name, no blocks
            if data:
                sys.exit('extract_tape: %s: inode %d has data and no name' % (name, k))
        elif kind == Z.IFREG:
            s, sl = src.find(name, prefix + names[k], data[:size]), slack(size, data)
        elif kind == Z.IFDIR:
            sl = slack(size, data)
        rows.append((k, '%o' % mode, nlink, uid, gid, size) + struct.unpack_from('>iii', di, 52) + (di[12:52].hex(), sl, prefix + names[k] if k in names else '', s))
    write_csv(name + '.csv', INODE, rows)
    with open(os.path.join(HERE, 'install', name + '.dir'), 'w') as f:
        last = None
        for k, num, nm in ents:
            if k != last:
                f.write('dir %d %s\n' % (k, names[k] or '.'))
                last = k
            f.write('%d %s\n' % (num, nm))
    if maps[Z.TS_BITS] != set(order):
        sys.exit('extract_tape: %s: the map is not the inodes on the tape' % name)
    par['rest'] = Z.ranges(maps[Z.TS_CLRI] - set(order))
    return par


def tar(src, name, d):
    rows, o = [], 0
    while d[o]:
        h = d[o:o + Z.TBLOCK]
        f = [h[a:b].split(b'\0')[0].decode() for a, b in ((0, 100), (100, 108), (108, 116), (116, 124), (124, 136), (136, 148), (157, 257))]
        mode, uid, gid, size, mtime = (int(x, 8) for x in f[1:6])
        o += Z.TBLOCK
        link, s, sl = f[6], '', ''
        if h[156:157] != b'1':
            whole = d[o:o + (size + Z.TBLOCK - 1) // Z.TBLOCK * Z.TBLOCK]
            o += len(whole)
            s, sl = src.find(name, f[0], whole[:size]), slack(size, whole)
        rows.append((f[0], '%o' % mode, uid, gid, mtime, link, sl, s))
    write_csv(name + '.csv', MEMBER, rows)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--tree', required=True)
    ap.add_argument('tap', nargs='?', default=os.path.join(paths.MAME_S8000, 'tapes', 'images', 'zeus-3.21-install.tap'))
    a = ap.parse_args()
    for x in ('install', 'missing'):
        shutil.rmtree(os.path.join(HERE, x), ignore_errors=True)
        os.makedirs(os.path.join(HERE, x))
    src, rows = Source(a.tree), []
    for i, recs in enumerate(Z.tap_read(a.tap)):
        d, size, par = b''.join(recs), len(recs[0]), {}
        if i == 1:
            kind, name = 'image', 'usr/boot'
        elif i in BOOT:
            kind, name = 'file', src.store(BOOT[i], d.rstrip(b'\0') if i == 0 else program(d))
        elif i in DUMPS:
            kind, name = 'dump', DUMPS[i][0]
            par = dump(src, name, DUMPS[i][1], d)
        else:
            kind, name = 'tar', TARS[i - 9]
            tar(src, name, d)
        rows.append([i, kind, name, size] + [par.get(x, '') for x in ('date', 'ddate', 'label', 'clri', 'bits', 'rest')])
    write_csv('tape.csv', 'file,kind,name,record,date,ddate,label,clri,bits,rest'.split(','), rows)
    print('extract_tape: %d files of the tape, %d files in missing/' % (len(rows), src.n))


def program(d):
    """an s.out file without the zeros that fill its last record"""
    magic, image, bss, seg, syms = struct.unpack_from('>HIIHH', d)
    return d[:24 + seg + image + syms]


if __name__ == '__main__':
    main()
