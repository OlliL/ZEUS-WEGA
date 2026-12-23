"""Corpus of 300s (host/recon/corpusrun.py): the original /usr/bin/300s of ZEUS 3.21 against the build (src/common/cmd/300s.c), on the
cases of compare/300/tests.txt (host/recon/casefile.py): those of 300."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = '300s'
ORIG = 'usr/bin/300s'
PROG = '300s'
CANDIDATES = {'wega': 'src/common/cmd/300s'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program
INSTALLED = True	# called from a shell
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, '..', '300', 'tests.txt'), '300s', prefix=('env: P=300s',))
