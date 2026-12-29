"""Corpus of the backgammon of ZEUS 3.21 (host/recon/corpusrun.py): the original /usr/games/backgammon against the shipped build of src/common/cmd/games, on the
cases of compare/backgammon/tests.txt (host/recon/casefile.py). The clock of the emulated machine stands (machine: time), so the dice are the same in
both runs."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'backgammon'
ORIG = 'usr/games/backgammon'
PROG = 'backgammon'
CANDIDATES = {'wega': 'src/common/cmd/games/backgammon'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no games, it gets these
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'backgammon', prefix=['machine: time 500000000'])
