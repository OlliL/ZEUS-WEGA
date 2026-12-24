"""Corpus of the learn of ZEUS 3.21 (host/recon/corpusrun.py): the original /usr/bin/learn against the shipped build of src/common/cmd/learn, on the
cases of compare/learn/tests.txt (host/recon/casefile.py): small courses of the case's own directory (learn -DIR: the directory of the courses)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'learn'
ORIG = 'usr/bin/learn'
PROG = 'learn'
CANDIDATES = {'wega': 'src/common/cmd/learn/learn'}
SYSTEMS = ('zeus',)	# WEGA 3.1 has no learn, it gets this one
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'learn -. sub')
