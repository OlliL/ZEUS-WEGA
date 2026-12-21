"""Corpus of lp (host/recon/corpusrun.py): the original /usr/lib/lp against the build (src/common/cmd/backend: backend.c, 2.5 11/22/82: filters (isprint), no title page but the big letters of -b),
at its place in the tree (INSTALLED), on the cases of compare/lp/tests.txt (host/recon/casefile.py). The clock is fixed (the
title page prints the time)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'lp'
ORIG = 'usr/lib/lp'
PROG = 'lp'
CANDIDATES = {'wega': 'src/common/cmd/backend/lp'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
INSTALLED = True
TIMEOUT = 60

PRE = ['machine: time 600000000']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/usr/lib/lp', prefix=PRE)
