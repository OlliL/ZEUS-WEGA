"""Corpus of awk (host/recon/corpusrun.py): the original /usr/bin/awk against the build (src/common/cmd/awk: the awk of V7 with the
WEGA sccsids; ccv1, libm, libc-v6), on the cases of compare/awk/tests.txt
(host/recon/casefile.py): the man page (the awk of V7) and every message of the source."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'awk'
ORIG = 'usr/bin/awk'
PROG = 'awk'
CANDIDATES = {'wega': 'src/common/cmd/awk/awk'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
TIMEOUT = 20


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'awk')
