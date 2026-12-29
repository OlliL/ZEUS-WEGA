"""bigfs.py IMAGE FILES FREE: a file system (System III, 512 byte blocks) with FILES empty files in directories of 1000 and FREE free blocks, for the cases of
compare/ff/tests.txt with more files than one piece of the tables of ff holds (8000). Written at once: host/tools/wegafs.py put takes a run
for every file."""
import struct
import sys

image, files, free = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
PER, T = 1000, 500000000
dirs = (files + PER - 1) // PER
inodes = 2 + dirs + files
isize = 2 + (inodes + 7) // 8
nextb = isize
blocks, ilist = {}, bytearray(64 * inodes)


def alloc(data):
    global nextb
    blocks[nextb] = data.ljust(512, b'\0')
    nextb += 1
    return nextb - 1


def inode(ino, mode, nlink, data):
    addr = [alloc(data[i:i + 512]) for i in range(0, len(data), 512)]
    ind = alloc(b''.join(struct.pack('>L', a) for a in addr[10:])) if len(addr) > 10 else 0
    addr = (addr[:10] + [0] * 10)[:10] + [ind, 0, 0]
    ilist[64 * (ino - 1):64 * ino] = (struct.pack('>HhHHL', mode, nlink, 3, 3, len(data)) +
                                      b''.join(struct.pack('>L', a)[1:] for a in addr) + b'\0' + struct.pack('>LLL', T, T, T))


def entries(ino, parent, names):
    return b''.join(struct.pack('>H14s', i, n.encode()) for i, n in [(ino, '.'), (parent, '..')] + names)


inode(2, 0o40755, 2 + dirs, entries(2, 2, [(3 + d, 'd%d' % d) for d in range(dirs)]))
for d in range(dirs):
    names = [(3 + dirs + k, 'f%d' % k) for k in range(d * PER, min(files, (d + 1) * PER))]
    inode(3 + d, 0o40755, 2, entries(3 + d, 2, names))
for k in range(files):
    inode(3 + dirs + k, 0o100644, 1, b'')
fsize = nextb + free
with open(image, 'wb') as f:
    f.write(bytes(512) + struct.pack('>HL', isize, fsize).ljust(512, b'\0') + bytes(ilist).ljust((isize - 2) * 512, b'\0'))
    f.write(b''.join(blocks[b] for b in range(isize, nextb)) + bytes(512 * (fsize - nextb)))
