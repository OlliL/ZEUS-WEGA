"""Corpus of nroff (host/recon/corpusrun.py): the original /usr/bin/nroff against the shipped build of src/common/cmd/text/roff.d, on the cases of
compare/nroff/tests.txt (the requests of the manual, the options, what version 1.123 has more). WEGA has it too since 2026-12-24;
the original of WEGA is an older one, its differences are in differs.wega.json."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'nroff'
ORIG = 'usr/bin/nroff'
PROG = 'nroff'
CANDIDATES = {'wega': 'src/common/cmd/text/roff.d/nroff'}
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
INPUT_FILES = ['usr/lib/tmac/tmac.an']	# -man works on the original's macros
TIMEOUT = 60


def after_step(argv, rc, out, err, rd):
    """-k NAME, .co: d.NAME is the data area as it stands in memory, with addresses and the name of the scratch file"""
    for f in os.listdir(rd):
        if f.startswith('d.c'):
            os.remove(os.path.join(rd, f))
    return out, err


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'nroff')
