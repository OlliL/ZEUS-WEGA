"""Corpus of 300 (host/recon/corpusrun.py): the original /usr/bin/300 of ZEUS 3.21 against the build (src/common/cmd/300.c), on the
cases of compare/300/tests.txt (host/recon/casefile.py)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = '300'
ORIG = 'usr/bin/300'
PROG = '300'
CANDIDATES = {'wega': 'src/common/cmd/300'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program
INSTALLED = True	# called from a shell
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '300', prefix=('env: P=300',))
