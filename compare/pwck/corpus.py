"""Corpus of pwck (host/recon/corpusrun.py): the original /usr/bin/pwck against the build (src/common/cmd/pwck), on the cases of
compare/pwck/tests.txt (host/recon/casefile.py): the man page (pwck.1) and every message, option and path of the source (System III pwck.c, ccv0)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'pwck'
ORIG = 'usr/bin/pwck'
PROG = 'pwck'
CANDIDATES = {'wega': 'src/common/cmd/pwck'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'pwck t.in')
