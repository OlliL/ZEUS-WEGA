"""Corpus of isrio (host/recon/corpusrun.py): the original /usr/bin/isrio of ZEUS 3.21 against the build (src/common/cmd/isrio.c), on the
cases of compare/isrio/tests.txt (host/recon/casefile.py). The answer of the terminal is the standard input."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'isrio'
ORIG = 'usr/bin/isrio'
PROG = 'isrio'
CANDIDATES = {'wega': 'src/common/cmd/isrio'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program
VERSION = '3.21'
INSTALLED = True	# called from a shell
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'isrio')
