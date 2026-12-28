"""zeustape.py: the formats of the installation tape of ZEUS (increment 270): SIMH .tap, dump(M), tar(1) as they write them.

What dump and tar leave in the unused parts of a record is the content of their buffer before: Dump and Tar keep the same
buffer, so that their output is byte for byte that of the programs (measured on zeus-3.21-install.tap).
"""
import struct

TBLOCK = 512
NTREC = 20			# dump and tar: blocks in a record of the tape
TS_TAPE, TS_INODE, TS_BITS, TS_ADDR, TS_END, TS_CLRI = 1, 2, 3, 4, 5, 6
MAGIC, CHECKSUM = 60011, 84446
NADDR, NINDIR = 10, 128		# direct blocks of an inode; blocks in an indirect block
LABEL = 118			# where the first header has the label of the tape
MSIZ = 512			# the bytes of an inode map
IFMT, IFDIR, IFREG = 0o170000, 0o040000, 0o100000


# SIMH .tap: a record is length (32 bits, little endian), data (even), length; 0 a file mark, FFFFFFFF the end of the medium
def tap_read(path):
    """the files of a tape: a list of lists of records"""
    with open(path, 'rb') as f:
        d = f.read()
    files, recs, o = [], [], 0
    while o < len(d):
        n, = struct.unpack_from('<I', d, o)
        o += 4
        if n == 0xffffffff:
            break
        if n == 0:
            files.append(recs)
            recs = []
            continue
        if n >> 24:
            raise ValueError('%s: marker %08x at %d' % (path, n, o - 4))
        recs.append(d[o:o + n])
        o += n + (n & 1)
        if struct.unpack_from('<I', d, o)[0] != n:
            raise ValueError('%s: the two lengths of a record differ at %d' % (path, o))
        o += 4
    if recs or o != len(d):
        raise ValueError('%s: no file mark at the end, or data behind the end' % path)
    return files


def tap_write(path, files):
    """files: pairs of data and the size of a record"""
    with open(path, 'wb') as f:
        for data, size in files:
            for o in range(0, len(data), size):
                r = data[o:o + size]
                n = struct.pack('<I', len(r))
                f.write(n + r + b'\0' * (len(r) & 1) + n)
            f.write(struct.pack('<I', 0))
        f.write(struct.pack('<I', 0xffffffff))


def inode_map(inos):
    m = bytearray(MSIZ)
    for i in inos:
        k = (i - 1) // 16 * 2
        struct.pack_into('>H', m, k, struct.unpack_from('>H', m, k)[0] | 1 << (i - 1) % 16)
    return bytes(m)


def map_inodes(m):
    return {k * 8 + b + 1 for k in range(0, len(m), 2) for b in range(16) if struct.unpack_from('>H', m, k)[0] >> b & 1}


def ranges(inos):
    """'1 3-122' for a set of inodes"""
    out = []
    for i in sorted(inos):
        if out and out[-1][1] == i - 1:
            out[-1][1] = i
        else:
            out.append([i, i])
    return ' '.join('%d' % a if a == b else '%d-%d' % (a, b) for a, b in out)


def from_ranges(s):
    return {i for w in s.split() for a, _, b in (w.partition('-'),) for i in range(int(a), int(b or a) + 1)}


def dump_read(d):
    """the output of dump: ({date, ddate, label, clri, bits}, {type of the map: inodes}, [(inode, dinode of 64 bytes, blocks)])"""
    n, i, par, maps, inodes = len(d) // TBLOCK, 0, {}, {}, []
    while i < n:
        h = d[i * TBLOCK:(i + 1) * TBLOCK]
        typ, date, ddate, vol, tapea, num, magic = struct.unpack_from('>hiihiHH', h)
        count, = struct.unpack_from('>h', h, 86)
        if magic != MAGIC or tapea != i or sum(struct.unpack('>256H', h)) & 0xffff != CHECKSUM & 0xffff:
            raise ValueError('no header of dump in block %d' % i)
        i += 1
        if typ == TS_TAPE:
            par.update(date=date, ddate=ddate, label=h[LABEL:].split(b'\0')[0].decode())
        elif typ in (TS_CLRI, TS_BITS):
            maps[typ] = map_inodes(d[i * TBLOCK:(i + count) * TBLOCK])
            par['clri' if typ == TS_CLRI else 'bits'] = num
            i += count
        elif typ in (TS_INODE, TS_ADDR):
            if typ == TS_INODE:
                inodes.append([num, h[22:86], b''])
            k = sum(h[88:88 + count])
            inodes[-1][2] += d[i * TBLOCK:(i + k) * TBLOCK]
            i += k
    return par, maps, inodes


def contents(entries):
    """a list .contents as upkeep -i writes it (src/common/cmd/upkeep.c): name, mode, uid, gid of every entry of a directory"""
    return b''.join(struct.pack('>HHH16s', mode & 0o7777, uid, gid, name.encode()) for name, mode, uid, gid in entries)


def blocks(data, slack=b''):
    """data filled up to whole blocks: slack is what stood behind it in the last one of the tape of 3.21; zeros when empty, or when the file has another size
    now (300: a slack of the wrong length moved everything behind it, the packages could not be read beyond that file)"""
    n = -len(data) % TBLOCK
    return data + (slack if len(slack) == n else b'\0' * n)


class Dump:
    """the output of dump(M)"""

    def __init__(self, date, ddate, label):
        self.s = bytearray(TBLOCK)	# spcl, never cleared
        self.out = []
        struct.pack_into('>iih', self.s, 2, date, ddate, 1)
        self.s[LABEL:LABEL + len(label)] = label.encode()	# later headers write over it
        self.header(TS_TAPE)

    def header(self, typ, ino=None, count=None, cmap=b''):
        s = self.s
        struct.pack_into('>h', s, 0, typ)
        struct.pack_into('>i', s, 12, len(self.out))
        if ino is not None:
            struct.pack_into('>H', s, 16, ino)
        struct.pack_into('>H', s, 18, MAGIC)
        if count is not None:
            struct.pack_into('>h', s, 86, count)
            s[88:88 + len(cmap)] = cmap
        s[20:22] = b'\0\0'
        struct.pack_into('>H', s, 20, CHECKSUM - sum(struct.unpack('>256H', s)) & 0xffff)
        self.out.append(bytes(s))

    def data(self, d):
        self.out += [d[o:o + TBLOCK] for o in range(0, len(d), TBLOCK)]

    def maps(self, allocated, dumped, clri, bits):
        """clri, bits: what c_inumber holds then"""
        self.last = clri	# the loop over all inodes ends there
        for typ, ino, m in ((TS_CLRI, clri, allocated), (TS_BITS, bits, dumped)):
            self.header(typ, ino, 1)
            self.data(inode_map(m))

    def inode(self, ino, dinode, data):
        """dinode: 64 bytes; data: whole blocks"""
        self.s[22:86] = dinode
        mode, = struct.unpack_from('>H', dinode)
        n = len(data) // TBLOCK
        if mode & IFMT not in (IFDIR, IFREG):
            self.header(TS_INODE, ino, 0)
            return
        k = min(n, NADDR)
        self.header(TS_INODE, ino, NADDR, b'\1' * k + b'\0' * (NADDR - k))
        self.data(data[:k * TBLOCK])
        while k < n:
            m = min(n - k, NINDIR)
            self.header(TS_ADDR, ino, NINDIR, b'\1' * m + b'\0' * (NINDIR - m))
            self.data(data[k * TBLOCK:(k + m) * TBLOCK])
            k += m

    def end(self):
        struct.pack_into('>i', self.s, 6, 0)		# no c_ddate any more
        while True:
            self.header(TS_END, self.last)
            if len(self.out) % NTREC == 0:
                return b''.join(self.out)


class Tar:
    """the output of tar(1), ntrec blocks in a record"""

    def __init__(self, ntrec=NTREC):
        self.buf = [b'\0' * TBLOCK] * ntrec
        self.n, self.out = 0, []
        self.sizes = {}

    def put(self, b):
        self.buf[self.n] = b
        self.n += 1
        if self.n == len(self.buf):
            self.out += self.buf
            self.n = 0

    def file(self, name, mode, uid, gid, mtime, link, data, slack=b''):
        h = bytearray(TBLOCK)
        f = '%6o ' % mode, '%6o ' % uid, '%6o ' % gid, '%11o ' % (self.sizes[link] if link else len(data)), '%11o ' % mtime	# a link: the size of its file
        h[0:len(name)] = name.encode()
        for at, x in zip((100, 108, 116, 124, 136), f):
            h[at:at + len(x)] = x.encode()
        h[148:156] = b' ' * 8
        if link:
            h[156:157] = b'1'
            h[157:157 + len(link)] = link.encode()
        h[148:155] = b'%6o\0' % sum(h)
        self.put(bytes(h))
        if not link:
            self.sizes[name] = len(data)
            d = blocks(data, slack)
            for o in range(0, len(d), TBLOCK):
                self.put(d[o:o + TBLOCK])

    def end(self):
        self.put(b'\0' * TBLOCK)
        self.put(b'\0' * TBLOCK)
        while self.n:
            self.put(self.buf[self.n])
        return b''.join(self.out)
