"""Corpus of dqueuer (host/recon/corpusrun.py): the original /etc/dqueuer against the build (src/common/cmd/queuer: written from
the binary, ccvq), on the cases of compare/dqueuer/tests.txt (host/recon/casefile.py): the options, the
errors, and -n (the summary of /usr/spool/queuer/config, no daemon). The others run the daemon
with the original nq and xq and a backend made in the case (be.c): dispatch, the backend and its end, bad files, signals."""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
sys.path.insert(0, os.path.join(HERE, '..', 'dqueuer'))
import casefile  # noqa: E402
import spoolfiles  # noqa: E402

NAME = 'dqueuer'
ORIG = 'etc/dqueuer'
PROG = 'dqueuer'
CANDIDATES = {'wega': 'src/common/cmd/queuer/dqueuer'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
TIMEOUT = 60
ROOT_WRITES = ['usr/spool/queuer/', 'usr/spool/mail/', 'usr/lib/be', 'tmp/']	# -n makes the status files of the devices and classes
ROOT_COPY = ['usr/spool/queuer/config']	# the cfg- cases write their own configuration


def after_step(argv, rc, out, err, rd):
    """issue #299: the message is given prog and lineno only, its %d prints what the stack holds: an address that moves with every build"""
    def mask(t):
        return re.sub(r'(extra characters on line for queue .* on line )-?\d+', r'\1<stack>', t)
    return (out if isinstance(out, bytes) else mask(out)), (err if isinstance(err, bytes) else mask(err))


def normalize(name, data):
    if 'requestdir/' in name:	# rq_xb4 of each request: the working directory of the run, a directory of the host (as in compare/nq)
        b = bytearray(data)
        for o in range(4, len(b) - 470 + 1, 470):
            b[o + 0xb4:o + 0xb4 + 130] = bytes(130)
        return bytes(b)
    return spoolfiles.normalize(name, data)


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'dqueuer')
