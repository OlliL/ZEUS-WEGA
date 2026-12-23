"""Corpus of prof (host/recon/corpusrun.py): the original /usr/bin/prof against the build (src/common/cmd/prof), on the cases of
compare/prof/tests.txt (host/recon/casefile.py): the man page (prof.1) and every message, option and path of the source (V7 prof.c with the s.out of WEGA, ccv0p PLZ, libc-v1 (fltioc 0_5, qsort 0_4))."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'prof'
ORIG = 'usr/bin/prof'
PROG = 'prof'
CANDIDATES = {'wega': 'src/common/cmd/prof'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'prof')
