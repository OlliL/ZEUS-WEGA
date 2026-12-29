"""Corpus of the fortune of ZEUS 3.21 (host/recon/corpusrun.py): the original /usr/games/fortune against the shipped build of src/common/cmd/games, on the
cases of compare/fortune/tests.txt (host/recon/casefile.py). The clock of the emulated machine stands (machine: time), so the dice are the same in
both runs."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'fortune'
ORIG = 'usr/games/fortune'
PROG = 'fortune'
CANDIDATES = {'wega': 'src/common/cmd/games/fortune'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no games, it gets these
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'fortune', prefix=['machine: time 500000000'])
