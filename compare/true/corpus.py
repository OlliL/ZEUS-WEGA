"""Corpus of true (host/recon/corpusrun.py): the original script /usr/bin/true against src/common/cmd/true.sh, at its place in the tree
(INSTALLED), on the cases of compare/true/tests.txt. true does nothing and ends with status 0."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'true'
ORIG = 'usr/bin/true'
PROG = 'true'
CANDIDATES = {'wega': 'src/common/cmd/true.sh'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
INSTALLED = True
TIMEOUT = 120

PRE = ['machine: user 0 0', 'machine: time 600000000']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/usr/bin/true', prefix=PRE)
