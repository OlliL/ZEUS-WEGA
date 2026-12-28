"""Corpus of scparse (host/recon/corpusrun.py): the checked in inputs of compare/compiler (passes.py)."""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
sys.path.insert(0, os.path.join(HERE, '..', 'compiler'))
import passes  # noqa: E402

NAME = 'scparse'
ORIG = 'lib/scparse'
PROG = 'scparse'
CANDIDATES = {'host': 'host/cc/cparse/scparse'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 120
UNDEF_TAG = (10, 12, 15)	# STNAME, UNAME, ENAME (cc/mip/manifest)


def normalize(what, data):
    """the .S file without the register byte (+5) of the symbols that are no register variable and no field: cparse sets
    it only for these, else the byte is what the heap held before (issue #180); it differs in a
    build with another data layout; and without the tag number (+18) of a structure, union or enumeration that is never
    defined (size 0): the original leaves it undefined (issue #154)"""
    if isinstance(data, str) or not what.endswith('.S'):
        return data
    d = bytearray(data)
    pos = 4
    while pos + 14 <= len(d):
        ns, na = struct.unpack('>II', bytes(d[pos + 2:pos + 10]))
        nn, nm = struct.unpack('>HH', bytes(d[pos + 10:pos + 14]))
        for k in range(pos + 14, pos + 14 + ns, 22):
            if k + 5 < len(d) and d[k + 4] != 4 and d[k + 4] < 0x40:
                d[k + 5] = 0
            if k + 22 <= len(d) and d[k + 4] in UNDEF_TAG and not any(d[k + 12:k + 16]):
                d[k + 18:k + 20] = b'\0\0'
        pos += 14 + ns + na + nn + nm
    return bytes(d)


def generate(g):
    yield from passes.generate(g, PROG)
