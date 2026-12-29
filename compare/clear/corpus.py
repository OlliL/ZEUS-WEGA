"""Corpus of clear (host/recon/corpusrun.py): the original /usr/bin/clear of ZEUS 3.21 against the build (src/common/cmd/clear.c), on the
cases of compare/clear/tests.txt (host/recon/casefile.py)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'clear'
ORIG = 'usr/bin/clear'
PROG = 'clear'
CANDIDATES = {'wega': 'src/common/cmd/clear'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program
INSTALLED = True	# called from a shell
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'clear')
