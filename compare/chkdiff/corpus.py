"""Corpus of chkdiff (host/recon/corpusrun.py): the original csh script /bin/chkdiff against src/common/cmd/chkdiff.sh, at its place in the
tree (INSTALLED), on the cases of compare/chkdiff/tests.txt. The versions are made by the original /bin/chkin."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'chkdiff'
ORIG = 'bin/chkdiff'
PROG = 'chkdiff'
CANDIDATES = {'wega': 'src/common/cmd/chkdiff.sh'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
INSTALLED = True
TIMEOUT = 120


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/bin/chkdiff', prefix=['machine: user 0 0', 'machine: time 600000000'])
