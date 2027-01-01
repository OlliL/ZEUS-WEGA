"""Corpus of 4014 (host/recon/corpusrun.py): /usr/bin/4014 (src/common/cmd/4014.c), on the
cases of compare/4014/tests.txt (host/recon/casefile.py)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = '4014'
ORIG = 'usr/bin/4014'
PROG = '4014'
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program
INSTALLED = True	# called from a shell
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '4014', prefix=('env: P=4014',))
