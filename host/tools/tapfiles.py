#!/usr/bin/env python3
"""tapfiles.py TAPE [make FILE[:RECORD] ...] - the files of a tape image (SIMH .tap, z8k-emu drv_tape.c) for the cases of the corpora:
every file of the tape to TAPE.0, TAPE.1 ..., a line for each with the lengths of its records; then the image is removed (a case compares the files).
make: a tape of the files, in records of RECORD bytes (default 10240), a file mark behind each."""
import itertools
import os
import struct
import sys


def read(data):
    files, recs, at = [], [], 0
    while at + 4 <= len(data):
        n = struct.unpack_from('<I', data, at)[0]
        at += 4
        if n == 0xffffffff:
            break
        if n & 0xfffffffc == 0x70000000:	# the marker of a track
            continue
        if n == 0:
            files.append(recs)
            recs = []
            continue
        n &= 0xffffff
        recs.append(data[at:at + n])
        at += n + (n & 1) + 4
    return files + ([recs] if recs else [])


def main():
    tape = sys.argv[1]
    if sys.argv[2:3] == ['make']:
        with open(tape, 'wb') as f:
            for a in sys.argv[3:]:
                name, _, size = a.partition(':')
                d, size = open(name, 'rb').read(), int(size or 10240)
                for i in range(0, len(d), size):
                    r = d[i:i + size]
                    f.write(struct.pack('<I', len(r)) + r + b'\0' * (len(r) & 1) + struct.pack('<I', len(r)))
                f.write(bytes(4))
        return
    for i, recs in enumerate(read(open(tape, 'rb').read())):
        open('%s.%d' % (tape, i), 'wb').write(b''.join(recs))
        print('file %d:' % i, ' '.join('%dx%d' % (len(list(g)), k) for k, g in itertools.groupby(len(r) for r in recs)) or 'empty')
    os.unlink(tape)


main()
