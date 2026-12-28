"""Corpus of false (host/recon/corpusrun.py): /usr/bin/false (src/common/cmd/false.sh), at its place in the tree
(INSTALLED), on the cases of compare/false/tests.txt. false does nothing and ends with status 255."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'false'
ORIG = 'usr/bin/false'
PROG = 'false'
SYSTEMS = ('zeus', 'wega')	# a run of its own for each (increment 235)
VERSION = '3.21'
INSTALLED = True
TIMEOUT = 120

PRE = ['machine: user 0 0', 'machine: time 600000000']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/usr/bin/false', prefix=PRE)
