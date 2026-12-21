"""Corpus of dqueuer (host/recon/corpusrun.py): the original /etc/dqueuer against the build (src/common/cmd/queuer: written from
the binary, the shipped cc, libc-v12), on the cases of compare/dqueuer/tests.txt (host/recon/casefile.py): the options, the
errors, and -n (the summary of /usr/spool/queuer/config, no daemon). The others run the daemon
with the original nq and xq and a backend made in the case (be.c): dispatch, the backend and its end, bad files, signals."""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'dqueuer'
ORIG = 'etc/dqueuer'
PROG = 'dqueuer'
CANDIDATES = {'wega': 'src/common/cmd/queuer/dqueuer'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
TIMEOUT = 60
ROOT_WRITES = ['usr/spool/queuer/', 'usr/spool/mail/', 'usr/lib/be', 'tmp/']	# -n makes the status files of the devices and classes
ROOT_COPY = ['usr/spool/queuer/config']	# the cfg- cases write their own configuration


def active(d):
    """activeconfig (queue() and device() of qparse.c, the structures of queuer.h) by its set fields: the structures are locals of the program
    and written whole, so behind the end of each string, in h_lock, c_sp and d_sp stands what the stack held: another value with another compiler"""
    s = lambda o, n: d[o:o + n].split(b'\0')[0]
    magic, pid, seq, count, cl, other = struct.unpack('>HH2xHHLL', d[:18])
    out = ['head %x %d %d %d %d %d, %d bytes' % (magic, pid, seq, count, cl, other, len(d))]
    while cl and len(out) < 100:
        nxt, dev = struct.unpack('>LL', d[cl + 10:cl + 18])
        out.append('class %d %r %d %d %r' % (cl, s(cl, 10), nxt, dev, s(cl + 18, 66)))
        while dev and len(out) < 100:
            nd, = struct.unpack('>L', d[dev + 10:dev + 14])
            out.append('device %d %r %d %r' % (dev, s(dev, 10), nd, [s(dev + o, 65) for o in (0xe, 0x4f, 0x90, 0xd1)]))
            dev = nd
        cl = nxt
    return '\n'.join(out).encode()


def normalize(name, data):
    """the files with stack left over in them: the status of a device that has printed nothing is Dstatus and the empty Dform (device() of qparse.c
    sets nothing else; retrys only the daemon)"""
    if name.endswith('spool/queuer/activeconfig') and len(data) >= 18:
        return active(data)
    if 'spool/queuer/statusdir/' in name and ':' in name and len(data) == 30:
        return data[:2] + data[4:5] + b' of 30 bytes'
    if 'requestdir/' in name:	# rq_xb4 of each request: the working directory of the run, a directory of the host (as in compare/nq)
        b = bytearray(data)
        for o in range(4, len(b) - 470 + 1, 470):
            b[o + 0xb4:o + 0xb4 + 130] = bytes(130)
        return bytes(b)
    return data


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'dqueuer')
