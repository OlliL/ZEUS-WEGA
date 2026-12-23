"""Corpus of what (host/recon/corpusrun.py): the original /usr/bin/what against the build (src/common/cmd/what), on the cases of
compare/what/tests.txt (host/recon/casefile.py): the man page (what.1) and every message, option and path of the source (System III sccs/src/what.c, ccv1)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'what'
ORIG = 'usr/bin/what'
PROG = 'what'
CANDIDATES = {'wega': 'src/common/cmd/sccs/what'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
TIMEOUT = 60
RC_UNDEFINED = True   # main of the original ends without exit: the status is what main leaves in r2


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'what t.in')
