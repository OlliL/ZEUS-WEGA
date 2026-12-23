"""Corpus of pack (host/recon/corpusrun.py): the original /usr/bin/pack against the build (src/common/cmd/pack), on the cases of
compare/pack/tests.txt (host/recon/casefile.py): the man page (pack.1) and every message, option and path of the source (System III pack.c with the maskshuff of the Z8000, ccv0p PLZ, libc-v1 with fltioc 0_5)."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'host', 'recon'))
import casefile  # noqa: E402

NAME = 'pack'
ORIG = 'usr/bin/pack'
PROG = 'pack'
CANDIDATES = {'wega': 'src/common/cmd/pack', 'host': 'host/pack/pack'}
SYSTEMS = ('wega',)	# the systems of the corpus (system: of a case picks among them; zeus with increment 200)
SYSTEM = 'zeus'		# the original runs on ZEUS_ROOT (increment 220)
VERSION = '3.21'
TIMEOUT = 60


def generate(g):
    return casefile.generate(g, os.path.join(HERE, 'tests.txt'), 'pack')
