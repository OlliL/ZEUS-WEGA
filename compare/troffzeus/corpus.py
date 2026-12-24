"""Corpus of the troff of ZEUS 3.21 (host/recon/corpusrun.py): the original /usr/bin/troff against the shipped build of src/zeus/cmd/roff, on the
cases of compare/nroff/tests.txt or compare/troff/tests.txt (the requests of the manual) and those of compare/troffzeus/tests.txt (what version 1.123 has
more). WEGA has a troff of its own (compare/troff, src/common/cmd/text)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'troffzeus'
ORIG = 'usr/bin/troff'
PROG = 'troff'
CANDIDATES = {'wega': 'src/zeus/cmd/roff/troff'}
SYSTEMS = ('zeus',)	# the troff of WEGA is another program: compare/troff
VERSION = '3.21'
INPUT_FILES = ['usr/lib/tmac/tmac.an']	# -man works on the original's macros
TIMEOUT = 60


def after_step(argv, rc, out, err, rd):
    """-k NAME, .co: d.NAME is the data area as it stands in memory, with addresses and the name of the scratch file"""
    for f in os.listdir(rd):
        if f.startswith('d.c'):
            os.remove(os.path.join(rd, f))
    return out, err


def generate(g):
    for f in (os.path.join(HERE, '..', 'troff', 'tests.txt'), os.path.join(HERE, 'tests.txt')):
        yield from casefile.generate(g, f, 'troff')
