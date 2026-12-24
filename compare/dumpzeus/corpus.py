"""Corpus of the dump of ZEUS 3.21 (host/recon/corpusrun.py): the original /etc/dump against the shipped build of src/zeus/cmd/dump.c, on
the cases of compare/dumpzeus/tests.txt (host/recon/casefile.py). WEGA has a dump of its own (compare/dump, src/wega/cmd/dump.c). The
change of the tape (EIO with the code 6 of the driver) has no case: the emulator has no tape."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402
import dumppre  # noqa: E402

NAME = 'dumpzeus'
ORIG = 'etc/dump'
PROG = 'dump'
CANDIDATES = {'wega': 'src/zeus/cmd/dump'}
SYSTEMS = ('zeus',)	# the dump of WEGA is another program: compare/dump
VERSION = '3.21'
TIMEOUT = 120
RECORD = 22	# struct idates of /etc/ddate: id_name[16], id_incno, a pad byte, id_ddate


def fixed(name, data):
    """/etc/ddate as the dump of the shipped build writes it (-DSHIPPED): zeros behind the name of a record and in its pad
    byte, where the original leaves what its stack or the record it read last holds (issue #550)"""
    if name != '/etc/ddate':
        return data
    out = bytearray(data)
    for o in range(0, len(out) - RECORD + 1, RECORD):
        n = out[o:o + 16].find(0)
        if n >= 0:
            out[o + n:o + 16] = bytes(16 - n)
        out[o + 17] = 0
    return bytes(out)


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'dump', prefix=dumppre.pre())
