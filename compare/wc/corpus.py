"""Corpus of wc (host/recon/corpusrun.py): the original /usr/bin/wc against the build (src/common/cmd/wc), on the cases of
compare/wc/tests.txt (host/recon/casefile.py): the man page (wc.1) and every message, option and path of the source (V7 wc.c with the WEGA sccsid, ccv0)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'wc'
ORIG = 'usr/bin/wc'
PROG = 'wc'
CANDIDATES = {'wega': 'src/common/cmd/wc'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'wc t.in')
