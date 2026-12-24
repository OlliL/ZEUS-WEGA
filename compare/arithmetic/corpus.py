"""Corpus of the arithmetic of ZEUS 3.21 (host/recon/corpusrun.py): the original /usr/games/arithmetic against the shipped build of src/common/cmd/games, on the
cases of compare/arithmetic/tests.txt (host/recon/casefile.py). The clock of the emulated machine stands (machine: time), so the dice are the same in
both runs."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'arithmetic'
ORIG = 'usr/games/arithmetic'
PROG = 'arithmetic'
CANDIDATES = {'wega': 'src/common/cmd/games/arithmetic'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no games, it gets these
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'arithmetic', prefix=['machine: time 500000000'])
