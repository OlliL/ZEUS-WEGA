"""A small crash dump of ZEUS 3.21 and its name list, for the corpus of crash: build() returns (dump, namelist).

The dump (sys/kcore.h): 256 bytes with the state of the CPU, the registers of three MMUs (64 of 4 bytes each: base, limit, attributes),
from 1024 on the memory. The kernel here: segment 2 the tables (physical 0x1000), segment 3 the buffers (0x6000), segment 0x3e the user
structure of the running process (grows downward: physical 0x10000 at offset 0xf400). The name list: an s.out header without relocation,
16 bytes of code, the symbols (names of more than 8 letters go on in the next entry)."""
import json
import os
import struct

LOAD, SYS, LOCK, SWAP, TRC = 1, 2, 4, 8, 16


def segd(base, limit, attr):
    return struct.pack('>HBB', base, limit, attr)


class Mem:
    def __init__(self, size):
        self.b = bytearray(size)

    def put(self, phys, data):
        self.b[phys:phys + len(data)] = data


def symbol(name, value, typ=0o43):
    n = name.encode()
    e = struct.pack('>IBB', value, typ, 0)
    if len(n) <= 8:
        return e + n.ljust(8, b'\0')
    e += bytes([0x80 | len(n) + 1]) + n
    return e + bytes(-len(e) % 14)


# the members behind u_arg, as the kernel of the tree has them (mklayout.py)
with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'host', 'tools', 'kernel_layout.zeus.json')) as _f:
    U_AT = json.load(_f)['user']['members']


def user(uid, comm, start, files, state):
    u = bytearray(12 * 256)
    struct.pack_into('>B', u, 0x14, 1 if uid else 0)
    struct.pack_into('>HHHH', u, 0x18, uid, uid + 1, uid + 2, uid + 3)
    struct.pack_into('>IHI', u, 0x2c, 0x3f001234, 512, 4096)
    for i, f in files:
        struct.pack_into('>I', u, 0x68 + 4 * i, f)
    struct.pack_into('>IIII', u, U_AT['u_utime'][0], 100, 200, 300, 400)
    struct.pack_into('>I', u, U_AT['u_state'][0], state)
    c = U_AT['u_comm'][0]
    u[c:c + 14] = comm.ljust(14, b'\0')
    u[U_AT['u_acflag'][0]] = 3 if uid else 0
    struct.pack_into('>I', u, U_AT['u_start'][0], start)
    struct.pack_into('>I', u, U_AT['u_mem'][0], 77)
    struct.pack_into('>20H', u, 0xb00, *range(0x100, 0x114))
    return bytes(u)


def build(header=True):
    m = Mem(0x13000)
    sym = []
    tab = [0x02000100]

    def table(name, data, typ=0o44):
        a = tab[0]
        tab[0] += len(data) + (len(data) & 1)
        assert tab[0] < 0x02004000
        m.put(0x1000 + (a & 0xffff), data)
        sym.append((name, a, typ))
        return a

    def count(name, n):
        table(name, struct.pack('>H', n), 0o43)

    P, F, B, L, T = 0x02001000, 0x02001200, 0x02001300, 0x02001500, 0x02001600	# proc, file, buf1, locklist, text
    I = 0x02000800	# inode
    U = 0x3e00f400
    for n, v in (('Nproc', 6), ('Nfile', 4), ('Ninode', 6), ('Nflock', 2), ('Nmount', 2), ('Ntext', 3), ('Nbuf1', 3), ('Nbuf2', 1),
                 ('Nbuf3', 0), ('Nbuf4', 0), ('Nbuf5', 0), ('Nhbuf', 3), ('Maxuprc', 25), ('Nclist', 150), ('numterms', 2)):
        count('_' + n, v)
    table('_utsname', b'zeus\0\0\0\0\0nodename\0' b'3.21\0\0\0\0\0' b'1\0\0\0\0\0\0\0\0')
    table('_time', struct.pack('>I', 450000000))
    table('_lifetime', struct.pack('>I', 3600 * (2 * 1440 + 3 * 60 + 7)))
    msg = table('_msg', b'out of swap space'.ljust(40, b'\0'))
    table('_panicstr', struct.pack('>I', msg))
    table('_callout', b''.join(struct.pack('>HII', t, a, f) for t, a, f in
                               ((3, 0x02000010, 0x01000100), (0, 7, 0x01000204), (60, 0, 0x01000300), (0, 0, 0))) .ljust(500, b'\0'))
    table('_coremap', struct.pack('>HHHHHH', 16, 0x130, 200, 0x400, 0, 0).ljust(200, b'\0'))
    table('_swapmap', struct.pack('>HHHH', 1000, 0x20, 0, 0).ljust(200, b'\0'))

    def at(name, addr, data):
        m.put(0x1000 + (addr & 0xffff), data)
        sym.append((name, addr, 0o44))

    def proc(stat, flag, pri, cpu, uid, pid, ppid, addr, wchan, text, link, clk):
        return struct.pack('>BBbBBBIHHHHHHIIIIIH', stat, flag, pri, 9, cpu, 20, 0x4000, uid, pid, pid, ppid, addr, 30, wchan, text, link, 0, 0, clk)
    zomb = struct.pack('>BBbBBBIHHHHHII', 5, 0, 30, 0, 0, 20, 0, 5, 12, 12, 1, 0x100, 60, 120).ljust(44, b'\0')
    at('_proc', P, proc(1, LOAD | SYS, -100, 0, 0, 0, 0, 0x100, 0x02000010, 0, 0, 0) +
       proc(1, LOAD, 30, 3, 0, 1, 0, 0x10c, P + 44, T, 0, 0) + proc(3, LOAD | LOCK, 60, 200, 5, 11, 1, 0x118, 0, T + 14, P + 44, 5) +
       zomb + proc(2, SWAP | TRC, 40, 1, 5, 13, 1, 0x20, 0x03000000, 0, 0, 0) + bytes(44))
    at('_file', F, struct.pack('>BBIIH', 1, 1, I, 100, 0) + struct.pack('>BBIIH', 3, 2, I + 0x52, 0, 0) + struct.pack('>BBIIH', 0o16, 1, 0, 0, 0) + bytes(12))

    def inode(flag, cnt, dev, num, mode, nlink, uid, gid, size, addr, lock=0, link=0):
        a = (list(addr) + [0] * 13)[:13]
        return struct.pack('>BBHHHHHHI13IIII', flag, cnt, dev, num, mode, nlink, uid, gid, size, *a, 0, lock, link)
    at('_inode', I, inode(0o10, 3, 0x0004, 2, 0o040755, 10, 3, 3, 320, [100]) +
       inode(3, 1, 0x0004, 17, 0o104755, 1, 0, 3, 5000, [200, 201, 202], L, I) + inode(0, 1, 0x0004, 30, 0o020622, 1, 0, 0, 0, [0x0201]) +
       inode(0o40, 2, 0x0105, 31, 0o060600, 1, 0, 0, 0, [0x0105]) + inode(4, 1, 0x0004, 40, 0o010644, 1, 5, 5, 10, [7]) + bytes(0x52))
    at('_locklist', L, struct.pack('>IHIII', L + 18, 1, P + 88, 0, 100) + struct.pack('>IHIII', 0, 0, P + 44, 200, 300))
    at('_text', T, struct.pack('>HHHIBBB', 0x500, 0x140, 20, I + 0x52, 2, 1, 6).ljust(14, b'\0') +
       struct.pack('>HHHIBBB', 0x600, 0, 8, I + 0x52 * 3, 1, 0, 24).ljust(14, b'\0') + bytes(14))
    at('_mount', 0x02001700, struct.pack('>HHII', 1, 0x0004, 0, B) + bytes(12))

    def buf(flags, forw, back, dev, un, blk):
        return struct.pack('>HIIIIHHIIIHHI', flags, forw, back, 0, 0, dev, 512, un, blk, 0x6000, 0, 0, 0)
    H = 0x02001800
    bufs = 0x03000000
    at('_buf1', B, buf(0o13, H, H, 4, bufs, 1) + buf(2, B + 84, H + 10, 4, bufs + 512, 2) + buf(0o1602, H + 10, B + 42, 4, bufs + 1024, 100) +
       buf(0o504, 0, 0, 0x0105, bufs + 1536, 7))
    at('_hbuf', H, struct.pack('>HII', 0, B, B) + struct.pack('>HII', 0, B + 42, B + 84) + struct.pack('>HII', 0, H + 20, H + 20))
    sup = bytearray(0x1ba)
    struct.pack_into('>HI', sup, 0, 52, 4000)
    struct.pack_into('>IH', sup, 0x1a2, 1234, 321)
    sup[0x1ac:0x1b8] = b'root\0\0zeus1\0'
    m.put(0x6000, bytes(sup))
    dino = [struct.pack('>HHHHI', mode, 1, 3, 4, 64) + bytes(ad).ljust(40, b'\0') + struct.pack('>III', 400000000, 410000000, 420000000)
            for mode, ad in ((0o040755, (0, 1, 2)), (0o104750, (0, 1, 3, 0, 1, 4)), (0o020600, (2, 1)), (0o060640, (0, 5)), (0o010600, ()), (0, ()))]
    m.put(0x6200, b''.join(dino))
    m.put(0x6400, struct.pack('>H14sH14sH14sH14s', 2, b'.', 2, b'..', 17, b'fourteen_chars', 9, b'a\1b'))
    m.put(0x6600, bytes(range(256)) * 2)

    def tty(cc, pgrp, state, line, iflag, oflag, cflag, lflag, t_proc):
        c = struct.pack('>HII', cc, 0, 0)
        return (c + struct.pack('>HII', 0, 0, 0) + struct.pack('>HII', 5, 0, 0) + struct.pack('>IIHHHHIHBBBB', 0, t_proc, iflag, oflag, cflag, lflag,
                state, pgrp, line, 1, 12, 0) + bytes([0x7f, 0x1c, 8, 0x18, 4, 0, 0, 0])).ljust(64, b'\0')
    at('_sio', 0x02001a00, tty(2, 11, 0x14, 0, 0o2446, 0o5, 0o2275, 0o73, 0x01000100) + tty(0, 0, 0, 0, 0, 0, 0, 0, 0x01000204))
    table('_clist', bytes(64))

    names = {0x100: b'init', 0x10c: b'sh', 0x118: b'cr\1sh'}
    for clicks, nm in names.items():
        m.put(clicks << 8, user(0 if clicks == 0x100 else 5, nm, 440000000, ((0, F), (1, F + 12), (5, F + 12)), U + 0xb00))

    text = [('start', 0x01000000), ('_sioproc', 0x01000100), ('nounder', 0x01000200), ('_wakeup', 0x01000300),
            ('_averyveryvelongbbbbname', 0x01000400), ('_long_name_buffer', 0x01000500), ('_etext', 0x01001000)]
    s = b''.join(symbol(n, a, 0o42) for n, a in text) + b''.join(symbol(n, a, t) for n, a, t in sym)
    s += symbol('_end', 0x02003000, 0o44) + symbol('_u', U, 0o41) + symbol('undef', 0, 0o40) + symbol('crash.o', 0, 0o37)
    nl = struct.pack('>HIIHHIHHH', 0xe607, 16, 0, 0, len(s), 0, 1, 16, 0) + bytes(16) + s

    mmu = [segd(0, 0, 4)] * 64
    mmu[1] = segd(0, 0x0f, 1)
    mmu[2] = segd(0x10, 0x3f, 0)
    mmu[3] = segd(0x60, 0x07, 0)
    mmu[0x3e] = segd((0x10000 - 0xf400) >> 8, 12, 0x20)
    head = struct.pack('>20H', *range(0x1000, 0x1010), 0x0900, 0xd800, 0x8100, 0x0424).ljust(256, b'\0') + b''.join(mmu) * 3
    return (head if header else b'') + bytes(m.b), nl
