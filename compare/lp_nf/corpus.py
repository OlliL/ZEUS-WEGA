"""Corpus of lp_nf (host/recon/corpusrun.py): the original /usr/lib/lp_nf against the build (src/common/cmd/backend: backend.c, 2.6 01/24/83: no filter (isascii, the control characters pass)),
at its place in the tree (INSTALLED), on the cases of compare/lp_nf/tests.txt (host/recon/casefile.py). The clock is fixed (the
title page prints the time)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'lp_nf'
ORIG = 'usr/lib/lp_nf'
PROG = 'lp_nf'
CANDIDATES = {'wega': 'src/common/cmd/backend/lp_nf'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
INSTALLED = True
TIMEOUT = 60

PRE = ['machine: time 600000000']


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), '/usr/lib/lp_nf', prefix=PRE)
