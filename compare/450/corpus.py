"""Corpus of 450 (host/recon/corpusrun.py): the original /usr/bin/450 of ZEUS 3.21 against the build (src/common/cmd/450.c), on the
cases of compare/450/tests.txt (host/recon/casefile.py)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = '450'
ORIG = 'usr/bin/450'
PROG = '450'
CANDIDATES = {'wega': 'src/common/cmd/450'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program
INSTALLED = True	# called from a shell
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '450', prefix=('env: P=450',))
