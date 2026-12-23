"""Corpus of code (host/recon/corpusrun.py): the original /usr/bin/code against the build (src/common/cmd/code), on the cases of
compare/code/tests.txt (host/recon/casefile.py): the man page (code.1) and every message, option and path of the source (WEGA's own code.c, written from the binary, ccv0)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'code'
ORIG = 'usr/bin/code'
PROG = 'code'
CANDIDATES = {'wega': 'src/common/cmd/code'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 230)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'code')
