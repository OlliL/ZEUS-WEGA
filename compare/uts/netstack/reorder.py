#!/usr/bin/env python3
"""reorder.py FILE: a segmented program of sld -i holds code and data segment by segment, as boot loads a kernel; exec
wants the code of all segments first. Writes FILE again in that order."""
import sys

name = sys.argv[1]
b = open(name, 'rb').read()
n = int.from_bytes(b[10:12], 'big')
off = 24 + n
code, data = [], []
for i in range(24, 24 + n, 16):
    c = int.from_bytes(b[i + 4:i + 6], 'big')
    d = int.from_bytes(b[i + 6:i + 8], 'big')
    code.append(b[off:off + c])
    data.append(b[off + c:off + c + d])
    off += c + d
open(name, 'wb').write(b[:24 + n] + b''.join(code) + b''.join(data) + b[off:])
