"""Corpus of fgrep (host/recon/corpusrun.py): the original /usr/bin/fgrep against the build (src/common/cmd/fgrep), on the cases of
compare/fgrep/tests.txt (host/recon/casefile.py): the man page (fgrep.1) and every message, option and path of the source (System III fgrep.c with the -e of WEGA, ccvm, the shipped libc)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'fgrep'
ORIG = 'usr/bin/fgrep'
PROG = 'fgrep'
CANDIDATES = {'wega': 'src/common/cmd/fgrep'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'fgrep')
