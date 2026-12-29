"""Corpus of SYS (host/recon/corpusrun.py): the original /usr/bin/SYS of ZEUS 3.21 against the build (src/common/cmd/SYS.c), on the
cases of compare/SYS/tests.txt (host/recon/casefile.py). The requests are made by printf of the host (null characters end the numbers and names)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'SYS'
ORIG = 'usr/bin/SYS'
PROG = 'SYS'
CANDIDATES = {'wega': 'src/common/cmd/SYS'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no such program
VERSION = '3.21'


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'SYS')
