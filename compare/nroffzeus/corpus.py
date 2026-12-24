"""Corpus of the nroff of ZEUS 3.21 (host/recon/corpusrun.py): the original /usr/bin/nroff against the shipped build of src/zeus/cmd/roff, on the
cases of compare/nroff/tests.txt or compare/troff/tests.txt (the requests of the manual) and those of compare/nroffzeus/tests.txt (what version 1.123 has
more). WEGA has a nroff of its own (compare/nroff, src/common/cmd/text)."""
import os
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'nroffzeus'
ORIG = 'usr/bin/nroff'
PROG = 'nroff'
CANDIDATES = {'wega': 'src/zeus/cmd/roff/nroff'}
SYSTEMS = ('zeus',)	# the nroff of WEGA is another program: compare/nroff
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
    # what the shipped nroff of WEGA mends (the lines fixed:) is right in this one already (issue #563)
    with tempfile.TemporaryDirectory() as d:
        common = os.path.join(d, 'tests.txt')
        with open(os.path.join(HERE, '..', 'nroff', 'tests.txt'), encoding='latin-1') as f:
            text = ''.join(l for l in f if not l.startswith('fixed:'))
        with open(common, 'w', encoding='latin-1') as f:
            f.write(text)
        yield from casefile.generate(g, common, 'nroff')
    yield from casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'nroff')
